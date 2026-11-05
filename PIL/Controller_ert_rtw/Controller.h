/*
 * File: Controller.h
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

#ifndef Controller_h_
#define Controller_h_
#ifndef Controller_COMMON_INCLUDES_
#define Controller_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#endif                                 /* Controller_COMMON_INCLUDES_ */

#include "Controller_types.h"
#include "rtGetNaN.h"
#include "rt_nonfinite.h"
#include <stddef.h>

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Block signals (default storage) */
typedef struct {
  real32_T a[3];
} B_Controller_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real32_T Integrator_DSTATE;          /* '<S39>/Integrator' */
  real32_T Filter_DSTATE;              /* '<S34>/Filter' */
  real32_T trajBuffer[600];            /* '<S1>/Compute Errors' */
  int32_T numPoints;                   /* '<S1>/Compute Errors' */
  int32_T lastClosestIdx;              /* '<S1>/Compute Errors' */
  boolean_T initialized_not_empty;     /* '<S1>/Compute Errors' */
} DW_Controller_T;

/* External inputs (root inport signals with default storage) */
typedef struct {
  real32_T xL;                         /* '<Root>/xL' */
  real32_T yL;                         /* '<Root>/yL' */
  real32_T vL;                         /* '<Root>/vL' */
  real32_T thetaL;                     /* '<Root>/thetaL' */
  real32_T xF;                         /* '<Root>/xF' */
  real32_T yF;                         /* '<Root>/yF' */
  real32_T thetaF;                     /* '<Root>/thetaF' */
  real32_T raw_D_ref;                  /* '<Root>/raw_D_ref' */
  real32_T mode;                       /* '<Root>/mode' */
} ExtU_Controller_T;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  real32_T eY;                         /* '<Root>/eY' */
  real32_T D_ref;                      /* '<Root>/D_ref' */
  real32_T D_mesure;                   /* '<Root>/D_mesure' */
  real32_T yaw_ref;                    /* '<Root>/yaw_ref' */
  real32_T yaw_mesure;                 /* '<Root>/yaw_mesure' */
  real32_T x_L;                        /* '<Root>/x_L' */
  real32_T y_L;                        /* '<Root>/y_L' */
  real32_T yawL;                       /* '<Root>/yaw L' */
  real32_T x_F;                        /* '<Root>/x_F' */
  real32_T y_F;                        /* '<Root>/y_F' */
  real32_T yawF;                       /* '<Root>/yawF' */
  real32_T Commandelongitudinale;      /* '<Root>/Commande longitudinale' */
  real32_T Commandelatrale;            /* '<Root>/Commande latérale' */
} ExtY_Controller_T;

/* Parameters (default storage) */
struct P_Controller_T_ {
  real32_T PIDController_D;            /* Mask Parameter: PIDController_D
                                        * Referenced by: '<S32>/Derivative Gain'
                                        */
  real32_T PIDController_I;            /* Mask Parameter: PIDController_I
                                        * Referenced by: '<S36>/Integral Gain'
                                        */
  real32_T PIDController_InitialConditionF;
                              /* Mask Parameter: PIDController_InitialConditionF
                               * Referenced by: '<S34>/Filter'
                               */
  real32_T PIDController_InitialConditio_k;
                              /* Mask Parameter: PIDController_InitialConditio_k
                               * Referenced by: '<S39>/Integrator'
                               */
  real32_T PIDController_N;            /* Mask Parameter: PIDController_N
                                        * Referenced by: '<S42>/Filter Coefficient'
                                        */
  real32_T PIDController_P;            /* Mask Parameter: PIDController_P
                                        * Referenced by: '<S44>/Proportional Gain'
                                        */
  real32_T PIDController1_P;           /* Mask Parameter: PIDController1_P
                                        * Referenced by: '<S94>/Proportional Gain'
                                        */
  real32_T Integrator_gainval;         /* Computed Parameter: Integrator_gainval
                                        * Referenced by: '<S39>/Integrator'
                                        */
  real32_T Filter_gainval;             /* Computed Parameter: Filter_gainval
                                        * Referenced by: '<S34>/Filter'
                                        */
};

/* Real-time Model Data Structure */
struct tag_RTM_Controller_T {
  const char_T * volatile errorStatus;
};

/* Block parameters (default storage) */
extern P_Controller_T Controller_P;

/* Block signals (default storage) */
extern B_Controller_T Controller_B;

/* Block states (default storage) */
extern DW_Controller_T Controller_DW;

/* External inputs (root inport signals with default storage) */
extern ExtU_Controller_T Controller_U;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY_Controller_T Controller_Y;

/* Model entry point functions */
extern void Controller_initialize(void);
extern void Controller_step(void);
extern void Controller_terminate(void);

