#include "types.h"
#include "user.h"

#define N 20
#define MAXFRAMES 5

static int refs[N] = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3,
                      0, 3, 2, 1, 2, 0, 1, 7, 0, 1};

// Return fault count; print the per-reference trace for three frames.
static int
simulate(int algorithm, int count, int *hits)
{
  int frame[MAXFRAMES], age[MAXFRAMES], i, j, k, slot, hit, fault = 0;
  for(j = 0; j < count; j++)
    frame[j] = -1;
  *hits = 0;
  for(i = 0; i < N; i++){
    for(j = 0; j < count && frame[j] != refs[i]; j++)
      ;
    hit = j < count;
    if(hit){
      (*hits)++;
      if(algorithm == 1)
        age[j] = i; // LRU: last access time.
    } else {
      fault++;
      for(slot = 0; slot < count && frame[slot] != -1; slot++)
        ;
      if(slot == count){
        slot = 0;
        if(algorithm == 0){
          // FIFO: smallest insertion time.
          for(j = 1; j < count; j++)
            if(age[j] < age[slot]) slot = j;
        } else if(algorithm == 1){
          // LRU: smallest last access time.
          for(j = 1; j < count; j++)
            if(age[j] < age[slot]) slot = j;
        } else {
          // Optimal: evict the page used farthest in the future.
          int farthest = -1, next;
          for(j = 0; j < count; j++){
            for(k = i + 1; k < N && refs[k] != frame[j]; k++)
              ;
            next = k;
            if(next > farthest){
              farthest = next;
              slot = j;
            }
          }
        }
      }
      frame[slot] = refs[i];
      age[slot] = i;
    }
    if(count == 3){
      printf(1, "%d: [", refs[i]);
      for(j = 0; j < count; j++)
        if(frame[j] == -1) printf(1, " -");
        else printf(1, " %d", frame[j]);
      printf(1, " ] %s\n", hit ? "hit" : "fault");
    }
  }
  return fault;
}

int
main(void)
{
  int frames, alg, hits, faults;
  char *names[3] = {"FIFO", "LRU", "Optimal"};

  for(frames = 3; frames <= 5; frames++){
    printf(1, "\nframes=%d\n", frames);
    for(alg = 0; alg < 3; alg++){
      printf(1, "%s\n", names[alg]);
      faults = simulate(alg, frames, &hits);
      printf(1, "%s: faults=%d hits=%d hit ratio=%d%% fault ratio=%d%%\n",
             names[alg], faults, hits, 100 * hits / N, 100 * faults / N);
    }
  }
  exit();
}
