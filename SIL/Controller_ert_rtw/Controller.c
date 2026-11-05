/*
 * File: Controller.c
 *
 * Code generated for Simulink model 'Controller'.
 *
 * Model version                  : 1.84
 * Simulink Coder version         : 24.1 (R2024a) 19-Nov-2023
 * C/C++ source code generated on : Mon Apr 20 14:39:12 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Atmel->AVR (32-bit)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "Controller.h"
#include "Controller_private.h"
#include <math.h>
#include "rtwtypes.h"
#include "rt_nonfinite.h"
#include "rt_defines.h"

/* Block states (default storage) */
DW_Controller_T Controller_DW;

/* External inputs (root inport signals with default storage) */
ExtU_Controller_T Controller_U;

/* External outputs (root outports fed by signals with default storage) */
ExtY_Controller_T Controller_Y;

/* Real-time model */
static RT_MODEL_Controller_T Controller_M_;
RT_MODEL_Controller_T *const Controller_M = &Controller_M_;
real32_T rt_hypotf_snf(real32_T u0, real32_T u1)
{
  real32_T a;
  real32_T b;
  real32_T y;
  a = fabsf(u0);
  b = fabsf(u1);
  if (a < b) {
    a /= b;
    y = sqrtf(a * a + 1.0F) * b;
  } else if (a > b) {
    b /= a;
    y = sqrtf(b * b + 1.0F) * a;
  } else if (rtIsNaNF(b)) {
    y = (rtNaNF);
  } else {
    y = a * 1.41421354F;
  }

  return y;
}

real32_T rt_atan2f_snf(real32_T u0, real32_T u1)
{
  real32_T y;
  if (rtIsNaNF(u0) || rtIsNaNF(u1)) {
    y = (rtNaNF);
  } else if (rtIsInfF(u0) && rtIsInfF(u1)) {
    int32_T tmp;
    int32_T tmp_0;
    if (u0 > 0.0F) {
      tmp = 1;
    } else {
      tmp = -1;
    }

    if (u1 > 0.0F) {
      tmp_0 = 1;
    } else {
      tmp_0 = -1;
    }

    y = atan2f((real32_T)tmp, (real32_T)tmp_0);
  } else if (u1 == 0.0F) {
    if (u0 > 0.0F) {
      y = RT_PIF / 2.0F;
    } else if (u0 < 0.0F) {
      y = -(RT_PIF / 2.0F);
    } else {
      y = 0.0F;
    }
  } else {
    y = atan2f(u0, u1);
  }

  return y;
}

