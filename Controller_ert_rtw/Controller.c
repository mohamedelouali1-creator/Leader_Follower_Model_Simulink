/*
 * File: Controller.c
 *
 * Code generated for Simulink model 'Controller'.
 *
 * Model version                  : 1.90
 * Simulink Coder version         : 24.1 (R2024a) 19-Nov-2023
 * C/C++ source code generated on : Wed Apr 22 19:23:12 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Atmel->AVR
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "Controller.h"
#include "Controller_private.h"
#include "rt_nonfinite.h"
#include <math.h>
#include "rtwtypes.h"
#include "rt_defines.h"

/* Block signals (default storage) */
B_Controller_T Controller_B;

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
  a = (real32_T)fabs((real_T)u0);
  b = (real32_T)fabs((real_T)u1);
  if (a < b) {
    a /= b;
    y = (real32_T)sqrt((real_T)(a * a + 1.0F)) * b;
  } else if (a > b) {
    b /= a;
    y = (real32_T)sqrt((real_T)(b * b + 1.0F)) * a;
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
  int16_T tmp;
  int16_T tmp_0;
  if (rtIsNaNF(u0) || rtIsNaNF(u1)) {
    y = (rtNaNF);
  } else if (rtIsInfF(u0) && rtIsInfF(u1)) {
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

    y = (real32_T)atan2((real_T)tmp, (real_T)tmp_0);
  } else if (u1 == 0.0F) {
    if (u0 > 0.0F) {
      y = RT_PIF / 2.0F;
    } else if (u0 < 0.0F) {
      y = -(RT_PIF / 2.0F);
    } else {
      y = 0.0F;
    }
  } else {
    y = (real32_T)atan2((real_T)u0, (real_T)u1);
  }

  return y;
}

