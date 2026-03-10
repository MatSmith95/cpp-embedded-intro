/**
 * Structs (C) and Classes (C++)
 *
 * Structs group related data together.
 * Classes add functions (methods) to structs — used to model controllers.
 * 
 * Embedded Coder generates C code using structs to hold state.
 * C++ classes are used for cleaner controller organisation.
 */

#include <stdio.h>
#include <string.h>

/* ── 1. C Struct ────────────────────────────────────────────────────────── */

/* A struct to hold vehicle state (matches our state space vector) */
typedef struct {
    float h;        /* ride height (m) */
    float h_dot;    /* vertical velocity (m/s) */
    float phi;      /* roll angle (rad) */
    float phi_dot;  /* roll rate (rad/s) */
} VehicleState;

/* A struct to hold controller gains */
typedef struct {
    float K[2][4];  /* 2x4 gain matrix */
    float L[4][2];  /* 4x2 observer gain */
    float Ad[4][4]; /* discrete A matrix */
    float Bd[4][2]; /* discrete B matrix */
} ControllerGains;

void struct_demo(void) {
    VehicleState state = {0.5f, 0.0f, 0.02f, 0.0f};
    printf("Height: %.3f m | Roll: %.3f rad\n", state.h, state.phi);

    /* Pointer to struct — used extensively in generated code */
    VehicleState *p = &state;
    p->h = 0.6f;   /* Arrow operator accesses member via pointer */
    printf("Updated height: %.3f m\n", p->h);
}

/* ── 2. C++ Class — State Space Controller ──────────────────────────────── */

class StateSpaceController {
private:
    /* Private data — only accessible inside the class */
    float x_hat[4];      /* State estimates */
    float u_prev[2];     /* Previous control output */
    float K[2][4];       /* Controller gain matrix */
    float h_sp;          /* Height setpoint */
    float phi_sp;        /* Roll setpoint */

public:
    /* Constructor — called when object is created */
    StateSpaceController(float height_setpoint, float roll_setpoint) {
        h_sp   = height_setpoint;
        phi_sp = roll_setpoint;

        /* Initialise state estimates and outputs to zero */
        for (int i = 0; i < 4; i++) x_hat[i]  = 0.0f;
        for (int i = 0; i < 2; i++) u_prev[i]  = 0.0f;

        /* Example gain values (from Python design script) */
        K[0][0]=2.5f; K[0][1]=1.2f; K[0][2]=0.0f; K[0][3]=0.0f; /* height */
        K[1][0]=0.0f; K[1][1]=0.0f; K[1][2]=3.1f; K[1][3]=0.8f; /* roll   */
    }

    /* Compute control output — called every scan cycle */
    void compute(float h_meas, float phi_meas, float &u1, float &u2) {
        /* Control law: u = -K*(x_hat - x_ref) */
        u1 = -(K[0][0]*(x_hat[0]-h_sp)   + K[0][1]*x_hat[1]
              + K[0][2]*(x_hat[2]-phi_sp) + K[0][3]*x_hat[3]);

        u2 = -(K[1][0]*(x_hat[0]-h_sp)   + K[1][1]*x_hat[1]
              + K[1][2]*(x_hat[2]-phi_sp) + K[1][3]*x_hat[3]);

        /* Simplified: use measurements directly as state estimates */
        x_hat[0] = h_meas;
        x_hat[2] = phi_meas;

        u_prev[0] = u1;
        u_prev[1] = u2;
    }

    /* Mixer — virtual inputs to track commands */
    void mix(float u1, float u2, float &h_port, float &h_stbd) {
        h_port = h_sp + u1 + u2;
        h_stbd = h_sp + u1 - u2;
    }
};

/* ── Main ───────────────────────────────────────────────────────────────── */

int main(void) {
    printf("=== Structs and Classes Demo ===\n\n");

    printf("-- C Struct --\n");
    struct_demo();

    printf("\n-- C++ Controller Class --\n");
    StateSpaceController ctrl(0.5f, 0.0f);  /* setpoints: 0.5m height, 0 roll */

    float u1, u2, h_port, h_stbd;
    ctrl.compute(0.3f, 0.05f, u1, u2);     /* measured: h=0.3m, phi=0.05rad */
    ctrl.mix(u1, u2, h_port, h_stbd);

    printf("u1=%.3f  u2=%.3f\n", u1, u2);
    printf("h_port=%.3f  h_stbd=%.3f\n", h_port, h_stbd);

    return 0;
}
