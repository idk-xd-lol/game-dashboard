#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

char **get_processes(void)
{
    DIR *dr = opendir("/proc");
    if (dr == NULL) return NULL;

    char **names = NULL;
    size_t count = 0;
    struct dirent *dpid;
    char line[256];
    char path[256];


    while ((dpid = readdir(dr)) != NULL) {
      snprintf(path, sizeof path, "/proc/%s/comm", dpid->d_name);
      FILE *fp = fopen(path, "r");
      if (fp == NULL) continue;
      if (fgets(line, sizeof line, fp) == NULL)
      {
        fclose(fp);
        continue;
      }
      fclose(fp);

      line[strcspn(line, "\n")] = '\0';
      char* name = malloc(strlen(line) + 1);
      if (name == NULL)
      {
        break;
      }
      printf("%s\n", line);
      strcpy(name, line);
      char **larger = realloc(names, (count + 2) * sizeof *names);
      if (larger == NULL) {
            closedir(dr);
            return NULL;
      }
      names = larger;
      names[count] = name;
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

void close_processes_pointer(char** names)
{
  for (size_t i = 0; names[i] != NULL; i++)
    free(names[i]);
  free(names);
}

int check_process(char * name, char ** processes)
{
  for (int i = 0; processes[i] != NULL; i++)
  {
    if (!strcmp(name, processes[i]))
    {
      return 1;
    }
  }
  return 0;
}

int main(void)
{
    char **processes = get_processes();
    if (processes == NULL) {
        return 1;
    }

    for (size_t i = 0; processes[i] != NULL; i++) {
        printf("%s\n", processes[i]);
    }
    close_processes_pointer(processes);
    return 0;
}

