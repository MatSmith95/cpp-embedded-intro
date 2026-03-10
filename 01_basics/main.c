/**
 * C Basics — Variables, Types, Functions, Arrays
 * 
 * In embedded C, choosing the RIGHT data type matters.
 * A float uses 4 bytes. A uint8_t uses 1 byte.
 * On a microcontroller with 64KB RAM, every byte counts.
 */

#include <stdio.h>   /* Standard I/O — printf() */
#include <stdint.h>  /* Fixed-width types — uint8_t, int16_t etc. */
#include <stdbool.h> /* bool, true, false */

/* ── 1. Data Types ──────────────────────────────────────────────────────── */

void data_types_demo(void) {
    /* Fixed-width integer types — use these in embedded, not 'int' */
    uint8_t  byte_val  = 255;       /* 0 to 255            (1 byte) */
    int16_t  short_val = -1000;     /* -32768 to 32767     (2 bytes) */
    uint32_t word_val  = 100000;    /* 0 to 4,294,967,295  (4 bytes) */

    /* Floating point — used for control calculations */
    float  f_val = 3.14f;           /* 32-bit float  (4 bytes) */
    double d_val = 3.14159265358;   /* 64-bit double (8 bytes) */

    /* Boolean */
    bool flag = true;

    printf("uint8:  %u\n", byte_val);
    printf("int16:  %d\n", short_val);
    printf("float:  %.2f\n", f_val);
    printf("bool:   %s\n", flag ? "true" : "false");
}

/* ── 2. Functions ───────────────────────────────────────────────────────── */

/* Function declaration (prototype) — tells compiler the function exists */
float compute_average(float a, float b);

/* Function definition */
float compute_average(float a, float b) {
    return (a + b) / 2.0f;
}

/* ── 3. Arrays ──────────────────────────────────────────────────────────── */

void arrays_demo(void) {
    /* Fixed-size array — common in embedded (no dynamic allocation) */
    float state[4] = {0.5f, 0.1f, 0.02f, 0.0f};  /* [h, h_dot, phi, phi_dot] */
    
    int i;
    printf("State vector: ");
    for (i = 0; i < 4; i++) {
        printf("%.3f ", state[i]);
    }
    printf("\n");

    /* 2D array — for matrices (e.g. K gain matrix) */
    float K[2][4] = {
        {2.5f, 1.2f, 0.0f, 0.0f},   /* height gains */
        {0.0f, 0.0f, 3.1f, 0.8f}    /* roll gains   */
    };

    printf("K[1][2] = %.1f\n", K[1][2]);  /* Roll position gain */
}

/* ── Main ───────────────────────────────────────────────────────────────── */

int main(void) {
    printf("=== C Basics Demo ===\n\n");

    printf("-- Data Types --\n");
    data_types_demo();

    printf("\n-- Functions --\n");
    float avg = compute_average(3.0f, 7.0f);
    printf("Average of 3 and 7 = %.1f\n", avg);

    printf("\n-- Arrays --\n");
    arrays_demo();

    return 0;
}
