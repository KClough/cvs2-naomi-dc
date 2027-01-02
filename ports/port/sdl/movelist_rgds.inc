/* movelist_rgds.inc  (movelist.c's) the lower screen, its touch panel, and the thread that draws. Written for this port. */
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <pthread.h>
#include <sys/eventfd.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <sys/syscall.h>
#include <unistd.h>

#include <drm/drm.h>
#include <drm/drm_mode.h>
#include <linux/input.h>

#include "input_sdl.h"
#include "movelist.h"
#include "naomi_host.h"

static pthread_t thread;
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static int running, wake = -1, touch = -1, touch_width = W;
static ML_SHOW wanted;                  /* under lock */
static int wanted_on, stop;
static int list_on = 1;
static int in_match;                    /* a person's match: the list is shown in no other place */
static int begun;                       /* something was posted to this thread */
static char image_path[1024];           /* the arcade disc's, for the faces */

/* the screen */
static int drm = -1, crtc_was_lit;
static uint32_t connector, crtc, fb, handle, pitch;
static uint64_t map_size;
static uint8_t* map = MAP_FAILED;
static struct drm_mode_crtc crtc_was;

static int drm_do(unsigned long request, void* arg) {
    int r;
    do {
        r = ioctl(drm, request, arg);
    } while (r < 0 && (errno == EINTR || errno == EAGAIN));
    return r;
}

/* the DSI panel the game isn't on */
static int screen_find(struct drm_mode_modeinfo* mode) {
    struct drm_mode_card_res res = { 0 };
    uint32_t crtcs[8], conns[16];
    const char* top = getenv("SDL_VIDEO_DISPLAY_PRIORITY");
    const uint32_t lower = top != NULL && strcmp(top, "DSI-1") == 0 ? 2 : 1;
    unsigned i, k;
    res.crtc_id_ptr = (uintptr_t)crtcs, res.count_crtcs = 8;
    res.connector_id_ptr = (uintptr_t)conns, res.count_connectors = 16;
    if (drm_do(DRM_IOCTL_MODE_GETRESOURCES, &res) < 0 || res.count_crtcs > 8 || res.count_connectors > 16) {
        return 0;
    }
    for (i = 0; i < res.count_connectors; i++) {
        struct drm_mode_modeinfo modes[16];
        uint32_t encoders[4];
        struct drm_mode_get_connector c = { 0 };
        struct drm_mode_get_encoder e = { 0 };
        uint32_t others = 0;
        c.connector_id = conns[i];
        c.modes_ptr = (uintptr_t)modes, c.count_modes = 16;
        c.encoders_ptr = (uintptr_t)encoders, c.count_encoders = 4;
        if (drm_do(DRM_IOCTL_MODE_GETCONNECTOR, &c) < 0 || c.connector_type != DRM_MODE_CONNECTOR_DSI ||
            c.connector_type_id != lower || c.connection != 1 || c.count_modes < 1 || c.count_modes > 16 ||
            c.count_encoders < 1 || c.count_encoders > 4) {
            continue;
        }
        e.encoder_id = c.encoder_id ? c.encoder_id : encoders[0];
        if (drm_do(DRM_IOCTL_MODE_GETENCODER, &e) < 0) {
            continue;
        }
        connector = c.connector_id;
        *mode = modes[0];
        for (k = 0; k < c.count_modes; k++) {
            if (modes[k].hdisplay == W && modes[k].vdisplay == H) {
                *mode = modes[k];
                break;
            }
        }
        if (mode->hdisplay != W || mode->vdisplay != H) {
            return 0;
        }
        crtc = e.crtc_id;
        if (crtc == 0) {                /* dark now: one that drives no other screen */
            for (k = 0; k < res.count_connectors; k++) {
                struct drm_mode_get_connector o = { 0 };
                struct drm_mode_get_encoder oe = { 0 };
                o.connector_id = conns[k];
                o.count_modes = 1;      /* no new look at the panel: as the kernel has it */
                o.modes_ptr = (uintptr_t)&modes[15];
                if (conns[k] != connector && drm_do(DRM_IOCTL_MODE_GETCONNECTOR, &o) == 0 && o.encoder_id) {
                    oe.encoder_id = o.encoder_id;
                    if (drm_do(DRM_IOCTL_MODE_GETENCODER, &oe) == 0) {
                        others |= oe.crtc_id;
                        for (unsigned n = 0; n < res.count_crtcs; n++) {
                            if (crtcs[n] == oe.crtc_id) {
                                e.possible_crtcs &= ~(1u << n);
                            }
                        }
                    }
                }
            }
            for (k = 0; k < res.count_crtcs && crtc == 0; k++) {
                if (e.possible_crtcs >> k & 1) {
                    crtc = crtcs[k];
                }
            }
        }
        return crtc != 0;
    }
    return 0;
}

