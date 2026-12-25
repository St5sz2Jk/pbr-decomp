#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>

// names of the keys
const char *lbl_8044BB78[254] = {
    "",           "hostname",  "gamename",     "gamever",  "hostport", "mapname",   "gametype",      "gamevariant",
    "numplayers", "numteams",  "maxplayers",   "gamemode", "teamplay", "fraglimit", "teamfraglimit", "timeelapsed",
    "timelimit",  "roundtime", "roundelapsed", "password", "groupid",  "player_",   "score_",        "skill_",
    "ping_",      "team_",     "deaths_",      "pid_",     "team_t",   "score_t",   "nn_groupid",
};

// TODO Name: gives a name to a key. The keys below 50 have theirs already
void fn_803507CC(s32 key, const char *name) {
    if (key < 50 || key > 254) {
        return;
    }
    lbl_8044BB78[key] = name;
}
