#define _POSIX_C_SOURCE 200809L
#include "tracker.h"
#include <dirent.h>
#include <stddef.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>

#define CHECKPOINT_TIME 30
#define SAVE_FILE "save.tmp"

struct game { //game struct
  char* name;
  char* comm;
  struct timespec start;
  struct timespec end;
  struct timespec save;
  int64_t played;
  bool started;
};

struct tracker
{
  struct game *games;
  size_t games_size;
  struct timespec last_checkpoint;
};


bool is_pid(char * name) //checking is folder name a pid
{
  if (*name ==  '\0') //empty name
    return false;
  for (size_t i = 0; name[i] != '\0'; i++)
  {
    if (name[i] < '0' || name[i] > '9') //checking are all characters a numberes
      return false;
  }
  return true;
}

char **get_processes(void)
{
  DIR *dr = opendir("/proc"); //opening /proc dir
  if (dr == NULL) return NULL;

  char **names = NULL;
  size_t count = 0;
  struct dirent *dpid;
  char line[256];
  char path[256];


  while ((dpid = readdir(dr)) != NULL) { //reading all folders in /proc
    if (!is_pid(dpid->d_name)) 
      continue;
    int len = snprintf(path, sizeof path, "/proc/%s/comm", dpid->d_name);

    if (len < 0 || (size_t)len >= sizeof path)
        continue;

    FILE *fp = fopen(path, "r");
    if (fp == NULL) continue;
    if (fgets(line, sizeof line, fp) == NULL) //reads first line from comm file
    {
      fclose(fp);
      continue;
    }
    fclose(fp);

    line[strcspn(line, "\n")] = '\0'; //removing newline
    char* name = malloc(strlen(line) + 1); //malocing one line
    if (name == NULL)
      goto fail; 
    strcpy(name, line);
    char **larger = realloc(names, (count + 2) * sizeof *names); //resizing names pointer
    if (larger == NULL) {
          free(name);
          goto fail;
    }
    names = larger;
    names[count] = name; //set new name
    count++;
    names[count] = NULL;
  }

  closedir(dr);
  return names;

fail:
  closedir(dr);
  for (size_t i = 0; i < count; i++) {
      free(names[i]);
  }
  free(names);
  return NULL;
}

void close_processes_pointer(char** processes) //closes pointer
{
  if (processes == NULL)
  {
    return;
  }
  for (size_t i = 0; processes[i] != NULL; i++)
    free(processes[i]);
  free(processes);
}

int check_process(const char * name, char * const * processes) //checks is name in processes
{
  for (size_t i = 0; processes[i] != NULL; i++)
  {
    if (!strcmp(name, processes[i]))
    {
      return 1;
    }
  }
  return 0;
}

size_t get_games_size(char** names)
{
  size_t count = 0;
  while(names[count] != NULL)
  {
    count++;
  }
  return count;
}


bool save(const char * filename, const struct game * games, size_t games_size, struct timespec now) //saving process
{
  FILE *save = fopen(filename, "w");
  bool success = true;
  if (save == NULL)
  {
      perror("fopen");
      success = false;
      return success;
  }
  for (size_t i = 0; i < games_size; i++)
  {
    if (games[i].started)
    {
      if(fprintf(save, "%s: %ld\n", games[i].name, games[i].played + (now.tv_sec - games[i].start.tv_sec)) < 0)
      {
        perror("fprintf");
        success = false;
        break;
      }
    }
    else
    {
      if(fprintf(save, "%s: %ld\n", games[i].name, games[i].played) < 0)
      {
        perror("fprintf");
        success = false;
        break;
      }
    }
  }
  if (fclose(save) == EOF)
  {
    perror("fclose");
    success = false;
  }
  return success;
}

int show_processes()
{
  char **processes = get_processes();
  if (processes == NULL)
  {
    return 1;
  }
  for (size_t i = 0; processes[i] != NULL; i++)
  {
    printf("%s\n", processes[i]);
  }
  close_processes_pointer(processes);
  return 0;
}

int find_in_processes(char * name)
{
  char **processes = get_processes();
  char * found;
  for (size_t i = 0; processes[i] != NULL; i++)
  {
    found = strstr(processes[i], name);
    if(found)
    {
      printf("%s\n", found);
      return 1;
    }
  }
  close_processes_pointer(processes);
  return 0;
}

