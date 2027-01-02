/* movelist.h  The fighter's moves on the RG DS Plus's lower screen (movelist.c). Written for this port. */
#ifndef MOVELIST_H
#define MOVELIST_H
/* the display's file, as SDL has it (below 0, none), and the arcade disc's image, for the faces */
void movelist_start(int drm_fd, const char* image);
void movelist_frame(void);          /* once a frame: looks which fighter and groove are played */
void movelist_stop(void);
const char* movelist_word(void);    /* the setting: on or off */
void movelist_turn(void);
#endif
