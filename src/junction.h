#ifndef JUNCTION_H
#define JUNCTION_H

/* Traffic lights at a crossing with four roads. Only one road is green at a
 * time. When an ambulance is detected on a road, that road gets green. */

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define NUMBER_OF_ROADS 4

#define GREEN_TIME_MS 20000
#define YELLOW_TIME_MS 3000
#define ALL_RED_TIME_MS 1000
#define LONGEST_AMBULANCE_GREEN_MS 60000

typedef enum { LIGHT_RED, LIGHT_YELLOW, LIGHT_GREEN } Light;

typedef struct {
    Light phase;             /* light of the current road; LIGHT_RED = all red */
    int road;                /* the road that has its turn */
    int ambulance_road;      /* -1 if there is no ambulance */
    uint32_t phase_start_ms;
} Junction;

void junction_init(Junction *junction, uint32_t now_ms);

/* Call this often. It switches to the next phase when it is time. */
void junction_update(Junction *junction, uint32_t now_ms);

/* The tag reader before the crossing saw an ambulance. Returns false if the
 * road does not exist or another ambulance is already being served. */
bool junction_ambulance_arrived(Junction *junction, int road, uint32_t now_ms);

/* The ambulance has crossed, so the normal order can continue. */
void junction_ambulance_passed(Junction *junction, uint32_t now_ms);

Light junction_light(const Junction *junction, int road);

/* True if this tag belongs to an ambulance. */
bool is_ambulance_tag(const char *tag);

#ifdef __cplusplus
}
#endif

#endif
