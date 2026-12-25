/* Runs both parts together on a computer, two minutes in an instant.
 * An ambulance is seen on road 3 after 30 seconds and has crossed 12 seconds later. */

#include "junction.h"
#include "patient.h"

#include <stdio.h>

#define STEP_MS 100
#define END_MS 120000
#define ARRIVES_MS 30000
#define PASSES_MS 42000

static void print_lights(const Junction *junction, uint32_t now_ms)
{
    static const char LETTERS[] = {'R', 'Y', 'G'};

    printf("%5.1f s  lights ", now_ms / 1000.0);
    for (int road = 0; road < NUMBER_OF_ROADS; road++)
        printf(" %c", LETTERS[junction_light(junction, road)]);
    printf("\n");
}

int main(void)
{
    Junction junction;
    Light last_phase;
    char url[160];

    junction_init(&junction, 0);
    last_phase = junction.phase;
    print_lights(&junction, 0);

    for (uint32_t now = STEP_MS; now <= END_MS; now += STEP_MS) {
        if (now == ARRIVES_MS && is_ambulance_tag("AMB-001")) {
            printf("%5.1f s  AMB-001 is coming on road 3\n", now / 1000.0);
            junction_ambulance_arrived(&junction, 2, now);
        }
        if (now == PASSES_MS) {
            printf("%5.1f s  AMB-001 has crossed\n", now / 1000.0);
            junction_ambulance_passed(&junction, now);
        }

        junction_update(&junction, now);
        if (junction.phase != last_phase) {
            print_lights(&junction, now);
            last_phase = junction.phase;
        }

        if (now % SEND_INTERVAL_MS == 0) {
            Vitals vitals = simulated_vitals(now);
            if (thingspeak_url(url, sizeof url, "DEMO", &vitals))
                printf("%5.1f s  patient %s: %s\n", now / 1000.0,
                       status_text(check_patient(&vitals)), url);
        }
    }
    return 0;
}