static int screen_open(int fd) {
    struct drm_mode_modeinfo mode;
    struct drm_mode_create_dumb make = { .width = W, .height = H, .bpp = 32 };
    struct drm_mode_map_dumb at = { 0 };
    struct drm_mode_fb_cmd add = { .width = W, .height = H, .bpp = 32, .depth = 24 };
    drm = fd;
    if (!screen_find(&mode) || drm_do(DRM_IOCTL_MODE_CREATE_DUMB, &make) < 0) {
        return 0;
    }
    handle = make.handle, pitch = make.pitch, map_size = make.size;
    add.handle = handle, add.pitch = pitch;
    at.handle = handle;
    if (drm_do(DRM_IOCTL_MODE_ADDFB, &add) < 0) {
        return 0;
    }
    fb = add.fb_id;
    if (drm_do(DRM_IOCTL_MODE_MAP_DUMB, &at) < 0) {
        return 0;
    }
    map = mmap(NULL, map_size, PROT_READ | PROT_WRITE, MAP_SHARED, drm, (off_t)at.offset);
    if (map == MAP_FAILED) {
        return 0;
    }
    memset(map, 0, map_size);
    crtc_was.crtc_id = crtc;
    crtc_was_lit = drm_do(DRM_IOCTL_MODE_GETCRTC, &crtc_was) == 0 && crtc_was.mode_valid && crtc_was.fb_id;
    {
        struct drm_mode_crtc set = { 0 };
        set.crtc_id = crtc, set.fb_id = fb;
        set.set_connectors_ptr = (uintptr_t)&connector, set.count_connectors = 1;
        set.mode = crtc_was.mode_valid && crtc_was.mode.hdisplay == W && crtc_was.mode.vdisplay == H ? crtc_was.mode : mode;
        set.mode_valid = 1;
        return drm_do(DRM_IOCTL_MODE_SETCRTC, &set) == 0;
    }
}

static void screen_close(void) {
    struct drm_mode_destroy_dumb d = { handle };
    if (crtc_was_lit) {                 /* what it showed before, if that is still there */
        crtc_was.set_connectors_ptr = (uintptr_t)&connector, crtc_was.count_connectors = 1;
        drm_do(DRM_IOCTL_MODE_SETCRTC, &crtc_was);
    }
    if (map != MAP_FAILED) {
        munmap(map, map_size);
        map = MAP_FAILED;
    }
    if (fb) {
        drm_do(DRM_IOCTL_MODE_RMFB, &fb);
        fb = 0;
    }
    if (handle) {
        drm_do(DRM_IOCTL_MODE_DESTROY_DUMB, &d);
        handle = 0;
    }
}

