#include "patient.h"

#include <stdio.h>

Vitals simulated_vitals(uint32_t now_ms)
{
    uint32_t second = now_ms / 1000;
    Vitals vitals = {82 + (int)(second % 5), 97, 36.8f};

    if (second >= 60) {
        vitals.heart_rate = 118 + (int)(second % 7);
        vitals.oxygen = 87;
        vitals.temperature = 37.4f;
    }
    return vitals;
}

PatientStatus check_patient(const Vitals *vitals)
{
    /* Values no living patient has mean that a sensor is loose or broken. */
    if (vitals->heart_rate <= 0 || vitals->heart_rate > 300 ||
        vitals->oxygen <= 0 || vitals->oxygen > 100 ||
        !(vitals->temperature > 20.0f && vitals->temperature < 45.0f))
        return PATIENT_SENSOR_ERROR;

    /* Simple example limits, not medical advice. */
    if (vitals->heart_rate < 45 || vitals->heart_rate > 130 ||
        vitals->oxygen < 90 ||
        vitals->temperature < 35.0f || vitals->temperature > 39.5f)
        return PATIENT_CRITICAL;

    return PATIENT_OK;
}

const char *status_text(PatientStatus status)
{
    switch (status) {
    case PATIENT_OK: return "ok";
    case PATIENT_CRITICAL: return "CRITICAL";
    default: return "sensor error";
    }
}

bool thingspeak_url(char *url, size_t size, const char *api_key, const Vitals *vitals)
{
    int length = snprintf(url, size,
                          "https://api.thingspeak.com/update?api_key=%s"
                          "&field1=%d&field2=%d&field3=%.1f",
                          api_key, vitals->heart_rate, vitals->oxygen,
                          (double)vitals->temperature);
    return length > 0 && (size_t)length < size;
}