/* Model step function */
void Controller_step(void)
{
  int32_T qY;
  int32_T targetIdx;
  real32_T distToTraj;
  real32_T minDist;
  real32_T normT;
  real32_T projX;
  real32_T projY;
  real32_T px;
  real32_T py;
  real32_T vx;
  int16_T ibmat;
  int16_T itilerow;
  int16_T jcol;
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
    Controller_B.a[0] = Controller_U.xL;
    Controller_B.a[1] = Controller_U.yL;
    Controller_B.a[2] = Controller_U.thetaL;
    for (jcol = 0; jcol < 3; jcol++) {
      ibmat = (int16_T)(jcol * 200);
      for (itilerow = 0; itilerow < 200; itilerow++) {
        Controller_DW.trajBuffer[(int16_T)(ibmat + itilerow)] =
          Controller_B.a[jcol];
      }
    }

    Controller_DW.initialized_not_empty = true;
  }

  if (rt_hypotf_snf(Controller_U.xL - Controller_DW.trajBuffer[(int16_T)
                    ((int16_T)Controller_DW.numPoints - 1)], Controller_U.yL -
                    Controller_DW.trajBuffer[(int16_T)((int16_T)
        Controller_DW.numPoints + 199)]) > 0.05F) {
    for (jcol = 0; jcol < 3; jcol++) {
      for (ibmat = 0; ibmat < 199; ibmat++) {
        itilerow = (int16_T)((int16_T)(200 * jcol) + ibmat);
        Controller_DW.trajBuffer[itilerow] = Controller_DW.trajBuffer[(int16_T)
          (itilerow + 1)];
      }
    }

    Controller_DW.trajBuffer[199] = Controller_U.xL;
    Controller_DW.trajBuffer[399] = Controller_U.yL;
    Controller_DW.trajBuffer[599] = Controller_U.thetaL;
  }

  Controller_Y.D_ref = ((Controller_U.raw_D_ref + 1.0F) + 1.0F) + 0.2F *
    Controller_U.vL;
  if (Controller_DW.numPoints < -2147483578L) {
    targetIdx = MIN_int32_T;
  } else {
    targetIdx = (int32_T)(Controller_DW.numPoints - 70L);
  }

  if (Controller_DW.lastClosestIdx < -2147483628L) {
    qY = MIN_int32_T;
  } else {
    qY = (int32_T)(Controller_DW.lastClosestIdx - 20L);
  }

  if (targetIdx <= 1L) {
    targetIdx = 1L;
  }

  if (targetIdx >= qY) {
    qY = targetIdx;
  }

  minDist = 1.0E+6F;
  projX = Controller_DW.trajBuffer[(int16_T)((int16_T)
    Controller_DW.lastClosestIdx - 1)];
  projY = Controller_DW.trajBuffer[(int16_T)((int16_T)
    Controller_DW.lastClosestIdx + 199)];
  if (Controller_DW.numPoints < -2147483647L) {
    targetIdx = MIN_int32_T;
  } else {
    targetIdx = (int32_T)(Controller_DW.numPoints - 1L);
  }

  while (qY <= targetIdx) {
    px = Controller_DW.trajBuffer[(int16_T)((int16_T)qY - 1)];
    vx = Controller_DW.trajBuffer[(int16_T)((int16_T)(int32_T)(qY + 1L) - 1)] -
      px;
    py = Controller_DW.trajBuffer[(int16_T)((int16_T)qY + 199)];
    distToTraj = Controller_DW.trajBuffer[(int16_T)((int16_T)(int32_T)(qY + 1L)
      + 199)] - py;
    normT = ((Controller_U.xF - px) * vx + (Controller_U.yF - py) * distToTraj) /
      ((vx * vx + distToTraj * distToTraj) + 1.0E-6F);
    if ((normT >= 1.0F) || rtIsNaNF(normT)) {
      normT = 1.0F;
    }

    if (normT <= 0.0F) {
      normT = 0.0F;
    }

    px += normT * vx;
    py += normT * distToTraj;
    distToTraj = rt_hypotf_snf(px - Controller_U.xF, py - Controller_U.yF);
    if (distToTraj < minDist) {
      minDist = distToTraj;
      Controller_DW.lastClosestIdx = qY;
      projX = px;
      projY = py;
    }

    qY++;
  }

  minDist = Controller_U.xF - projX;
  py = Controller_U.yF - projY;
  distToTraj = rt_hypotf_snf(minDist, py);
  normT = distToTraj / 0.35F;
  if ((normT >= 1.0F) || rtIsNaNF(normT)) {
    normT = 1.0F;
  }

  Controller_Y.D_mesure = normT * distToTraj;
  if (Controller_DW.lastClosestIdx < Controller_DW.numPoints) {
    Controller_Y.D_mesure += rt_hypotf_snf(Controller_DW.trajBuffer[(int16_T)
      ((int16_T)(int32_T)(Controller_DW.lastClosestIdx + 1L) - 1)] - projX,
      Controller_DW.trajBuffer[(int16_T)((int16_T)(int32_T)
      (Controller_DW.lastClosestIdx + 1L) + 199)] - projY);
    for (targetIdx = (int32_T)(Controller_DW.lastClosestIdx + 1L); targetIdx <=
         (int32_T)(Controller_DW.numPoints - 1L); targetIdx++) {
      Controller_Y.D_mesure += rt_hypotf_snf(Controller_DW.trajBuffer[(int16_T)
        ((int16_T)(int32_T)(targetIdx + 1L) - 1)] - Controller_DW.trajBuffer
        [(int16_T)((int16_T)targetIdx - 1)], Controller_DW.trajBuffer[(int16_T)
        ((int16_T)(int32_T)(targetIdx + 1L) + 199)] - Controller_DW.trajBuffer
        [(int16_T)((int16_T)targetIdx + 199)]);
    }
  }

  projX = 0.0F;
  targetIdx = Controller_DW.numPoints;
  qY = Controller_DW.numPoints;
  exitg1 = false;
  while ((!exitg1) && (qY > 1L)) {
    projX += rt_hypotf_snf(Controller_DW.trajBuffer[(int16_T)((int16_T)qY - 1)]
      - Controller_DW.trajBuffer[(int16_T)((int16_T)(int32_T)(qY - 1L) - 1)],
      Controller_DW.trajBuffer[(int16_T)((int16_T)qY + 199)] -
      Controller_DW.trajBuffer[(int16_T)((int16_T)(int32_T)(qY - 1L) + 199)]);
    if (projX >= Controller_Y.D_ref) {
      targetIdx = qY;
      exitg1 = true;
    } else {
      qY--;
    }
  }

  if (projX < Controller_Y.D_ref) {
    targetIdx = 1L;
  }

  projX = Controller_Y.D_mesure - Controller_Y.D_ref;
  if (Controller_DW.lastClosestIdx < Controller_DW.numPoints) {
    projY = Controller_DW.trajBuffer[(int16_T)((int16_T)(int32_T)
      (Controller_DW.lastClosestIdx + 1L) - 1)] - Controller_DW.trajBuffer
      [(int16_T)((int16_T)Controller_DW.lastClosestIdx - 1)];
    distToTraj = Controller_DW.trajBuffer[(int16_T)((int16_T)(int32_T)
      (Controller_DW.lastClosestIdx + 1L) + 199)] - Controller_DW.trajBuffer
      [(int16_T)((int16_T)Controller_DW.lastClosestIdx + 199)];
    normT = rt_hypotf_snf(projY, distToTraj);
    if (normT > 1.0E-6F) {
      Controller_Y.eY = -(distToTraj / normT) * minDist + projY / normT * py;
    } else {
      Controller_Y.eY = 0.0F;
    }
  } else {
    Controller_Y.eY = 0.0F;
  }

  Controller_Y.yaw_ref = Controller_DW.trajBuffer[(int16_T)((int16_T)targetIdx +
    399)];
  projY = Controller_Y.yaw_ref - Controller_U.thetaF;
  projY = rt_atan2f_snf((real32_T)sin((real_T)projY), (real32_T)cos((real_T)
    projY)) - 0.5F * Controller_Y.eY;

  /* Gain: '<S42>/Filter Coefficient' incorporates:
   *  DiscreteIntegrator: '<S34>/Filter'
   *  Gain: '<S32>/Derivative Gain'
   *  Sum: '<S34>/SumD'
   */
  minDist = (Controller_P.PIDController_D * projX - Controller_DW.Filter_DSTATE)
    * Controller_P.PIDController_N;

  /* Outport: '<Root>/Commande longitudinale' incorporates:
   *  MATLAB Function: '<S1>/MATLAB Function'
   */
  Controller_Y.Commandelongitudinale = 0.0F;

  /* Outport: '<Root>/Commande latérale' incorporates:
   *  MATLAB Function: '<S1>/MATLAB Function'
   */
  Controller_Y.Commandelatrale = 0.0F;

  /* MATLAB Function: '<S1>/MATLAB Function' incorporates:
   *  Inport: '<Root>/mode'
   */
  if (Controller_U.mode == 2.0F) {
    /* Outport: '<Root>/Commande longitudinale' incorporates:
     *  DiscreteIntegrator: '<S39>/Integrator'
     *  Gain: '<S44>/Proportional Gain'
     *  Sum: '<S48>/Sum'
     */
    Controller_Y.Commandelongitudinale = (Controller_P.PIDController_P * projX +
      Controller_DW.Integrator_DSTATE) + minDist;

    /* Outport: '<Root>/Commande latérale' incorporates:
     *  Gain: '<S94>/Proportional Gain'
     *  MATLAB Function: '<S1>/Compute Errors'
     */
    Controller_Y.Commandelatrale = Controller_P.PIDController1_P * rt_atan2f_snf
      ((real32_T)sin((real_T)projY), (real32_T)cos((real_T)projY));
  }

  /* Update for DiscreteIntegrator: '<S39>/Integrator' incorporates:
   *  Gain: '<S36>/Integral Gain'
   */
  Controller_DW.Integrator_DSTATE += Controller_P.PIDController_I * projX *
    Controller_P.Integrator_gainval;

  /* Update for DiscreteIntegrator: '<S34>/Filter' */
  Controller_DW.Filter_DSTATE += Controller_P.Filter_gainval * minDist;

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
  /* Registration code */

  /* initialize non-finites */
  rt_InitInfAndNaN(sizeof(real_T));

  /* SystemInitialize for Atomic SubSystem: '<Root>/Controller' */
  /* InitializeConditions for DiscreteIntegrator: '<S39>/Integrator' */
  Controller_DW.Integrator_DSTATE = Controller_P.PIDController_InitialConditio_k;

  /* InitializeConditions for DiscreteIntegrator: '<S34>/Filter' */
  Controller_DW.Filter_DSTATE = Controller_P.PIDController_InitialConditionF;

  /* SystemInitialize for MATLAB Function: '<S1>/Compute Errors' */
  Controller_DW.numPoints = 200L;
  Controller_DW.lastClosestIdx = 200L;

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
