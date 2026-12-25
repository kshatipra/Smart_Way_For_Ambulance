#include "junction.h"

#include <string.h>

static const char *const AMBULANCE_TAGS[] = {"AMB-001", "AMB-002"};

static void start_phase(Junction *junction, Light phase, uint32_t now_ms)
{
    junction->phase = phase;
    junction->phase_start_ms = now_ms;
}

void junction_init(Junction *junction, uint32_t now_ms)
{
    junction->road = 0;
    junction->ambulance_road = -1;
    start_phase(junction, LIGHT_GREEN, now_ms);
}

void junction_update(Junction *junction, uint32_t now_ms)
{
    uint32_t elapsed = now_ms - junction->phase_start_ms;

    switch (junction->phase) {
    case LIGHT_GREEN:
        if (junction->ambulance_road == junction->road) {
            /* Keep it green, but not forever: the "passed" signal can get lost. */
            if (elapsed >= LONGEST_AMBULANCE_GREEN_MS) {
                junction->ambulance_road = -1;
                start_phase(junction, LIGHT_YELLOW, now_ms);
            }
        } else if (junction->ambulance_road >= 0 || elapsed >= GREEN_TIME_MS) {
            start_phase(junction, LIGHT_YELLOW, now_ms);
        }
        break;

    case LIGHT_YELLOW:
        if (elapsed >= YELLOW_TIME_MS)
            start_phase(junction, LIGHT_RED, now_ms);
        break;

    case LIGHT_RED:
        if (elapsed >= ALL_RED_TIME_MS) {
            if (junction->ambulance_road >= 0)
                junction->road = junction->ambulance_road;
            else
                junction->road = (junction->road + 1) % NUMBER_OF_ROADS;
            start_phase(junction, LIGHT_GREEN, now_ms);
        }
        break;
    }
}

bool junction_ambulance_arrived(Junction *junction, int road, uint32_t now_ms)
{
    if (road < 0 || road >= NUMBER_OF_ROADS)
        return false;
    if (junction->ambulance_road >= 0)
        return junction->ambulance_road == road;

    junction->ambulance_road = road;
    /* Already green: start the time again, so it has the full time to cross. */
    if (junction->phase == LIGHT_GREEN && junction->road == road)
        start_phase(junction, LIGHT_GREEN, now_ms);
    return true;
}

void junction_ambulance_passed(Junction *junction, uint32_t now_ms)
{
    if (junction->ambulance_road < 0)
        return;
    if (junction->phase == LIGHT_GREEN && junction->road == junction->ambulance_road)
        start_phase(junction, LIGHT_YELLOW, now_ms);
    junction->ambulance_road = -1;
}

Light junction_light(const Junction *junction, int road)
{
    return road == junction->road ? junction->phase : LIGHT_RED;
}

bool is_ambulance_tag(const char *tag)
{
    for (size_t i = 0; i < sizeof AMBULANCE_TAGS / sizeof AMBULANCE_TAGS[0]; i++) {
        if (strcmp(tag, AMBULANCE_TAGS[i]) == 0)
            return true;
    }
    return false;
}