/* the lower panel's light: the menu puts it out for a program of one screen, and leaves its path */
static char light[160], light_was[16];
static void light_set(const char* v) {
    const int fd = light[0] ? open(light, O_WRONLY | O_CLOEXEC) : -1;
    if (fd >= 0) {
        if (write(fd, v, strlen(v)) < 0) {
            host_log("move list: the light (%s)", strerror(errno));
        }
        close(fd);
    }
}
/* no list: dark as the menu had it. The system lights both panels anew at a button after a while */
static int light_kept(void) {
    return light[0] != 0 && atoi(light_was) != 0;
}
static void light_keep(void) {
    char now[16] = "";
    const int fd = light_kept() ? open(light, O_RDONLY | O_CLOEXEC) : -1;
    if (fd >= 0) {
        if (read(fd, now, sizeof now - 1) > 0 && now[0] == '0') {
            light_set(light_was);
        }
        close(fd);
    }
}
static void light_find(void) {
    FILE* f = fopen("/run/banana/panel-off", "r");
    char line[128];
    light[0] = 0;
    if (f == NULL) {                    /* lit now: its path is there all the same */
        f = fopen("/run/banana/backlight-bottom", "r");
    }
    while (f != NULL && light[0] == 0 && fgets(line, sizeof line, f) != NULL) {
        line[strcspn(line, "\r\n")] = 0;
        if (strncmp(line, "/sys/class/backlight/", 21) == 0 && strstr(line, "..") == NULL) {
            snprintf(light, sizeof light, "%s/bl_power", line);
        }
    }
    if (f != NULL) {
        fclose(f);
    }
    f = light[0] ? fopen(light, "r") : NULL;
    if (f == NULL || fgets(light_was, sizeof light_was, f) == NULL) {
        light[0] = 0;
    }
    if (f != NULL) {
        fclose(f);
    }
}

/* where the last touch was, before this program read any: the next one tells only what differs from it */
static int touch_last(int fd) {
    struct { uint32_t code; int32_t x; } slot = { ABS_MT_POSITION_X, 0 };
    return ioctl(fd, EVIOCGMTSLOTS(sizeof slot), &slot) < 0 ? 0 : slot.x;
}
static int touch_open(void) {
    int i;
    for (i = 0; i < 32; i++) {
        char path[32], name[64] = "";
        struct input_absinfo a = { 0 };
        int fd;
        snprintf(path, sizeof path, "/dev/input/event%d", i);
        fd = open(path, O_RDONLY | O_NONBLOCK | O_CLOEXEC);
        if (fd < 0) {
            continue;
        }
        if (ioctl(fd, EVIOCGNAME(sizeof name), name) >= 0 && strstr(name, "Goodix") != NULL &&
            ioctl(fd, EVIOCGABS(ABS_MT_POSITION_X), &a) >= 0 && a.maximum > 0) {
            touch_width = a.maximum + 1;
            return fd;
        }
        close(fd);
    }
    return -1;
}

static void page_show(void) {
    int y;
    for (y = 0; y < H; y++) {
        memcpy(map + (size_t)y * pitch, px + y * W, W * 4);
    }
}

