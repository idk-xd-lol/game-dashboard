#include <stdint.h>

struct tracker;
int show_processes();
int find_in_processes(char * name);

struct tracker *tracker_init(char **names, char **comms);
int tracker_add_game(struct tracker *tracker_t, const char *name, const char *comm);
int64_t tracker_get_game_time(struct tracker *tracker_t, const char *name);
int tracker_update(struct tracker *tracker);
int tracker_save(struct tracker *tracker);
void tracker_destroy(struct tracker *tracker);
