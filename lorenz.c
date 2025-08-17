#include <stdio.h>

#include <gsl/gsl_errno.h>
#include <gsl/gsl_odeiv2.h>

#define CPLOTLIB_IMPLEMENTATION
#include "cplotlib.h"

int deriv(double t, const double y[], double dydt[], void *Params) {
    (void) t;
    const double* p = (double*)Params;
    const double sigma = p[0];
    const double rho = p[1];
    const double beta = p[2];
    dydt[0] = sigma*(y[1] - y[0]);
    dydt[1] = y[0]*(rho - y[2]) - y[1];
    dydt[2] = y[0]*y[1] - beta*y[2];
    return GSL_SUCCESS;
}

#define N 3000
int main() {
    const double sigma = 10.0;
    const double rho = 28.0;
    const double beta = 8.0/3.0;
    double params[3] = {sigma, rho, beta};
    gsl_odeiv2_system sys = {
        .function = deriv,
        .jacobian = NULL,
        .dimension = 3,
        .params = (void*)params
    };
    const double hstart = 1e-3;
    const double epsabs = 1e-3;
    const double epsrel = 0.0;

    gsl_odeiv2_driver *driver = gsl_odeiv2_driver_alloc_y_new(&sys, gsl_odeiv2_step_rkf45, hstart, epsabs, epsrel);
    double t = 0.0;
    double t_max = 50.0;
    const double dt = t_max/N;
    // double ys[N][3];
    double x[N], y[N], z[N];
    double state[3] = {1.0, 0.0, 0.0};
    for (size_t i = 0; i < N; i++) {
        const double t_i = i*dt;
        gsl_odeiv2_driver_apply(driver, &t, t_i, state);
        x[i] = state[0];
        y[i] = state[1];
        z[i] = state[2];
    }
    (void) y;
    cpl_plot(x, z, "");
    cpl_xlabel("x");
    cpl_ylabel("z");
    cpl_savefig("lorenz.jpg");
    return 0;
}