/* made by rgds/movelist/gen.py: the moves are the game's own command lists (src/dc/pause.c) */
typedef struct { const char *name, *in; unsigned char kind; } ML_MOVE;
static const ML_MOVE m00[] = {
	{ "Hadoken", "236+P", 0 },
	{ "Shakunetsu Hadoken", "41236+P", 0 },
	{ "Shoryuken", "623+P", 0 },
	{ "Tatsumaki Senpukyaku", "\"AIR OK\" 214+K", 0 },
	{ "Shinku Hadoken", "236236+P", 1 },
	{ "Shinku Tatsumaki Senpukyaku", "214214+K", 1 },
	{ "Shin Shoryuken", "23623+K", 2 },
	{ 0, 0, 0 }
};
static const ML_MOVE m01[] = {
	{ "Hadoken", "236+P", 0 },
	{ "Shoryuken", "623+P", 0 },
	{ "Tatsumaki Senpukyaku", "\"AIR OK\" 214+K", 0 },
	{ "Ryusenkyaku", "421+K", 0 },
	{ "Nata Otoshi Geri", "41236+d", 0 },
	{ "Kama Barai Geri", "41236+e", 0 },
	{ "Oosoto Mawashi Geri", "41236+f", 0 },
	{ "Inazuma Kakato Wari", "\"After any of the last three\"\n\"keep holding the kick\"", 0 },
	{ "Zenpo Tenshin", "214+P", 0 },
	{ "Shoryu Reppa", "23623+P", 1 },
	{ "Shinryuken", "23623+K\n\"then mash the buttons\"", 1 },
	{ "Shippu Jinraikyaku", "214214+K", 2 },
	{ 0, 0, 0 }
};
static const ML_MOVE m02[] = {
	{ "Hyakuretsukyaku", "\"Mash\" K", 0 },
	{ "Kikoken", "41236+P", 0 },
	{ "Spinning Bird Kick", "2h8+K", 0 },
	{ "Kikosho", "236236+P", 1 },
	{ "Hoyokusen", "236236+K", 1 },
	{ 0, 0, 0 }
};
static const ML_MOVE m03[] = {
	{ "Sonic Boom", "4h6+P", 0 },
	{ "Somersault Kick", "2h8+K", 0 },
	{ "Total Wipeout", "4h646+K", 1 },
	{ "Somersault Strike", "1h319+K", 1 },
	{ "Sonic Hurricane", "4h646+P", 2 },
	{ 0, 0, 0 }
};
static const ML_MOVE m04[] = {
	{ "Double Lariat", "a+b+c", 0 },
	{ "Quick Double Lariat", "d+e+f", 0 },
	{ "Banishing Flat", "623+P", 0 },
	{ "Screw Piledriver", "o+P", 0 },
	{ "Atomic Suplex", "\"CLOSE\" o+K", 0 },
	{ "Flying Powerbomb", "o+K", 0 },
	{ "Final Atomic Buster", "oo+P", 1 },
	{ "Aerial Russian Slam", "23623+K", 1 },
	{ 0, 0, 0 }
};
static const ML_MOVE m05[] = {
	{ "Yoga Fire", "236+P", 0 },
	{ "Yoga Flame", "63214+P", 0 },
	{ "Yoga Blast", "63214+K", 0 },
	{ "Yoga Teleport", "\"AIR OK\" 623+a+b+c/d+e+f\n\"or\" 421+a+b+c/d+e+f", 0 },
	{ "Yoga Stream", "236236+P", 1 },
	{ "Yoga Volcano", "236236+K", 1 },
	{ "Yoga Tempest", "6321463214+P", 2 },
	{ 0, 0, 0 }
};
static const ML_MOVE m06[] = {
	{ "Hundred Hand Slap", "\"Mash\" P", 0 },
	{ "Super Zutsuki", "4h6+P", 0 },
	{ "Super Hyakkan Otoshi", "2h8+K", 0 },
	{ "Oicho Nage", "o+P", 0 },
	{ "Oni Muso", "4h646+P", 1 },
	{ "Orochi Kudaki", "oo+P", 2 },
	{ 0, 0, 0 }
};
static const ML_MOVE m07[] = {
	{ "Electric Thunder", "\"Mash\" P", 0 },
	{ "Rolling Attack", "4h6+P", 0 },
	{ "Backstep Rolling", "4h6+K", 0 },
	{ "Vertical Rolling", "2h8+K", 0 },
	{ "Surprise Forward", "d+e+f", 0 },
	{ "Surprise Back", "4+d+e+f", 0 },
	{ "Direct Lightning", "4h646+P", 1 },
	{ "Ground Shave Rolling", "4h646+K \"(can be held)\"", 1 },
	{ "Shout of Earth", "1h319+P\n\"then mash the buttons\"", 1 },
	{ 0, 0, 0 }
};
static const ML_MOVE m08[] = {
	{ "Rolling Crystal Flash", "4h6+P", 0 },
	{ "Sky High Claw", "2h8+P\n\"off the wall:\" P", 0 },
	{ "Flying Barcelona Attack", "2h8+K\n\"off the wall:\" P", 0 },
	{ "Izuna Drop", "2h8+K\n\"off the wall, close:\" 4/6/2+P", 0 },
	{ "Scarlet Terror", "1h6+K", 0 },
	{ "Back Slash", "a+b+c", 0 },
	{ "Short Back Slash", "d+e+f", 0 },
	{ "Flying Barcelona Special", "1h319+K\n\"off the wall:\" P", 1 },
	{ "Rolling Izuna Drop", "1h319+K\n\"off the wall, close:\" 4/6/2+P", 1 },
	{ "Scarlet Mirage", "4h646+K", 1 },
	{ "Red Impact", "\"With the claw\" 4h646+P", 2 },
	{ 0, 0, 0 }
};
static const ML_MOVE m09[] = {
	{ "Tiger Shot", "236+P", 0 },
	{ "Ground Tiger Shot", "236+K", 0 },
	{ "Tiger Uppercut", "623+P", 0 },
	{ "Tiger Crush", "623+K", 0 },
	{ "Tiger Cannon", "236236+P", 1 },
	{ "Ground Tiger Cannon", "214214+P", 1 },
	{ "Tiger Genocide", "23623+K", 1 },
	{ "Tiger Raid", "214214+K", 1 },
	{ 0, 0, 0 }
};
static const ML_MOVE m10[] = {
	{ "Psycho Banish", "623+P", 0 },
	{ "Psycho Crusher Attack", "4h6+P", 0 },
	{ "Double Knee Press", "4h6+K", 0 },
	{ "Head Press", "2h8+K", 0 },
	{ "Somersault Skull Diver", "\"After Head Press\" P", 0 },
	{ "Devil Reverse", "2h8+P\n\"in the air:\" P", 0 },
	{ "Bison Warp", "623/421+a+b+c/d+e+f", 0 },
	{ "Knee Press Nightmare", "4h646+K", 1 },
	{ "Mega Psycho Crusher", "4h646+P", 2 },
	{ 0, 0, 0 }
};
static const ML_MOVE m11[] = {
	{ "Hadoken", "236+P", 0 },
	{ "Shouoken", "623+P", 0 },
	{ "Shunpu Renkyaku", "214+K, 214+K", 0 },
	{ "Air Shunpukyaku", "\"AIR\"  214+K", 0 },
	{ "Okakyaku", "\"AIR\"  236+K", 0 },
	{ "Sakura Otoshi", "623+K\n\"then\" P \"(up to 3 times) or\" K", 0 },
	{ "Shinku Hadoken", "236236+P", 1 },
	{ "Midare Zakura", "23623+K", 1 },
	{ "Haru Ichiban", "214214+K", 1 },
	{ 0, 0, 0 }
};
static const ML_MOVE m12[] = {
	{ "Spiral Arrow", "236+K", 0 },
	{ "Cannon Spike", "623+K", 0 },
	{ "Axel Spin Knuckle", "63214+P", 0 },
	{ "Hooligan Combination", "12369+P", 0 },
	{ "Fatal Leg Twister", "\"In Hooligan, by the head\" 4/6+P\n\"or near a crouching opponent\"", 0 },
	{ "Cross Scissors Pressure", "\"In Hooligan, by the body\" 4/6+P\n\"or near an airborne opponent\"", 0 },
	{ "Razor's Edge Slicer", "\"After Hooligan: press nothing\"", 0 },
	{ "Cannon Strike", "\"AIR\" 214+K\n\"or during Hooligan:\" K", 0 },
	{ "Spin Drive Smasher", "23623+K", 1 },
	{ "Reverse Shaft Breaker", "214214+K\n\"then mash the buttons\"", 1 },
	{ 0, 0, 0 }
};
static const ML_MOVE m13[] = {
	{ "Gohadoken", "236+P", 0 },
	{ "Zanku Hadoken", "\"AIR\"  236+P", 0 },
	{ "Shakunetsu Hadoken", "63214+P", 0 },
	{ "Goshoryuken", "623+P", 0 },
	{ "Tatsumaki Zankukyaku", "\"AIR OK\" 214+K", 0 },
	{ "Hyakkishu", "623+K", 0 },
	{ "Hyakki Gozan", "\"After Hyakkishu: press nothing\"", 0 },
	{ "Hyakki Gosho", "\"After Hyakkishu\" P", 0 },
	{ "Hyakki Gosai", "\"After Hyakkishu, by head\" 4/6+P", 0 },
	{ "Hyakki Godan", "\"After Hyakkishu\" K", 0 },
	{ "Hyakki Gotsui", "\"After Hyakkishu, by chest\" 4/6+K", 0 },
	{ "Ashura Senku", "623/421+a+b+c/d+e+f", 0 },
	{ "Zenpo Tenshin", "214+P", 0 },
	{ "Messatsu Gohado", "6321463214+P", 1 },
	{ "Messatsu Goshoryu", "23623+P", 1 },
	{ "Tenma Gozanku", "\"AIR\"  236236+P", 1 },
	{ "Shun Goku Satsu", "a,a,6,d,c", 2 },
	{ 0, 0, 0 }
};
static const ML_MOVE m14[] = {
	{ "Soul Fist", "\"AIR OK\" 236+P", 0 },
	{ "Shadow Blade", "623+P", 0 },
	{ "Vector Drain", "63214+P", 0 },
	{ "Valkyrie Turn", "\"AIR OK\" 63214+K, K", 1 },
	{ "Soul Phoenix", "\"AIR OK\" 236236+P", 1 },
	{ "Cardinal Blade", "23623+K", 1 },
	{ "Darkness Illusion", "\"AIR OK\" a,a,6,d,c", 2 },
	{ 0, 0, 0 }
};
static const ML_MOVE m15[] = {
	{ "Hadoken", "236+P", 0 },
	{ "Shakunetsu Hadoken", "41236+P", 0 },
	{ "Shoryuken", "623+P", 0 },
	{ "Tatsumaki Senpukyaku", "214+K", 0 },
	{ "Air Tatsumaki Senpukyaku", "\"AIR\" 214/63214+K", 0 },
	{ "Ashura Senku", "623/421+a+b+c/d+e+f", 0 },
	{ "Shinku Hadoken", "6321463214+P", 1 },
	{ "Messatsu Goshoryu", "23623+P", 1 },
	{ "Shun Goku Satsu", "a,a,6,d,c", 2 },
	{ "Metsu Hadoken", "6321463214+K\n\"cannot be guarded\"", 2 },
	{ 0, 0, 0 }
};
static const ML_MOVE m16[] = {
	{ "100 Shiki Oniyaki", "623+P", 0 },
	{ "212 Shiki Kototsuki You", "63214+K", 0 },
	{ "R.E.D. Kick", "421+K", 0 },
	{ "101 Shiki Oboro Guruma", "623+K", 0 },
	{ "75 Shiki Kai", "236+K, K", 0 },
	{ "114 Shiki Aragami", "236+a/b", 0 },
	{ "128 Shiki Kono Kizu", "\"After Aragami\" 236+P", 0 },
	{ "127 Shiki Yano Sabi", "\"After Aragami\" 63214+P\n\"or after Kono Kizu:\" P", 0 },
	{ "125 Shiki Nana Se", "\"After Yano Sabi\" K\n\"or after Kono Kizu:\" K", 0 },
	{ "Ge Shiki Migiri Ugachi", "\"After Yano Sabi\" P", 0 },
	{ "115 Shiki Dokugami", "236+c", 0 },
	{ "401 Shiki Tsumi Yomi", "\"After Dokugami\" 63214+P", 0 },
	{ "402 Shiki Batsu Yomi", "\"After Tsumi Yomi\" 6+P", 0 },
	{ "Ura 108 Shiki Orochi Nagi", "2141236+P \"(can be held)\"", 1 },
	{ "Final Showdown \"Mu Shiki\"", "236236+P", 1 },
	{ 0, 0, 0 }
};
static const ML_MOVE m17[] = {
	{ "108 Shiki Yami Barai", "236+P", 0 },
	{ "100 Shiki Oniyaki", "623+P", 0 },
	{ "127 Shiki Aoi Hana", "214+P \"up to 3 times\"", 0 },
	{ "212 Shiki Kototsuki In", "63214+K", 0 },
	{ "Kuzu Kaze", "632146+P", 0 },
	{ "Ura 108 Shiki Ya Sakazuki", "2141236+P \"(can be held)\"", 1 },
	{ "Kin 1211 Shiki Ya Otome", "2363214+P", 1 },
	{ 0, 0, 0 }
};
static const ML_MOVE m18[] = {
	{ "Power Wave", "236+P", 0 },
	{ "Burn Knuckle", "214+P", 0 },
	{ "Rising Tackle", "2h8+P", 0 },
	{ "Crack Shoot", "214+K", 0 },
	{ "Power Dunk", "623+K", 0 },
	{ "Power Geyser", "21416+P", 1 },
	{ "Buster Wolf", "236236+K", 1 },
	{ 0, 0, 0 }
};
static const ML_MOVE m19[] = {
	{ "Ko'ou Ken", "\"AIR OK\" 236+P", 0 },
	{ "Kohou", "623+P", 0 },
	{ "Hien Shippu Kyaku", "1h6+K", 0 },
	{ "Zanretsuken", "646+P", 0 },
	{ "Kyokugenryu Renbuken", "63214+P", 0 },
	{ "Moko Raijin Setsu", "421+P", 0 },
	{ "Haoh Shokoken", "641236+P", 1 },
	{ "Ryuko Ranbu", "2363214+P", 1 },
	{ "Tenchi Haoh Ken", "236236+P", 2 },
	{ 0, 0, 0 }
};
static const ML_MOVE m20[] = {
	{ "Kachosen", "236+P", 0 },
	{ "Ryuenbu", "214+P", 0 },
	{ "Hissatsu Shinobi Bachi", "41236+K", 0 },
	{ "Musasabi no Mai", "2h8+P", 0 },
	{ "Musasabi no Mai (air)", "\"AIR\"  214+P", 0 },
	{ "Kagero no Mai", "2h8+K", 0 },
	{ "Cho Hissatsu Shinobi Bachi", "2141236+K", 1 },
	{ "Mizudori no Mai", "236236+P", 1 },
	{ "Kuresuzaku", "\"AIR\"  214214+P", 1 },
	{ 0, 0, 0 }
};
static const ML_MOVE m21[] = {
	{ "Hangetsu Zan", "214+K", 0 },
	{ "Hisho Kyaku", "\"AIR\"  236+K", 0 },
	{ "Hien Zan", "2h8+K\n\"with\" f \"add\" 2+f", 0 },
	{ "Ku Sajin", "2h8+P", 0 },
	{ "Ryusei Raku", "4h6+K", 0 },
	{ "Haki Kyaku", "22+K", 0 },
	{ "Ho'oh Kyaku", "21416+K", 1 },
	{ "Ho'oh Tenbu Kyaku", "\"AIR\"  2363214+K", 1 },
	{ "Ho'oh Hiten Kyaku", "236236+K", 1 },
	{ 0, 0, 0 }
};
static const ML_MOVE m22[] = {
	{ "Reppuken", "236+a/b", 0 },
	{ "Double Reppuken", "236+c", 0 },
	{ "Shippuken", "\"AIR\"  214+P", 0 },
	{ "Jodan Atemi Nage", "63214+a", 0 },
	{ "Chudan Atemi Nage", "63214+b", 0 },
	{ "Gedan Atemi Nage", "63214+c", 0 },
	{ "Jaei Ken", "63214+K", 0 },
	{ "Raging Storm", "1632143+P", 1 },
	{ "Deadly Rave", "632146+d, a,a,d,d\nb,e,c,f, 214+c", 2 },
	{ 0, 0, 0 }
};
static const ML_MOVE m23[] = {
	{ "Sabaki no Aikuchi", "623+P", 0 },
	{ "Hebi Tsukai (High)", "214+a \"(can be held)\"", 0 },
	{ "Hebi Tsukai (Middle)", "214+b \"(can be held)\"", 0 },
	{ "Hebi Tsukai (Low)", "214+c \"(can be held)\"", 0 },
	{ "Hebi Damashi", "\"While holding Hebi Tsukai\" K", 0 },
	{ "Sadomaso", "41236+K", 0 },
	{ "Bai Gaeshi", "236+P", 0 },
	{ "Suna Kake", "214+K", 0 },
	{ "Yaki Ire", "623+K", 0 },
	{ "Bakudan Pachiki", "632146+P", 0 },
	{ "Guillotine", "236236+P", 1 },
	{ "Drill", "6321463214+P\n\"then mash the buttons\"", 1 },
	{ 0, 0, 0 }
};
static const ML_MOVE m24[] = {
	{ "Giant Bomb", "4h6+P", 0 },
	{ "Poison Mist", "63214+P", 0 },
	{ "Super Drop Kick", "\"Hold, then let go\" d+e+f", 0 },
	{ "Thunder Crush Bomb", "o+K", 0 },
	{ "Jumping Lariat Drop", "623+P", 0 },
	{ "Raiden Combination: Body Blow", "421+P", 0 },
	{ "Head Butt", "\"After Body Blow\" 214+P", 0 },
	{ "Front Suplex", "\"After Body Blow\" 214+K", 0 },
	{ "Destruction Drop", "oo+K", 1 },
	{ "Fire Breath", "6321463214+P", 1 },
	{ "Crazy Train", "236236+P", 1 },
	{ 0, 0, 0 }
};
static const ML_MOVE m25[] = {
	{ "Reppuken", "236+P", 0 },
	{ "Kaiser Wave", "641236+P \"(can be held)\"", 0 },
	{ "Genocide Cutter", "623+K", 0 },
	{ "God Press", "63214+P", 0 },
	{ "Dark Barrier", "41236+K", 0 },
	{ "Dark Smash", "\"AIR\"  236+P", 0 },
	{ "Gigantic Pressure", "2363214+P", 1 },
	{ "Genocide Heaven", "23623+K", 1 },
	{ 0, 0, 0 }
};
static const ML_MOVE m26[] = {
	{ "Nail Bomb", "41236+P", 0 },
	{ "Gore Fest", "632146+P", 0 },
	{ "Tranquility", "\"After Gore Fest\" 623+P", 0 },
	{ "Mayhem", "214+P", 0 },
	{ "Deicide", "41236+K", 0 },
	{ "Deicide Slayer", "623+K\n\"or after Mayhem:\" 623+K", 0 },
	{ "Outrage", "214+K", 0 },
	{ "Ravenous", "\"AIR\"  214+K", 0 },
	{ "Negative Gain", "6321463214+K", 1 },
	{ "Withering Surface", "236236+P", 1 },
	{ 0, 0, 0 }
};
static const ML_MOVE m27[] = {
	{ "Raijinken", "236+P", 0 },
	{ "Raijinken (Anti-Air)", "623+P", 0 },
	{ "Iai Geri", "236+K", 0 },
	{ "Hando Sandan Geri", "\"After Iai Geri\" 28+K", 0 },
	{ "Super Inazuma Kick", "623+K", 0 },
	{ "Shinku Katategoma", "63214+K\n\"stop it with\" d+e+f", 0 },
	{ "Benimaru Collider", "632146+P", 0 },
	{ "Raikoken", "236236+P", 1 },
	{ "Den'ei Spark", "236236+K", 1 },
	{ "Electrigger", "6321463214+P", 1 },
	{ 0, 0, 0 }
};
static const ML_MOVE m28[] = {
	{ "Ko'ou Ken", "236+P", 0 },
	{ "Rai'ou Ken", "236+K", 0 },
	{ "Kuuga (Yuri Cho Upper)", "623+P", 0 },
	{ "Ura Kuuga (Double Upper)", "\"After Kuuga with\" c\n 623+c", 0 },
	{ "Saiha", "214+P", 0 },
	{ "Hyakuretsu Binta", "63214+K", 0 },
	{ "Haoh Shokoken", "641236+P", 1 },
	{ "Hien Rekko", "23623+P", 1 },
	{ "Hien Ho'oh Kyaku", "2363214+K", 1 },
	{ 0, 0, 0 }
};
static const ML_MOVE m29[] = {
	{ "Venom Strike", "236+K", 0 },
	{ "Double Strike", "236236+K", 0 },
	{ "Surprise Rose", "623+K", 0 },
	{ "Trap Shot", "421+K", 0 },
	{ "Tornado Kick", "63214+K", 0 },
	{ "Mirage Kick", "214+P", 0 },
	{ "Illusion Dance", "2363214+K", 1 },
	{ "Silent Flash", "214214+K", 1 },
	{ 0, 0, 0 }
};
static const ML_MOVE m30[] = {
	{ "Annu Mutsube", "412+P", 0 },
	{ "Lela Mutsube", "236+P", 0 },
	{ "Amube Yatoro", "63214+P", 0 },
	{ "Kamui Rimuse", "421+P\n\"then mash\" P", 0 },
	{ "Hang from Mamahaha", "214+K", 0 },
	{ "Attack while Hanging", "\"While hanging\" a/b/d/e", 0 },
	{ "Let Go of Mamahaha", "\"While hanging\" f", 0 },
	{ "Yatoro Pokku", "\"While hanging\" c", 0 },
	{ "Shichikapu Ai", "\"While hanging\" 236+P", 0 },
	{ "Kamui Mutsube", "\"While hanging\" 214+P", 0 },
	{ "Shichikapu Kamui Irushika", "6321463214+P", 1 },
	{ "Elelyu Kamui Rimuse", "6321463214+K", 1 },
	{ "Shirikoro Kamuinomi", "236236+K\n\"stop it with\" d+e+f", 2 },
	{ 0, 0, 0 }
};
static const ML_MOVE m31[] = {
	{ "108 Shiki Yami Barai", "236+P", 0 },
	{ "100 Shiki Oniyaki", "623+P", 0 },
	{ "127 Shiki Aoi Hana", "214+P \"up to 3 times\"", 0 },
	{ "212 Shiki Kototsuki In", "63214+K", 0 },
	{ "Ura 100 Shiki Onibi", "23623+P", 1 },
	{ "Kin 1211 Shiki Ya Otome", "2363214+P", 1 },
	{ 0, 0, 0 }
};
static const ML_MOVE m32[] = {
	{ "Dash Straight", "4h6+P", 0 },
	{ "Dash Upper", "4h6+K", 0 },
	{ "Dash Ground Straight", "4h3+P", 0 },
	{ "Dash Ground Upper", "4h3+K", 0 },
	{ "Turn Punch", "\"Hold, then let go\" a+b+c / d+e+f", 0 },
	{ "Buffalo Headbutt", "2h8+P", 0 },
	{ "Crazy Buffalo", "4h646+P\n\"change the punches with\" K", 1 },
	{ "Gigaton Blow", "4h646+K", 2 },
	{ 0, 0, 0 }
};
static const ML_MOVE m33[] = {
	{ "Gadoken", "236+P", 0 },
	{ "Koryuken", "623+P", 0 },
	{ "Dankukyaku", "\"AIR OK\" 214+K", 0 },
	{ "Zenten Chohatsu", "236+S", 0 },
	{ "Koten Chohatsu", "214+S", 0 },
	{ "Shinku Gadoken", "236236+P", 1 },
	{ "Koryu Rekka", "23623+K", 1 },
	{ "Hissho Buraiken", "214214+K", 1 },
	{ "Chohatsu Densetsu", "236236+S\n\"level 1 or more; uses the whole gauge\"", 1 },
	{ 0, 0, 0 }
};
static const ML_MOVE m34[] = {
	{ "Hurricane Upper", "41236+P", 0 },
	{ "Slash Kick", "41236+K", 0 },
	{ "Tiger Kick", "623+K", 0 },
	{ "Ogon no Kakato", "214+K", 0 },
	{ "Bakuretsuken", "\"Mash\" P", 0 },
	{ "Screw Upper", "236236+P", 1 },
	{ "Bakuretsu Hurricane Tiger Kakato", "2363214+P", 1 },
	{ "Double Cyclone Upper", "214214+P", 2 },
	{ 0, 0, 0 }
};
static const ML_MOVE m35[] = {
	{ "Manchester Black", "214+P", 0 },
	{ "Canterbury Blue", "236+P \"(can be held)\"", 0 },
	{ "Oxford Red", "41236+K", 0 },
	{ "Liverpool White", "214+K", 0 },
	{ "St. Andrew's Green", "623+P", 0 },
	{ "Manchester Gold", "214214+P", 1 },
	{ "Union Jack Platinum", "236236+P", 1 },
	{ 0, 0, 0 }
};
static const ML_MOVE m36[] = {
	{ "Genko", "236+P", 0 },
	{ "Hayagake", "236+K, K", 0 },
	{ "Saka Hayagake", "214+K, K", 0 },
	{ "Tengu Daoshi", "\"AIR\"  41236+P", 0 },
	{ "Hassokyaku", "\"AIR, at wall\" 214+P/K", 0 },
	{ "Reppukyaku", "d+e+f\n\"costs life\"", 0 },
	{ "Bushin Gorai Ha", "236236+P", 1 },
	{ "Tesshinho", "236236+K, K", 1 },
	{ "Ajara Tengu", "\"AIR OK\" oo+P", 1 },
	{ 0, 0, 0 }
};
static const ML_MOVE m37[] = {
	{ "Cross Cutter", "236+P", 0 },
	{ "Raijin Upper", "623+P\n\"then add\" 236+K", 0 },
	{ "Gen'ei Wave", "\"AIR\"  236+P", 0 },
	{ "Gen'ei Breaker", "214+P", 0 },
	{ "Gen'ei Kick", "\"AIR OK\" 236+K", 0 },
	{ "Kakusan Cross Cutter", "236236+P", 1 },
	{ "Super Raijin Upper", "214214+P", 1 },
	{ "Double Gen'ei Kick", "\"AIR OK\" 236236+K\n\"then add\" 236+K", 1 },
	{ "Final Symphony Remix", "6321463214+K", 2 },
	{ 0, 0, 0 }
};
static const ML_MOVE m38[] = {
	{ "Psycho Ball Attack", "214+P", 0 },
	{ "Psycho Sword", "\"AIR OK\" 623+P", 0 },
	{ "New Psycho Reflector", "63214+K", 0 },
	{ "Phoenix Arrow", "\"AIR\"  214+K", 0 },
	{ "Super Psychic Throw", "41236+P", 0 },
	{ "Psychic Teleport", "236+K", 0 },
	{ "Shining Crystal Bit", "\"AIR OK\" 6321463214+P\n\"level 2 up: stop it with\" a+b+c", 1 },
	{ "Crystal Shoot", "\"AIR OK, during Shining Crystal Bit\"\n214+P \"(can be held)\"", 1 },
	{ "Phoenix Fang Arrow", "\"AIR\"  236236+K", 1 },
	{ 0, 0, 0 }
};
static const ML_MOVE m39[] = {
	{ "Tekkyu Dai Kaiten", "\"Mash\" P\n\"stop it with\" a+b+c", 0 },
	{ "Tekkyu Funsai Geki", "4h6+P", 0 },
	{ "Dai Hakai Nage", "632146+P", 0 },
	{ "Tatsumaki Shippu Zan (Choi)", "63214+K", 0 },
	{ "Shisso Hisho Zan (Choi)", "623+K", 0 },
	{ "Hisho Kuretsu Zan (Choi)", "41236+K", 0 },
	{ "Tekkyu Dai Boso", "2363214+P", 1 },
	{ "Shin! Chozetsu Tatsumaki Shinku Zan (Choi)", "6321463214+K", 1 },
	{ 0, 0, 0 }
};
static const ML_MOVE m40[] = {
	{ "Kasane Ate", "236+P", 0 },
	{ "Aogi Kasane Ate", "623+P", 0 },
	{ "Tobi Kasane Ate", "\"AIR\"  236+P", 0 },
	{ "Tai Kuzushi", "63214+P", 0 },
	{ "Cho Kasane Ate", "236236+P", 1 },
	{ "Shingan Kazura Otoshi", "2363214+P", 1 },
	{ 0, 0, 0 }
};
static const ML_MOVE m41[] = {
	{ "Reppuken", "236+a/b", 0 },
	{ "Double Reppuken", "236+c", 0 },
	{ "Rising Tackle", "2h8+P", 0 },
	{ "Hard Edge", "214+P", 0 },
	{ "Crack Counter", "236+K", 0 },
	{ "Rage Run: Dunk", "214+d", 0 },
	{ "Rage Run: Save", "214+e", 0 },
	{ "Rage Run: Shift", "214+f", 0 },
	{ "Shinku Nage", "o+P", 0 },
	{ "Rasetsu", "\"During Shinku Nage: hold\" a+b+c\n\"then let go\"", 0 },
	{ "Raging Storm", "236236+P\n\"level 3: can be held\"", 1 },
	{ "Shine Knuckle", "236236+K", 1 },
	{ "Deadly Rave Neo", "632146+d, a,a,d,d\nb,e,c,f, 214+c", 2 },
	{ 0, 0, 0 }
};
static const ML_MOVE m42[] = {
	{ "Toma nite Kiru Nari", "236+P", 0 },
	{ "Chikayorite Kiru Nari", "214+P \"(can be held)\"", 0 },
	{ "Suigetsu o Tsuku Nari", "623+K", 0 },
	{ "Kyo o Awasu Nari", "41236+K", 0 },
	{ "Kamihitoe nite Kawasu Nari", "d+e+f", 0 },
	{ "Ma o Tsumeru Koto Kan'yo Nari", "\"During Kamihitoe\" 6+K", 0 },
	{ "Ma o Oku Koto Kan'yo Nari", "\"During Kamihitoe\" 4+K", 0 },
	{ "Hassho Suru Shinki Nari", "21416+P", 1 },
	{ "Shi o Osorenu Kokoro Nari", "641236+P", 2 },
	{ "Kabane o Koeyuku Nari (Route 1)", "632146+K, a,b,c,a,b\nc,a,b, 236+c", 2 },
	{ "Kabane o Koeyuku Nari (Route 2)", "632146+K, a,b,c,a,b\nc,d,e, 236+f", 2 },
	{ "Kabane o Koeyuku Nari (Route 3)", "632146+K, a,b,c\nd,e,d,f", 2 },
	{ 0, 0, 0 }
};
static const ML_MOVE m43[] = {
	{ "Ogi Senpu Retsu Zan", "236+P", 0 },
	{ "Ogi Senpu Retsu Zan (fake)", "236+K", 0 },
	{ "Ogi Kogetsu Zan", "623+P", 0 },
	{ "Ogi Resshin Zan", "214+P", 0 },
	{ "Tenha Fujin Zan", "23623+P", 1 },
	{ "Tenha Seiko Zan", "632146+P", 2 },
	{ 0, 0, 0 }
};
static const ML_MOVE m44[] = {
	{ "Tetsuzanko", "623+P", 0 },
	{ "Zessho Hoho", "236+P", 0 },
	{ "Senkyutai", "236+K", 0 },
	{ "Kobokushi", "214+P\n\"feint:\" 214+a+b+c", 0 },
	{ "Zenpo Tenshin", "63214+K", 0 },
	{ "Sorai Rengeki", "236236+P", 1 },
	{ "Raishin Mahaken (Yang)", "236236+K", 1 },
	{ "Yoho", "214214+P", 2 },
	{ "Hiten Soryujin (Yun & Yang)", "\"AIR\"  214214+K", 2 },
	{ 0, 0, 0 }
};
static const ML_MOVE m45[] = {
	{ "Gohadoken", "236+P", 0 },
	{ "Zanku Hadoken", "\"AIR\"  236+P", 0 },
	{ "Shakunetsu Hadoken", "63214+P", 0 },
	{ "Goshoryuken", "623+P", 0 },
	{ "Tatsumaki Zankukyaku", "\"AIR OK\" 214+K", 0 },
	{ "Tenma Shuretto", "22+a+b+c/d+e+f", 0 },
	{ "Ashura Senku", "623/421+a+b+c/d+e+f", 0 },
	{ "Messatsu Gohado", "6321463214+P", 1 },
	{ "Messatsu Goshoryu", "23623+P", 1 },
	{ "Tenma Gozanku", "\"AIR\"  236236+P", 1 },
	{ "Shun Goku Satsu", "a,a,6,d,c", 2 },
	{ "Misogi", "6321463214+K", 2 },
	{ 0, 0, 0 }
};
static const ML_MOVE m46[] = {
	{ "Reppuken", "236+P", 0 },
	{ "Kaiser Wave", "641236+P \"(can be held)\"", 0 },
	{ "God Press", "63214+P", 0 },
	{ "Dark Barrier", "41236+K", 0 },
	{ "Genocide Cutter", "623+K", 0 },
	{ "Dark Smash", "\"AIR\"  236+P", 0 },
	{ "Rugal Execution", "63214+K", 0 },
	{ "God Lane", "623/421+a+b+c/d+e+f", 0 },
	{ "Gigantic Pressure", "2363214+P", 1 },
	{ "Genocide Heaven", "23623+K", 1 },
	{ "Last Judgement", "a,a,6,d,c", 2 },
	{ "G. End", "6321463214+P", 2 },
	{ 0, 0, 0 }
};
static const ML_MOVE m47[] = {
	{ "Patriot Circle", "236+P \"up to 3 times\"", 0 },
	{ "Stinger", "623+K, P/K", 0 },
	{ "Mekong Delta Attack", "a+b+c\n\"as you land:\" P", 0 },
	{ "Mekong Delta Air Raid", "214+P, P", 0 },
	{ "Mekong Delta Escape", "214+K, P/K", 0 },
	{ "Scouter Jump", "d+e+f", 0 },
	{ "Take No Prisoner", "236236+P", 1 },
	{ "Mine Sweeper", "214214+P", 1 },
	{ "Steel Rain", "236236+K", 1 },
	{ 0, 0, 0 }
};
static const struct { const char* name; const ML_MOVE* m; } ml_fighter[48] = {
	{ "RYU", m00 },
	{ "KEN", m01 },
	{ "CHUN-LI", m02 },
	{ "GUILE", m03 },
	{ "ZANGIEF", m04 },
	{ "DHALSIM", m05 },
	{ "E. HONDA", m06 },
	{ "BLANKA", m07 },
	{ "VEGA", m08 },
	{ "SAGAT", m09 },
	{ "BISON", m10 },
	{ "SAKURA", m11 },
	{ "CAMMY", m12 },
	{ "AKUMA", m13 },
	{ "MORRIGAN", m14 },
	{ "EVIL RYU", m15 },
	{ "KYO", m16 },
	{ "IORI", m17 },
	{ "TERRY", m18 },
	{ "RYO", m19 },
	{ "MAI", m20 },
	{ "KIM", m21 },
	{ "GEESE", m22 },
	{ "YAMAZAKI", m23 },
	{ "RAIDEN", m24 },
	{ "RUGAL", m25 },
	{ "VICE", m26 },
	{ "BENIMARU", m27 },
	{ "YURI", m28 },
	{ "KING", m29 },
	{ "NAKORURU", m30 },
	{ "OROCHI IORI", m31 },
	{ "BALROG", m32 },
	{ "DAN", m33 },
	{ "JOE", m34 },
	{ "EAGLE", m35 },
	{ "MAKI", m36 },
	{ "KYOSUKE", m37 },
	{ "ATHENA", m38 },
	{ "CHANG", m39 },
	{ "TODO", m40 },
	{ "ROCK", m41 },
	{ "HIBIKI", m42 },
	{ "HAOHMARU", m43 },
	{ "YUN", m44 },
	{ "SHIN AKUMA", m45 },
	{ "ULT. RUGAL", m46 },
	{ "ROLENTO", m47 },
};