int64_t get_played_time(char * filename, const char * name)
{
  FILE *fp = fopen(filename, "r");
  if (fp == NULL)
  {
    return 0;
  } 
  char line[256];

  char saved_name[256];
  int64_t saved_time;
  while ((fgets(line, sizeof line, fp)))
  {
    if (sscanf(line , "%255[^:]: %ld", saved_name, &saved_time) == 2)
    {
      if(strcmp(saved_name, name) == 0)
      {
        fclose(fp);
        return saved_time;
      }
    }
  }
  fclose(fp);
  return 0;
}

struct game * get_games(char** names, char** comms)
{
  size_t size = get_games_size(names);
  struct game *games = malloc(size * sizeof(struct game));
  if (games == NULL)
  {
    perror("malloc");
    free(games);
    return NULL;
  }
  for (size_t i = 0; i < size; i++)
  {
    games[i].name = names[i];
    games[i].comm = comms[i];
    games[i].played = get_played_time(SAVE_FILE, games[i].name);
    games[i].started = false;
  }
  return games;
}

struct tracker *tracker_init(char ** names, char ** comms)
{
  struct tracker *tracker_t = calloc(1, sizeof *tracker_t);
  tracker_t->games_size = get_games_size(names);
  tracker_t->games = get_games(names, comms);
  if (tracker_t->games == NULL)
        return tracker_t;
  clock_gettime(CLOCK_MONOTONIC, &tracker_t->last_checkpoint);
  return tracker_t;
}

int tracker_save(struct tracker *tracker)
{
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);

    return save(
        SAVE_FILE,
        tracker->games,
        tracker->games_size,
        now
    );
}
void tracker_destroy(struct tracker *tracker)
{
    if (tracker == NULL)
        return;

    tracker_save(tracker);

    for (size_t i = 0; i < tracker->games_size; i++)
    {
        free(tracker->games[i].name);
        free(tracker->games[i].comm);
    }

    free(tracker->games);

    tracker->games = NULL;
    tracker->games_size = 0;
    free(tracker);
}

int tracker_add_game(struct tracker *tracker_t, const char *name, const char *comm)
{
    if (tracker_t == NULL || name == NULL || comm == NULL)
        return 1;

    struct game *larger = realloc(tracker_t->games, (tracker_t->games_size + 1) * sizeof(struct game));

    if (larger == NULL) return 1;
    tracker_t->games = larger;
    struct game *game = &tracker_t->games[tracker_t->games_size];

    *game = (struct game){0};

    game->name = strdup(name);
    game->comm = strdup(comm);

    if (game->name == NULL || game->comm == NULL)
    {
        free(game->name);
        free(game->comm);
        return 1;
    }
    tracker_t->games_size++;
    return 0;
}

int64_t tracker_get_game_time(struct tracker *tracker_t, const char *name)
{
  if (tracker_t == NULL)
  {
    return -1;
  }
  struct timespec now;
  clock_gettime(CLOCK_MONOTONIC, &now);
  for(size_t i = 0; i < tracker_t->games_size; i++)
  {
    if(!strcmp(tracker_t->games[i].name, name))
    {
      if(tracker_t->games[i].started)
      {
        return (now.tv_sec - tracker_t->games[i].start.tv_sec);
      }
      else return 0;
    }
  }
  return -1;
}

int tracker_update(struct tracker *tracker_t)
{
  char ** processes = get_processes(); //getting processes
  if (processes == NULL)
    return 1;

  struct timespec now;
  clock_gettime(CLOCK_MONOTONIC, &now); //gets now time

  for (size_t i = 0; i < tracker_t->games_size; i++)
  {
    struct game *game = &tracker_t->games[i];
    int checked = check_process(game->comm, processes);
    if(checked == 1 && game->started == false)
    {
      game->start = now;
      game->started = true;
    }
    if (checked == 0 && game->started == true)
    {
      game->end = now;
      game->started = false;
      game->played += (game->end.tv_sec - game->start.tv_sec);
    }
  }
  if ((now.tv_sec - tracker_t->last_checkpoint.tv_sec) >= CHECKPOINT_TIME)
  {     
    if(tracker_save(tracker_t))
    {
      close_processes_pointer(processes);
      return 1;
    }
  }
  close_processes_pointer(processes);
  return 0;
}

