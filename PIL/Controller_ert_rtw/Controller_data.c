/*
 * File: Controller_data.c
 *
 * Code generated for Simulink model 'Controller'.
 *
 * Model version                  : 1.86
 * Simulink Coder version         : 24.1 (R2024a) 19-Nov-2023
 * C/C++ source code generated on : Mon Apr 20 15:14:10 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Atmel->AVR
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "Controller.h"

/* Block parameters (default storage) */
P_Controller_T Controller_P = {
  /* Mask Parameter: PIDController_D
   * Referenced by: '<S32>/Derivative Gain'
   */
  0.5F,

  /* Mask Parameter: PIDController_I
   * Referenced by: '<S36>/Integral Gain'
   */
  0.01F,

  /* Mask Parameter: PIDController_InitialConditionF
   * Referenced by: '<S34>/Filter'
   */
  0.0F,

  /* Mask Parameter: PIDController_InitialConditio_k
   * Referenced by: '<S39>/Integrator'
   */
  0.0F,

  /* Mask Parameter: PIDController_N
   * Referenced by: '<S42>/Filter Coefficient'
   */
  10.0F,

  /* Mask Parameter: PIDController_P
   * Referenced by: '<S44>/Proportional Gain'
   */
  20.0F,

  /* Mask Parameter: PIDController1_P
   * Referenced by: '<S94>/Proportional Gain'
   */
  6.0F,

  /* Computed Parameter: Integrator_gainval
   * Referenced by: '<S39>/Integrator'
   */
  0.05F,

  /* Computed Parameter: Filter_gainval
   * Referenced by: '<S34>/Filter'
   */
  0.05F
};

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
