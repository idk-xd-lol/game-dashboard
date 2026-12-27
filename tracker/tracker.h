struct tracker;
 
void show_processes(char * const * processes);
void find_in_processes(char ** processes, char * name);
struct tracker *tracker_init(char **names, char **comms);
int tracker_update(struct tracker *tracker);
int tracker_save(struct tracker *tracker);
void tracker_destroy(struct tracker *tracker);
