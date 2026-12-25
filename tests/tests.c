#include "junction.h"
#include "patient.h"

#include <stdio.h>
#include <string.h>

static int failures = 0;

#define CHECK(condition)                                              \
    do {                                                              \
        if (!(condition)) {                                           \
            printf("FAILED line %d: %s\n", __LINE__, #condition);     \
            failures++;                                               \
        }                                                             \
    } while (0)

/* Moves time forward in small steps. At no moment may two roads be open. */
static uint32_t run(Junction *junction, uint32_t from_ms, uint32_t duration_ms)
{
    uint32_t end = from_ms + duration_ms;
    for (uint32_t now = from_ms; now != end; now += 100) {
        int open = 0;
        junction_update(junction, now + 100);
        for (int road = 0; road < NUMBER_OF_ROADS; road++)
            open += junction_light(junction, road) != LIGHT_RED;
        CHECK(open <= 1);
    }
    return end;
}

static void test_normal_order(void)
{
    Junction j;
    junction_init(&j, 0);
    CHECK(junction_light(&j, 0) == LIGHT_GREEN);
    uint32_t now = run(&j, 0, 24000);
    CHECK(junction_light(&j, 1) == LIGHT_GREEN);
    run(&j, now, 3 * 24000);
    CHECK(junction_light(&j, 0) == LIGHT_GREEN);
}

static void test_ambulance_gets_green_after_yellow_and_red(void)
{
    Junction j;
    junction_init(&j, 0);
    uint32_t now = run(&j, 0, 5000);
    CHECK(junction_ambulance_arrived(&j, 2, now));
    now = run(&j, now, 100);
    CHECK(junction_light(&j, 0) == LIGHT_YELLOW);
    now = run(&j, now, YELLOW_TIME_MS);
    CHECK(junction_light(&j, 0) == LIGHT_RED && junction_light(&j, 2) == LIGHT_RED);
    now = run(&j, now, ALL_RED_TIME_MS);
    CHECK(junction_light(&j, 2) == LIGHT_GREEN);
    now = run(&j, now, 30000);
    CHECK(junction_light(&j, 2) == LIGHT_GREEN);
    junction_ambulance_passed(&j, now);
    run(&j, now, 4000);
    CHECK(junction_light(&j, 3) == LIGHT_GREEN);
}

static void test_road_already_green_stays_green(void)
{
    Junction j;
    junction_init(&j, 0);
    uint32_t now = run(&j, 0, 19000);
    CHECK(junction_ambulance_arrived(&j, 0, now));
    run(&j, now, 25000);
    CHECK(junction_light(&j, 0) == LIGHT_GREEN);
}

static void test_arrival_during_yellow(void)
{
    Junction j;
    junction_init(&j, 0);
    uint32_t now = run(&j, 0, 21000);
    CHECK(junction_light(&j, 0) == LIGHT_YELLOW);
    CHECK(junction_ambulance_arrived(&j, 3, now));
    run(&j, now, 3000);
    CHECK(junction_light(&j, 3) == LIGHT_GREEN);
}

static void test_lost_passed_signal(void)
{
    Junction j;
    junction_init(&j, 0);
    junction_ambulance_arrived(&j, 0, 0);
    run(&j, 0, LONGEST_AMBULANCE_GREEN_MS + 4000);
    CHECK(junction_light(&j, 1) == LIGHT_GREEN);
}

static void test_requests_that_are_refused(void)
{
    Junction j;
    junction_init(&j, 0);
    CHECK(!junction_ambulance_arrived(&j, -1, 0));
    CHECK(!junction_ambulance_arrived(&j, NUMBER_OF_ROADS, 0));
    CHECK(junction_ambulance_arrived(&j, 1, 0));
    CHECK(!junction_ambulance_arrived(&j, 2, 0));
    CHECK(is_ambulance_tag("AMB-001"));
    CHECK(!is_ambulance_tag("CAR-123"));
    CHECK(!is_ambulance_tag(""));
}

static void test_clock_overflow(void)
{
    /* millis() on the ESP32 starts again at 0 after about 49 days. */
    Junction j;
    uint32_t start = UINT32_MAX - 4999;
    junction_init(&j, start);
    run(&j, start, 24000);
    CHECK(junction_light(&j, 1) == LIGHT_GREEN);
}

static void test_patient(void)
{
    Vitals healthy = {80, 97, 36.8f};
    Vitals low_oxygen = {80, 85, 36.8f};
    Vitals fever = {80, 97, 40.0f};
    Vitals loose_sensor = {0, 97, 36.8f};
    CHECK(check_patient(&healthy) == PATIENT_OK);
    CHECK(check_patient(&low_oxygen) == PATIENT_CRITICAL);
    CHECK(check_patient(&fever) == PATIENT_CRITICAL);
    CHECK(check_patient(&loose_sensor) == PATIENT_SENSOR_ERROR);
}

static void test_thingspeak_url(void)
{
    char url[160], too_small[20];
    Vitals vitals = {80, 97, 36.8f};
    CHECK(thingspeak_url(url, sizeof url, "KEY", &vitals));
    CHECK(strcmp(url, "https://api.thingspeak.com/update?api_key=KEY"
                      "&field1=80&field2=97&field3=36.8") == 0);
    CHECK(!thingspeak_url(too_small, sizeof too_small, "KEY", &vitals));
}

int main(void)
{
    test_normal_order();
    test_ambulance_gets_green_after_yellow_and_red();
    test_road_already_green_stays_green();
    test_arrival_during_yellow();
    test_lost_passed_signal();
    test_requests_that_are_refused();
    test_clock_overflow();
    test_patient();
    test_thingspeak_url();

    if (failures == 0)
        printf("All tests passed\n");
    return failures != 0;
}
