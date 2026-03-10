/**
 * Pointers — The Most Important Concept in C for Embedded
 *
 * A pointer stores the MEMORY ADDRESS of another variable.
 * In embedded:
 *   - Hardware registers are just memory addresses
 *   - Passing large arrays to functions uses pointers (no copying)
 *   - Embedded Coder generated code uses pointers extensively
 */

#include <stdio.h>
#include <stdint.h>

/* ── 1. Basic Pointer ───────────────────────────────────────────────────── */

void basic_pointer_demo(void) {
    float value = 3.14f;
    float *ptr  = &value;   /* ptr holds the ADDRESS of value */

    printf("value      = %.2f\n", value);
    printf("address    = %p\n",   (void*)ptr);
    printf("via ptr    = %.2f\n", *ptr);   /* dereference — read through pointer */

    *ptr = 9.99f;           /* write through pointer — changes 'value' */
    printf("after write: value = %.2f\n", value);
}

/* ── 2. Pointer as Function Parameter ──────────────────────────────────── */

/* Without pointer — function gets a COPY, original unchanged */
void no_effect(float x) {
    x = 999.0f;  /* Only changes the local copy */
}

/* With pointer — function modifies the ORIGINAL */
void with_effect(float *x) {
    *x = 999.0f;  /* Modifies whatever address is passed in */
}

/* ── 3. Arrays and Pointers ─────────────────────────────────────────────── */

/* Passing an array to a function — actually passes a pointer to first element */
void update_state(float *x, int n, float new_val) {
    int i;
    for (i = 0; i < n; i++) {
        x[i] = new_val + i;
    }
}

/* ── 4. Hardware Register Access (Embedded Pattern) ─────────────────────── */
/* 
 * On a real microcontroller, hardware registers live at fixed memory addresses.
 * You tell C where to find them using a pointer cast.
 * Example: Hercules TMS570 GPIO data register at address 0xFFF7BC54
 *
 * #define GPIO_DATA_REG  (*((volatile uint32_t*)0xFFF7BC54))
 * GPIO_DATA_REG = 0x01;   // Write to hardware register
 *
 * 'volatile' tells compiler: this memory can change outside of program control
 * (important for hardware registers and interrupt-driven variables)
 */

/* ── Main ───────────────────────────────────────────────────────────────── */

int main(void) {
    printf("=== Pointers Demo ===\n\n");

    printf("-- Basic Pointer --\n");
    basic_pointer_demo();

    printf("\n-- Function Parameters --\n");
    float a = 1.0f, b = 1.0f;
    no_effect(a);
    printf("After no_effect(a): a = %.1f  (unchanged)\n", a);
    with_effect(&b);
    printf("After with_effect(&b): b = %.1f  (changed)\n", b);

    printf("\n-- Array Pointer --\n");
    float state[4] = {0};
    update_state(state, 4, 10.0f);
    printf("State: %.0f %.0f %.0f %.0f\n", state[0], state[1], state[2], state[3]);

    return 0;
}