/* Real-time Model object */
extern RT_MODEL_Controller_T *const Controller_M;
extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Note that this particular code originates from a subsystem build,
 * and has its own system numbers different from the parent model.
 * Refer to the system hierarchy for this subsystem below, and use the
 * MATLAB hilite_system command to trace the generated code back
 * to the parent model.  For example,
 *
 * hilite_system('PIL_Following_Leading_Vehicule/Controller')    - opens subsystem PIL_Following_Leading_Vehicule/Controller
 * hilite_system('PIL_Following_Leading_Vehicule/Controller/Kp') - opens and selects block Kp
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'PIL_Following_Leading_Vehicule'
 * '<S1>'   : 'PIL_Following_Leading_Vehicule/Controller'
 * '<S2>'   : 'PIL_Following_Leading_Vehicule/Controller/Compute Errors'
 * '<S3>'   : 'PIL_Following_Leading_Vehicule/Controller/MATLAB Function'
 * '<S4>'   : 'PIL_Following_Leading_Vehicule/Controller/PID Controller'
 * '<S5>'   : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1'
 * '<S6>'   : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Anti-windup'
 * '<S7>'   : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/D Gain'
 * '<S8>'   : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/External Derivative'
 * '<S9>'   : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Filter'
 * '<S10>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Filter ICs'
 * '<S11>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/I Gain'
 * '<S12>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Ideal P Gain'
 * '<S13>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Ideal P Gain Fdbk'
 * '<S14>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Integrator'
 * '<S15>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Integrator ICs'
 * '<S16>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/N Copy'
 * '<S17>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/N Gain'
 * '<S18>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/P Copy'
 * '<S19>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Parallel P Gain'
 * '<S20>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Reset Signal'
 * '<S21>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Saturation'
 * '<S22>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Saturation Fdbk'
 * '<S23>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Sum'
 * '<S24>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Sum Fdbk'
 * '<S25>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Tracking Mode'
 * '<S26>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Tracking Mode Sum'
 * '<S27>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Tsamp - Integral'
 * '<S28>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Tsamp - Ngain'
 * '<S29>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/postSat Signal'
 * '<S30>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/preSat Signal'
 * '<S31>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Anti-windup/Passthrough'
 * '<S32>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/D Gain/Internal Parameters'
 * '<S33>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/External Derivative/Error'
 * '<S34>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Filter/Disc. Forward Euler Filter'
 * '<S35>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Filter ICs/Internal IC - Filter'
 * '<S36>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/I Gain/Internal Parameters'
 * '<S37>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Ideal P Gain/Passthrough'
 * '<S38>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Ideal P Gain Fdbk/Disabled'
 * '<S39>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Integrator/Discrete'
 * '<S40>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Integrator ICs/Internal IC'
 * '<S41>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/N Copy/Disabled'
 * '<S42>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/N Gain/Internal Parameters'
 * '<S43>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/P Copy/Disabled'
 * '<S44>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Parallel P Gain/Internal Parameters'
 * '<S45>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Reset Signal/Disabled'
 * '<S46>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Saturation/Passthrough'
 * '<S47>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Saturation Fdbk/Disabled'
 * '<S48>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Sum/Sum_PID'
 * '<S49>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Sum Fdbk/Disabled'
 * '<S50>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Tracking Mode/Disabled'
 * '<S51>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Tracking Mode Sum/Passthrough'
 * '<S52>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Tsamp - Integral/TsSignalSpecification'
 * '<S53>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/Tsamp - Ngain/Passthrough'
 * '<S54>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/postSat Signal/Forward_Path'
 * '<S55>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller/preSat Signal/Forward_Path'
 * '<S56>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Anti-windup'
 * '<S57>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/D Gain'
 * '<S58>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/External Derivative'
 * '<S59>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Filter'
 * '<S60>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Filter ICs'
 * '<S61>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/I Gain'
 * '<S62>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Ideal P Gain'
 * '<S63>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Ideal P Gain Fdbk'
 * '<S64>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Integrator'
 * '<S65>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Integrator ICs'
 * '<S66>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/N Copy'
 * '<S67>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/N Gain'
 * '<S68>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/P Copy'
 * '<S69>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Parallel P Gain'
 * '<S70>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Reset Signal'
 * '<S71>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Saturation'
 * '<S72>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Saturation Fdbk'
 * '<S73>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Sum'
 * '<S74>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Sum Fdbk'
 * '<S75>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Tracking Mode'
 * '<S76>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Tracking Mode Sum'
 * '<S77>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Tsamp - Integral'
 * '<S78>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Tsamp - Ngain'
 * '<S79>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/postSat Signal'
 * '<S80>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/preSat Signal'
 * '<S81>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Anti-windup/Disabled'
 * '<S82>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/D Gain/Disabled'
 * '<S83>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/External Derivative/Disabled'
 * '<S84>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Filter/Disabled'
 * '<S85>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Filter ICs/Disabled'
 * '<S86>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/I Gain/Disabled'
 * '<S87>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Ideal P Gain/Passthrough'
 * '<S88>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Ideal P Gain Fdbk/Disabled'
 * '<S89>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Integrator/Disabled'
 * '<S90>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Integrator ICs/Disabled'
 * '<S91>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/N Copy/Disabled wSignal Specification'
 * '<S92>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/N Gain/Disabled'
 * '<S93>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/P Copy/Disabled'
 * '<S94>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Parallel P Gain/Internal Parameters'
 * '<S95>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Reset Signal/Disabled'
 * '<S96>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Saturation/Passthrough'
 * '<S97>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Saturation Fdbk/Disabled'
 * '<S98>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Sum/Passthrough_P'
 * '<S99>'  : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Sum Fdbk/Disabled'
 * '<S100>' : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Tracking Mode/Disabled'
 * '<S101>' : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Tracking Mode Sum/Passthrough'
 * '<S102>' : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Tsamp - Integral/TsSignalSpecification'
 * '<S103>' : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/Tsamp - Ngain/Passthrough'
 * '<S104>' : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/postSat Signal/Forward_Path'
 * '<S105>' : 'PIL_Following_Leading_Vehicule/Controller/PID Controller1/preSat Signal/Forward_Path'
 */
#endif                                 /* Controller_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