/* Model step function */
void Controller_step(void)
{
  int32_T ibmat;
  int32_T itilerow;
  int32_T targetIdx;
  real32_T a[3];
  real32_T minDist;
  real32_T projX;
  real32_T projY;
  real32_T px;
  real32_T py;
  real32_T t;
  real32_T vx;
  real32_T vy;
  boolean_T exitg1;

  /* Outputs for Atomic SubSystem: '<Root>/Controller' */
  /* MATLAB Function: '<S1>/Compute Errors' incorporates:
   *  Inport: '<Root>/raw_D_ref'
   *  Inport: '<Root>/thetaF'
   *  Inport: '<Root>/thetaL'
   *  Inport: '<Root>/vL'
   *  Inport: '<Root>/xF'
   *  Inport: '<Root>/xL'
   *  Inport: '<Root>/yF'
   *  Inport: '<Root>/yL'
   */
  if (!Controller_DW.initialized_not_empty) {
    a[0] = Controller_U.xL;
    a[1] = Controller_U.yL;
    a[2] = Controller_U.thetaL;
    for (targetIdx = 0; targetIdx < 3; targetIdx++) {
      ibmat = targetIdx * 1000;
      for (itilerow = 0; itilerow < 1000; itilerow++) {
        Controller_DW.trajBuffer[ibmat + itilerow] = a[targetIdx];
      }
    }

    Controller_DW.initialized_not_empty = true;
  }

  if (rt_hypotf_snf(Controller_U.xL -
                    Controller_DW.trajBuffer[Controller_DW.numPoints - 1],
                    Controller_U.yL -
                    Controller_DW.trajBuffer[Controller_DW.numPoints + 999]) >
      0.05F) {
    for (targetIdx = 0; targetIdx < 3; targetIdx++) {
      for (ibmat = 0; ibmat < 999; ibmat++) {
        itilerow = 1000 * targetIdx + ibmat;
        Controller_DW.trajBuffer[itilerow] = Controller_DW.trajBuffer[itilerow +
          1];
      }
    }

    Controller_DW.trajBuffer[999] = Controller_U.xL;
    Controller_DW.trajBuffer[1999] = Controller_U.yL;
    Controller_DW.trajBuffer[2999] = Controller_U.thetaL;
  }

  Controller_Y.D_ref = ((Controller_U.raw_D_ref + 1.0F) + 1.0F) + 0.2F *
    Controller_U.vL;
  if (Controller_DW.numPoints < -2147483448) {
    targetIdx = MIN_int32_T;
  } else {
    targetIdx = Controller_DW.numPoints - 200;
  }

  if (Controller_DW.lastClosestIdx < -2147483628) {
    ibmat = MIN_int32_T;
  } else {
    ibmat = Controller_DW.lastClosestIdx - 20;
  }

  if (targetIdx <= 1) {
    targetIdx = 1;
  }

  if (targetIdx >= ibmat) {
    ibmat = targetIdx;
  }

  minDist = 1.0E+6F;
  projX = Controller_DW.trajBuffer[Controller_DW.lastClosestIdx - 1];
  projY = Controller_DW.trajBuffer[Controller_DW.lastClosestIdx + 999];
  if (Controller_DW.numPoints < -2147483647) {
    targetIdx = MIN_int32_T;
  } else {
    targetIdx = Controller_DW.numPoints - 1;
  }

  for (itilerow = ibmat; itilerow <= targetIdx; itilerow++) {
    px = Controller_DW.trajBuffer[itilerow - 1];
    vx = Controller_DW.trajBuffer[itilerow] - px;
    py = Controller_DW.trajBuffer[itilerow + 999];
    vy = Controller_DW.trajBuffer[itilerow + 1000] - py;
    t = fmaxf(0.0F, fminf(1.0F, ((Controller_U.xF - px) * vx + (Controller_U.yF
      - py) * vy) / ((vx * vx + vy * vy) + 1.0E-6F)));
    px += t * vx;
    py += t * vy;
    vy = rt_hypotf_snf(px - Controller_U.xF, py - Controller_U.yF);
    if (vy < minDist) {
      minDist = vy;
      Controller_DW.lastClosestIdx = itilerow;
      projX = px;
      projY = py;
    }
  }

  minDist = Controller_U.xF - projX;
  py = Controller_U.yF - projY;
  vy = rt_hypotf_snf(minDist, py);
  Controller_Y.D_mesure = fminf(1.0F, vy / 0.35F) * vy;
  if (Controller_DW.lastClosestIdx < Controller_DW.numPoints) {
    Controller_Y.D_mesure += rt_hypotf_snf
      (Controller_DW.trajBuffer[Controller_DW.lastClosestIdx] - projX,
       Controller_DW.trajBuffer[Controller_DW.lastClosestIdx + 1000] - projY);
    targetIdx = Controller_DW.numPoints - 1;
    for (ibmat = Controller_DW.lastClosestIdx + 1; ibmat <= targetIdx; ibmat++)
    {
      Controller_Y.D_mesure += rt_hypotf_snf(Controller_DW.trajBuffer[ibmat] -
        Controller_DW.trajBuffer[ibmat - 1], Controller_DW.trajBuffer[ibmat +
        1000] - Controller_DW.trajBuffer[ibmat + 999]);
    }
  }

  projX = 0.0F;
  targetIdx = Controller_DW.numPoints - 1;
  ibmat = Controller_DW.numPoints - 1;
  exitg1 = false;
  while ((!exitg1) && (ibmat + 1 > 1)) {
    projX += rt_hypotf_snf(Controller_DW.trajBuffer[ibmat] -
      Controller_DW.trajBuffer[ibmat - 1], Controller_DW.trajBuffer[ibmat + 1000]
      - Controller_DW.trajBuffer[ibmat + 999]);
    if (projX >= Controller_Y.D_ref) {
      targetIdx = ibmat;
      exitg1 = true;
    } else {
      ibmat--;
    }
  }

  if (projX < Controller_Y.D_ref) {
    targetIdx = 0;
  }

  projX = Controller_Y.D_mesure - Controller_Y.D_ref;
  if (Controller_DW.lastClosestIdx < Controller_DW.numPoints) {
    projY = Controller_DW.trajBuffer[Controller_DW.lastClosestIdx] -
      Controller_DW.trajBuffer[Controller_DW.lastClosestIdx - 1];
    vy = Controller_DW.trajBuffer[Controller_DW.lastClosestIdx + 1000] -
      Controller_DW.trajBuffer[Controller_DW.lastClosestIdx + 999];
    t = rt_hypotf_snf(projY, vy);
    if (t > 1.0E-6F) {
      Controller_Y.eY = -(vy / t) * minDist + projY / t * py;
    } else {
      Controller_Y.eY = 0.0F;
    }
  } else {
    Controller_Y.eY = 0.0F;
  }

  Controller_Y.yaw_ref = Controller_DW.trajBuffer[targetIdx + 2000];
  projY = Controller_Y.yaw_ref - Controller_U.thetaF;
  minDist = rt_atan2f_snf(sinf(projY), cosf(projY)) - 0.5F * Controller_Y.eY;

  /* Gain: '<S42>/Filter Coefficient' incorporates:
   *  DiscreteIntegrator: '<S34>/Filter'
   *  Gain: '<S32>/Derivative Gain'
   *  Sum: '<S34>/SumD'
   */
  projY = (0.5F * projX - Controller_DW.Filter_DSTATE) * 10.0F;

  /* MATLAB Function: '<S1>/MATLAB Function' incorporates:
   *  Inport: '<Root>/mode'
   */
  switch ((int32_T)Controller_U.mode) {
   case 0:
    /* Outport: '<Root>/Commande longitudinale' */
    Controller_Y.Commandelongitudinale = 0.0F;

    /* Outport: '<Root>/Commande latérale' */
    Controller_Y.Commandelatrale = 0.0F;
    break;

   case 1:
    /* Outport: '<Root>/Commande longitudinale' */
    Controller_Y.Commandelongitudinale = 0.0F;

    /* Outport: '<Root>/Commande latérale' */
    Controller_Y.Commandelatrale = 0.0F;
    break;

   case 2:
    /* Outport: '<Root>/Commande longitudinale' incorporates:
     *  DiscreteIntegrator: '<S39>/Integrator'
     *  Gain: '<S44>/Proportional Gain'
     *  Sum: '<S48>/Sum'
     */
    Controller_Y.Commandelongitudinale = (20.0F * projX +
      Controller_DW.Integrator_DSTATE) + projY;

    /* Outport: '<Root>/Commande latérale' incorporates:
     *  Gain: '<S94>/Proportional Gain'
     *  MATLAB Function: '<S1>/Compute Errors'
     */
    Controller_Y.Commandelatrale = 6.0F * rt_atan2f_snf(sinf(minDist), cosf
      (minDist));
    break;

   case 3:
    /* Outport: '<Root>/Commande longitudinale' */
    Controller_Y.Commandelongitudinale = 0.0F;

    /* Outport: '<Root>/Commande latérale' */
    Controller_Y.Commandelatrale = 0.0F;
    break;

   default:
    /* Outport: '<Root>/Commande longitudinale' */
    Controller_Y.Commandelongitudinale = 0.0F;

    /* Outport: '<Root>/Commande latérale' */
    Controller_Y.Commandelatrale = 0.0F;
    break;
  }

  /* End of MATLAB Function: '<S1>/MATLAB Function' */

  /* Update for DiscreteIntegrator: '<S39>/Integrator' incorporates:
   *  Gain: '<S36>/Integral Gain'
   */
  Controller_DW.Integrator_DSTATE += 0.01F * projX * 0.05F;

  /* Update for DiscreteIntegrator: '<S34>/Filter' */
  Controller_DW.Filter_DSTATE += 0.05F * projY;

  /* End of Outputs for SubSystem: '<Root>/Controller' */

  /* Outport: '<Root>/yaw_mesure' incorporates:
   *  Inport: '<Root>/thetaF'
   */
  Controller_Y.yaw_mesure = Controller_U.thetaF;

  /* Outport: '<Root>/x_L' incorporates:
   *  Inport: '<Root>/xL'
   */
  Controller_Y.x_L = Controller_U.xL;

  /* Outport: '<Root>/y_L' incorporates:
   *  Inport: '<Root>/yL'
   */
  Controller_Y.y_L = Controller_U.yL;

  /* Outport: '<Root>/yaw L' incorporates:
   *  Inport: '<Root>/thetaL'
   */
  Controller_Y.yawL = Controller_U.thetaL;

  /* Outport: '<Root>/x_F' incorporates:
   *  Inport: '<Root>/xF'
   */
  Controller_Y.x_F = Controller_U.xF;

  /* Outport: '<Root>/y_F' incorporates:
   *  Inport: '<Root>/yF'
   */
  Controller_Y.y_F = Controller_U.yF;

  /* Outport: '<Root>/yawF' incorporates:
   *  Inport: '<Root>/thetaF'
   */
  Controller_Y.yawF = Controller_U.thetaF;
}

/* Model initialize function */
void Controller_initialize(void)
{
  /* SystemInitialize for Atomic SubSystem: '<Root>/Controller' */
  /* SystemInitialize for MATLAB Function: '<S1>/Compute Errors' */
  Controller_DW.numPoints = 1000;
  Controller_DW.lastClosestIdx = 1000;

  /* End of SystemInitialize for SubSystem: '<Root>/Controller' */
}

/* Model terminate function */
void Controller_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