static void* run(void* arg) {
    ML_SHOW now;
    int page = 0, drawn = 0, on, x = touch >= 0 ? touch_last(touch) : 0, down = 0;
    (void)arg;
    setpriority(PRIO_PROCESS, (id_t)syscall(SYS_gettid), 15);   /* behind the game's own threads */
    memset(&now, 0, sizeof now);
    if (!pictures_read(image_path)) {       /* another disc's image: the screen stays dark */
        host_log("move list: the game's lettering not found in %s", image_path);
        pictures_free();
        return NULL;
    }
    for (;;) {
        struct pollfd p[2] = { { wake, POLLIN, 0 }, { touch, POLLIN, 0 } };
        struct input_event e;
        ML_SHOW want;
        int turn = 0, changed;
        if (poll(p, touch >= 0 ? 2 : 1, !drawn && light_kept() ? 1000 : -1) < 0 && errno != EINTR) {
            break;
        }
        if (p[0].revents & POLLIN) {
            uint64_t n;
            if (read(wake, &n, sizeof n) < 0) {
                /* taken already */
            }
        }
        while (touch >= 0 && read(touch, &e, sizeof e) == (ssize_t)sizeof e) {
            if (e.type == EV_ABS && (e.code == ABS_MT_POSITION_X || e.code == ABS_X)) {
                x = e.value;
            } else if (e.type == EV_KEY && e.code == BTN_TOUCH) {
                down = e.value ? 1 : 0;
            } else if (e.type == EV_SYN && down == 1) {
                down = 2;               /* once a touch */
                turn = x < touch_width / 2 ? -1 : 1;
            }
        }
        if (touch >= 0 && p[1].revents & (POLLERR | POLLHUP)) {
            close(touch);
            touch = -1;
        }
        pthread_mutex_lock(&lock);
        want = wanted, on = wanted_on;
        changed = stop;
        pthread_mutex_unlock(&lock);
        if (changed) {
            break;
        }
        changed = memcmp(&want, &now, sizeof now) != 0;
        if (!on) {
            if (drawn) {
                light_set(light_was);
                memset(map, 0, map_size);
                drawn = 0;
            }
            light_keep();
            continue;
        }
        if (drawn && !changed && !turn) {
            continue;
        }
        if (want.fighter != now.fighter || want.groove != now.groove || !drawn) {
            if (want.fighter >= 0) {
                face_read(image_path, want.fighter, want.snk);
            }
            page = want.fighter != now.fighter ? 0 : page;      /* a new fighter's list from its start */
        }
        now = want;
        page = (page + turn + pages_of(&now)) % pages_of(&now);
        draw(&now, page);
        page_show();
        if (!drawn) {
            light_set("0");
        }
        drawn = 1;
    }
    return NULL;
}

/* a button as the handheld has it printed: the first of its bindings on the pad, a right shoulder before a left */
static void label(int action, char out[8]) {
    const BINDING* b = bindings[0][action];
    const char* s = NULL;
    int i;
    for (i = 0; i < MAX_BINDINGS && b[i].type != BIND_NONE && s == NULL; i++) {
        if (b[i].type == BIND_BUTTON) {
            switch (b[i].code) {
            case SDL_GAMEPAD_BUTTON_SOUTH: s = "A"; break;
            case SDL_GAMEPAD_BUTTON_EAST: s = "B"; break;
            case SDL_GAMEPAD_BUTTON_WEST: s = "X"; break;
            case SDL_GAMEPAD_BUTTON_NORTH: s = "Y"; break;
            case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: s = "L1"; break;
            case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: s = "R1"; break;
            case SDL_GAMEPAD_BUTTON_LEFT_STICK: s = "L3"; break;
            case SDL_GAMEPAD_BUTTON_RIGHT_STICK: s = "R3"; break;
            case SDL_GAMEPAD_BUTTON_START: s = "START"; break;
            case SDL_GAMEPAD_BUTTON_BACK: s = "SELECT"; break;
            default: break;
            }
        } else if (b[i].type == BIND_AXIS) {
            s = b[i].code == SDL_GAMEPAD_AXIS_LEFT_TRIGGER ? "L2" : b[i].code == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER ? "R2" : NULL;
        }
    }
    snprintf(out, 8, "%s", s != NULL ? s : "?");
}

static void post(const ML_SHOW* s) {
    const uint64_t one = 1;
    pthread_mutex_lock(&lock);
    if (s != NULL) {
        wanted = *s;
    }
    wanted_on = list_on && in_match;
    pthread_mutex_unlock(&lock);
    if (write(wake, &one, sizeof one) < 0) {
        /* full: it wakes anyway */
    }
}

