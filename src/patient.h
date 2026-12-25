#ifndef PATIENT_H
#define PATIENT_H

/* Readings from the patient in the ambulance, and the message for ThingSpeak. */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ThingSpeak's free plan accepts one update every 15 seconds. */
#define SEND_INTERVAL_MS 15000

typedef struct {
    int heart_rate;       /* beats per minute */
    int oxygen;           /* percent */
    float temperature;    /* degrees Celsius */
} Vitals;

typedef enum { PATIENT_OK, PATIENT_CRITICAL, PATIENT_SENSOR_ERROR } PatientStatus;

/* A made-up patient whose oxygen falls after one minute. */
Vitals simulated_vitals(uint32_t now_ms);

PatientStatus check_patient(const Vitals *vitals);
const char *status_text(PatientStatus status);

/* Writes the address that stores one reading. Returns false if it doesn't fit. */
bool thingspeak_url(char *url, size_t size, const char *api_key, const Vitals *vitals);

#ifdef __cplusplus
}
#endif

#endif