static int drm_kept = -1;
void movelist_start(int drm_fd, const char* image) {
    const char* v = config_get("move_list");
    drm_kept = drm_fd;
    if (image != NULL) {
        snprintf(image_path, sizeof image_path, "%s", image);
    }
    list_on = v == NULL || strcmp(v, "off") != 0;
    if (!list_on || drm_fd < 0 || running) {
        return;                         /* off: the lower screen is left alone */
    }
    px = malloc(W * H * 4);
    if (px == NULL || !screen_open(drm_fd)) {
        host_log("move list: the lower screen not had (%s)", strerror(errno));
        screen_close();
        free(px);
        px = NULL;
        return;
    }
    light_find();
    touch = touch_open();
    wake = eventfd(0, EFD_NONBLOCK | EFD_CLOEXEC);
    memset(&wanted, 0, sizeof wanted);
    wanted.fighter = -1;
    wanted_on = 0;
    begun = 0;
    stop = 0;
    running = wake >= 0 && pthread_create(&thread, NULL, run, NULL) == 0;
    host_log("move list: %s, touch %s", running ? "on the lower screen" : "no thread", touch >= 0 ? "found" : "not found");
    if (running) {
        post(NULL);
    } else {
        screen_close();
    }
}

void movelist_frame(void) {
    static ML_SHOW last;
    static int frames, trace = -1;
    const HOST_PROGRAM* p;
    HOST_FIGHT f;
    ML_SHOW s;
    int i, side, match = 0;
    if (trace < 0) {                    /* a test without the lower screen: the log says when the list would show */
        trace = getenv("CVS2_ML_TRACE") != NULL;
    }
    if (!running && !trace) {
        return;
    }
    if (!begun) {
        memset(&last, 0, sizeof last);
        last.fighter = -1;
    }
    p = naomi_program();
    s = last;
    if (p != NULL && p->fight != NULL) {
        p->fight(&f);
        side = f.entry & 1 ? 0 : f.entry & 2 ? 1 : -1;     /* the person's side: the first's with two */
        if (side < 0 || f.match == 0) {
            s.fighter = -1;             /* nobody plays, or no match */
        } else if (f.match == 2) {
            const HOST_FIGHTER* w = &f.pl[side];
            if (w->be_flag && !w->cpu_flag && w->pl_type >= 0 && w->pl_type < 48 && w->groove_type >= 0 && w->groove_type < 6) {
                s.fighter = w->pl_type;
                s.groove = w->groove_type;
                s.snk = w->groove_type >= 3;
            }
        }
        /* from the first round's call; between rounds it stays */
        match = s.fighter >= 0 && (f.match == 2 || (f.match == 1 && in_match));
    }
    if (!begun || (frames++ & 63) == 0) {       /* the buttons may be set anew in the menu */
        static const int actions[7] = { 4, 5, 6, 7, 8, 9, 10 };
        memset(s.button, 0, sizeof s.button);
        for (i = 0; i < 7; i++) {
            label(actions[i], s.button[i]);
        }
    }
    if (!begun || match != in_match || memcmp(&s, &last, sizeof s) != 0) {
        if (trace) {
            host_log("move list: %s, fighter %d groove %d", match ? "shown" : "dark", s.fighter, s.groove);
        }
        begun = 1;
        last = s;
        in_match = match;
        if (running) {
            post(&s);
        }
    }
}

void movelist_stop(void) {
    if (!running) {
        return;
    }
    running = 0;
    pthread_mutex_lock(&lock);
    stop = 1;
    pthread_mutex_unlock(&lock);
    post(NULL);
    pthread_join(thread, NULL);
    light_set(light_was);
    screen_close();
    if (touch >= 0) {
        close(touch);
        touch = -1;
    }
    close(wake);
    free(px);
    px = NULL;
    pictures_free();
}

const char* movelist_word(void) {
    return list_on ? "ON" : "OFF";
}

void movelist_turn(void) {
    config_set("move_list", list_on ? "off" : "on");
    if (!running) {
        if (!list_on) {
            movelist_start(drm_kept, NULL);
        } else {
            list_on = 0;
        }
        return;
    }
    list_on = !list_on;
    post(NULL);
}
