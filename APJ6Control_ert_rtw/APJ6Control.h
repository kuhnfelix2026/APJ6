/*
 * APJ6Control.h
 *
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * Code generation for model "APJ6Control".
 *
 * Model version              : 2.38
 * Simulink Coder version : 25.2 (R2025b) 28-Jul-2025
 * C source code generated on : Tue Dec  1 13:22:36 2026
 *
 * Target selection: ert.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: ARM Compatible->ARM Cortex
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef APJ6Control_h_
#define APJ6Control_h_
#ifndef APJ6Control_COMMON_INCLUDES_
#define APJ6Control_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#endif                                 /* APJ6Control_COMMON_INCLUDES_ */

#include "APJ6Control_types.h"
#include <stddef.h>
#include <string.h>
#include "rt_nonfinite.h"
#include "zero_crossing_types.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* user code (top of header file) */
#include "APJ6_interface.h"

/* Block signals (default storage) */
typedef struct {
  char_T StringConstant[256];          /* '<S5>/String Constant' */
  char_T StringConstant1[256];         /* '<S5>/String Constant1' */
  real32_T CCallerinput_o1;            /* '<Root>/C Caller input' */
  real32_T CCallerinput_o2;            /* '<Root>/C Caller input' */
  real32_T CCallerinput_o3;            /* '<Root>/C Caller input' */
  real32_T CCallerinput_o4;            /* '<Root>/C Caller input' */
  real32_T CCallerinput_o5;            /* '<Root>/C Caller input' */
  real32_T CCallerinput_o6;            /* '<Root>/C Caller input' */
  real32_T CCallerinput_o7;            /* '<Root>/C Caller input' */
  real32_T CCaller;                    /* '<Root>/C Caller' */
  int32_T CCallerinput_o8;             /* '<Root>/C Caller input' */
} B_APJ6Control_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real32_T UnitDelay1_DSTATE;          /* '<S1>/Unit Delay1' */
  real32_T UnitDelay_DSTATE;           /* '<S1>/Unit Delay' */
  real32_T DiscreteFIRFilter_states;   /* '<Root>/Discrete FIR Filter' */
  real32_T UD_DSTATE;                  /* '<S10>/UD' */
  real32_T DiscreteTransferFcn_states; /* '<S1>/Discrete Transfer Fcn' */
  real32_T Integrator_DSTATE;          /* '<S47>/Integrator' */
  real32_T Filter_DSTATE;              /* '<S42>/Filter' */
  real32_T PrevY;                      /* '<Root>/Rate Limiter1' */
  boolean_T UnitDelay2_DSTATE;         /* '<S1>/Unit Delay2' */
  boolean_T UnitDelay3_DSTATE;         /* '<S1>/Unit Delay3' */
  boolean_T UnitDelay4_DSTATE;         /* '<S1>/Unit Delay4' */
  int8_T Integrator_PrevResetState;    /* '<S47>/Integrator' */
  int8_T Filter_PrevResetState;        /* '<S42>/Filter' */
} DW_APJ6Control_T;

/* Zero-crossing (trigger) state */
typedef struct {
  ZCSigState DiscreteTransferFcn_Reset_ZCE;/* '<S1>/Discrete Transfer Fcn' */
} PrevZCX_APJ6Control_T;

/* Parameters (default storage) */
struct P_APJ6Control_T_ {
  int32_T CompareToConstant1_const;  /* Mask Parameter: CompareToConstant1_const
                                      * Referenced by: '<S3>/Constant'
                                      */
  real32_T DiscretePIDController_D;   /* Mask Parameter: DiscretePIDController_D
                                       * Referenced by: '<S40>/Derivative Gain'
                                       */
  real32_T DiscretePIDController_I;   /* Mask Parameter: DiscretePIDController_I
                                       * Referenced by: '<S44>/Integral Gain'
                                       */
  real32_T Difference_ICPrevInput;     /* Mask Parameter: Difference_ICPrevInput
                                        * Referenced by: '<S10>/UD'
                                        */
  real32_T DiscretePIDController_InitialCo;
                              /* Mask Parameter: DiscretePIDController_InitialCo
                               * Referenced by: '<S42>/Filter'
                               */
  real32_T DiscretePIDController_Initial_k;
                              /* Mask Parameter: DiscretePIDController_Initial_k
                               * Referenced by: '<S47>/Integrator'
                               */
  real32_T DiscretePIDController_LowerSatu;
                              /* Mask Parameter: DiscretePIDController_LowerSatu
                               * Referenced by:
                               *   '<S54>/Saturation'
                               *   '<S39>/DeadZone'
                               */
  real32_T DiscretePIDController_N;   /* Mask Parameter: DiscretePIDController_N
                                       * Referenced by: '<S50>/Filter Coefficient'
                                       */
  real32_T DiscretePIDController_P;   /* Mask Parameter: DiscretePIDController_P
                                       * Referenced by: '<S52>/Proportional Gain'
                                       */
  real32_T DiscretePIDController_UpperSatu;
                              /* Mask Parameter: DiscretePIDController_UpperSatu
                               * Referenced by:
                               *   '<S54>/Saturation'
                               *   '<S39>/DeadZone'
                               */
  real32_T CompareToConstant1_const_f;
                                   /* Mask Parameter: CompareToConstant1_const_f
                                    * Referenced by: '<S9>/Constant'
                                    */
  real32_T CompareToConstant_const;   /* Mask Parameter: CompareToConstant_const
                                       * Referenced by: '<S8>/Constant'
                                       */
  real32_T CompareToConstant_const_c;
                                    /* Mask Parameter: CompareToConstant_const_c
                                     * Referenced by: '<S2>/Constant'
                                     */
  real_T RateLimiter1_RisingLim;       /* Expression: 1500
                                        * Referenced by: '<Root>/Rate Limiter1'
                                        */
  real_T RateLimiter1_FallingLim;      /* Expression: -5000
                                        * Referenced by: '<Root>/Rate Limiter1'
                                        */
  char_T StringConstant_String[256];   /* Expression: "testcar"
                                        * Referenced by: '<S5>/String Constant'
                                        */
  char_T StringConstant1_String[256];  /* Expression: "12345678"
                                        * Referenced by: '<S5>/String Constant1'
                                        */
  real32_T Constant_Value;             /* Computed Parameter: Constant_Value
                                        * Referenced by: '<S1>/Constant'
                                        */
  real32_T Switch_Threshold;           /* Computed Parameter: Switch_Threshold
                                        * Referenced by: '<S1>/Switch'
                                        */
  real32_T Gain1_Gain;                 /* Computed Parameter: Gain1_Gain
                                        * Referenced by: '<S1>/Gain1'
                                        */
  real32_T Saturation_UpperSat;       /* Computed Parameter: Saturation_UpperSat
                                       * Referenced by: '<S1>/Saturation'
                                       */
  real32_T Saturation_LowerSat;       /* Computed Parameter: Saturation_LowerSat
                                       * Referenced by: '<S1>/Saturation'
                                       */
  real32_T DeadZone_Start;             /* Computed Parameter: DeadZone_Start
                                        * Referenced by: '<S7>/Dead Zone'
                                        */
  real32_T DeadZone_End;               /* Computed Parameter: DeadZone_End
                                        * Referenced by: '<S7>/Dead Zone'
                                        */
  real32_T Gain_Gain;                  /* Computed Parameter: Gain_Gain
                                        * Referenced by: '<S7>/Gain'
                                        */
  real32_T Saturation_UpperSat_c;   /* Computed Parameter: Saturation_UpperSat_c
                                     * Referenced by: '<S7>/Saturation'
                                     */
  real32_T Saturation_LowerSat_c;   /* Computed Parameter: Saturation_LowerSat_c
                                     * Referenced by: '<S7>/Saturation'
                                     */
  real32_T Constant_Value_g;           /* Computed Parameter: Constant_Value_g
                                        * Referenced by: '<S7>/Constant'
                                        */
  real32_T Constant1_Value;            /* Computed Parameter: Constant1_Value
                                        * Referenced by: '<S37>/Constant1'
                                        */
  real32_T UnitDelay1_InitialCondition;
                              /* Computed Parameter: UnitDelay1_InitialCondition
                               * Referenced by: '<S1>/Unit Delay1'
                               */
  real32_T UnitDelay_InitialCondition;
                               /* Computed Parameter: UnitDelay_InitialCondition
                                * Referenced by: '<S1>/Unit Delay'
                                */
  real32_T Constant1_Value_l;          /* Computed Parameter: Constant1_Value_l
                                        * Referenced by: '<S1>/Constant1'
                                        */
  real32_T DiscreteFIRFilter_InitialStates;
                          /* Computed Parameter: DiscreteFIRFilter_InitialStates
                           * Referenced by: '<Root>/Discrete FIR Filter'
                           */
  real32_T DiscreteFIRFilter_Coefficients[2];
                           /* Computed Parameter: DiscreteFIRFilter_Coefficients
                            * Referenced by: '<Root>/Discrete FIR Filter'
                            */
  real32_T Gain_Gain_e;                /* Computed Parameter: Gain_Gain_e
                                        * Referenced by: '<S1>/Gain'
                                        */
  real32_T DiscreteTransferFcn_NumCoef[2];
                              /* Computed Parameter: DiscreteTransferFcn_NumCoef
                               * Referenced by: '<S1>/Discrete Transfer Fcn'
                               */
  real32_T DiscreteTransferFcn_DenCoef[2];
                              /* Computed Parameter: DiscreteTransferFcn_DenCoef
                               * Referenced by: '<S1>/Discrete Transfer Fcn'
                               */
  real32_T DiscreteTransferFcn_InitialStat;
                          /* Computed Parameter: DiscreteTransferFcn_InitialStat
                           * Referenced by: '<S1>/Discrete Transfer Fcn'
                           */
  real32_T RateLimiter1_IC;            /* Computed Parameter: RateLimiter1_IC
                                        * Referenced by: '<Root>/Rate Limiter1'
                                        */
  real32_T Integrator_gainval;         /* Computed Parameter: Integrator_gainval
                                        * Referenced by: '<S47>/Integrator'
                                        */
  real32_T Filter_gainval;             /* Computed Parameter: Filter_gainval
                                        * Referenced by: '<S42>/Filter'
                                        */
  real32_T Clamping_zero_Value;       /* Computed Parameter: Clamping_zero_Value
                                       * Referenced by: '<S37>/Clamping_zero'
                                       */
  real32_T Switch_Threshold_b;         /* Computed Parameter: Switch_Threshold_b
                                        * Referenced by: '<S7>/Switch'
                                        */
  real32_T Saturation1_UpperSat;     /* Computed Parameter: Saturation1_UpperSat
                                      * Referenced by: '<S7>/Saturation1'
                                      */
  real32_T Saturation1_LowerSat;     /* Computed Parameter: Saturation1_LowerSat
                                      * Referenced by: '<S7>/Saturation1'
                                      */
  boolean_T UnitDelay2_InitialCondition;
                              /* Computed Parameter: UnitDelay2_InitialCondition
                               * Referenced by: '<S1>/Unit Delay2'
                               */
  boolean_T UnitDelay3_InitialCondition;
                              /* Computed Parameter: UnitDelay3_InitialCondition
                               * Referenced by: '<S1>/Unit Delay3'
                               */
  boolean_T UnitDelay4_InitialCondition;
                              /* Computed Parameter: UnitDelay4_InitialCondition
                               * Referenced by: '<S1>/Unit Delay4'
                               */
  int8_T Constant_Value_p;             /* Computed Parameter: Constant_Value_p
                                        * Referenced by: '<S37>/Constant'
                                        */
  int8_T Constant2_Value;              /* Computed Parameter: Constant2_Value
                                        * Referenced by: '<S37>/Constant2'
                                        */
  int8_T Constant3_Value;              /* Computed Parameter: Constant3_Value
                                        * Referenced by: '<S37>/Constant3'
                                        */
  int8_T Constant4_Value;              /* Computed Parameter: Constant4_Value
                                        * Referenced by: '<S37>/Constant4'
                                        */
};

/* Real-time Model Data Structure */
struct tag_RTM_APJ6Control_T {
  const char_T *errorStatus;
};

/* Block parameters (default storage) */
extern P_APJ6Control_T APJ6Control_P;

/* Block signals (default storage) */
extern B_APJ6Control_T APJ6Control_B;

/* Block states (default storage) */
extern DW_APJ6Control_T APJ6Control_DW;

/* Zero-crossing (trigger) state */
extern PrevZCX_APJ6Control_T APJ6Control_PrevZCX;

/* Model entry point functions */
extern void APJ6Control_initialize(void);
extern void APJ6Control_step(void);
extern void APJ6Control_terminate(void);

/* Real-time Model object */
extern RT_MODEL_APJ6Control_T *const APJ6Control_M;
extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<S1>/Data Type Conversion' : Eliminate redundant data type conversion
 * Block '<S1>/Data Type Conversion1' : Eliminate redundant data type conversion
 * Block '<S1>/Data Type Conversion3' : Eliminate redundant data type conversion
 * Block '<Root>/Data Type Conversion1' : Eliminate redundant data type conversion
 */

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'APJ6Control'
 * '<S1>'   : 'APJ6Control/Adaptive Cruise Control'
 * '<S2>'   : 'APJ6Control/Compare To Constant'
 * '<S3>'   : 'APJ6Control/Compare To Constant1'
 * '<S4>'   : 'APJ6Control/Discrete PID Controller'
 * '<S5>'   : 'APJ6Control/Initialize Function'
 * '<S6>'   : 'APJ6Control/Terminate Function'
 * '<S7>'   : 'APJ6Control/YAW Rate compensation'
 * '<S8>'   : 'APJ6Control/Adaptive Cruise Control/Compare To Constant'
 * '<S9>'   : 'APJ6Control/Adaptive Cruise Control/Compare To Constant1'
 * '<S10>'  : 'APJ6Control/Adaptive Cruise Control/Difference'
 * '<S11>'  : 'APJ6Control/Discrete PID Controller/Anti-windup'
 * '<S12>'  : 'APJ6Control/Discrete PID Controller/D Gain'
 * '<S13>'  : 'APJ6Control/Discrete PID Controller/External Derivative'
 * '<S14>'  : 'APJ6Control/Discrete PID Controller/Filter'
 * '<S15>'  : 'APJ6Control/Discrete PID Controller/Filter ICs'
 * '<S16>'  : 'APJ6Control/Discrete PID Controller/I Gain'
 * '<S17>'  : 'APJ6Control/Discrete PID Controller/Ideal P Gain'
 * '<S18>'  : 'APJ6Control/Discrete PID Controller/Ideal P Gain Fdbk'
 * '<S19>'  : 'APJ6Control/Discrete PID Controller/Integrator'
 * '<S20>'  : 'APJ6Control/Discrete PID Controller/Integrator ICs'
 * '<S21>'  : 'APJ6Control/Discrete PID Controller/N Copy'
 * '<S22>'  : 'APJ6Control/Discrete PID Controller/N Gain'
 * '<S23>'  : 'APJ6Control/Discrete PID Controller/P Copy'
 * '<S24>'  : 'APJ6Control/Discrete PID Controller/Parallel P Gain'
 * '<S25>'  : 'APJ6Control/Discrete PID Controller/Reset Signal'
 * '<S26>'  : 'APJ6Control/Discrete PID Controller/Saturation'
 * '<S27>'  : 'APJ6Control/Discrete PID Controller/Saturation Fdbk'
 * '<S28>'  : 'APJ6Control/Discrete PID Controller/Sum'
 * '<S29>'  : 'APJ6Control/Discrete PID Controller/Sum Fdbk'
 * '<S30>'  : 'APJ6Control/Discrete PID Controller/Tracking Mode'
 * '<S31>'  : 'APJ6Control/Discrete PID Controller/Tracking Mode Sum'
 * '<S32>'  : 'APJ6Control/Discrete PID Controller/Tsamp - Integral'
 * '<S33>'  : 'APJ6Control/Discrete PID Controller/Tsamp - Ngain'
 * '<S34>'  : 'APJ6Control/Discrete PID Controller/postSat Signal'
 * '<S35>'  : 'APJ6Control/Discrete PID Controller/preInt Signal'
 * '<S36>'  : 'APJ6Control/Discrete PID Controller/preSat Signal'
 * '<S37>'  : 'APJ6Control/Discrete PID Controller/Anti-windup/Disc. Clamping Parallel'
 * '<S38>'  : 'APJ6Control/Discrete PID Controller/Anti-windup/Disc. Clamping Parallel/Dead Zone'
 * '<S39>'  : 'APJ6Control/Discrete PID Controller/Anti-windup/Disc. Clamping Parallel/Dead Zone/Enabled'
 * '<S40>'  : 'APJ6Control/Discrete PID Controller/D Gain/Internal Parameters'
 * '<S41>'  : 'APJ6Control/Discrete PID Controller/External Derivative/Error'
 * '<S42>'  : 'APJ6Control/Discrete PID Controller/Filter/Disc. Forward Euler Filter'
 * '<S43>'  : 'APJ6Control/Discrete PID Controller/Filter ICs/Internal IC - Filter'
 * '<S44>'  : 'APJ6Control/Discrete PID Controller/I Gain/Internal Parameters'
 * '<S45>'  : 'APJ6Control/Discrete PID Controller/Ideal P Gain/Passthrough'
 * '<S46>'  : 'APJ6Control/Discrete PID Controller/Ideal P Gain Fdbk/Disabled'
 * '<S47>'  : 'APJ6Control/Discrete PID Controller/Integrator/Discrete'
 * '<S48>'  : 'APJ6Control/Discrete PID Controller/Integrator ICs/Internal IC'
 * '<S49>'  : 'APJ6Control/Discrete PID Controller/N Copy/Disabled'
 * '<S50>'  : 'APJ6Control/Discrete PID Controller/N Gain/Internal Parameters'
 * '<S51>'  : 'APJ6Control/Discrete PID Controller/P Copy/Disabled'
 * '<S52>'  : 'APJ6Control/Discrete PID Controller/Parallel P Gain/Internal Parameters'
 * '<S53>'  : 'APJ6Control/Discrete PID Controller/Reset Signal/External Reset'
 * '<S54>'  : 'APJ6Control/Discrete PID Controller/Saturation/Enabled'
 * '<S55>'  : 'APJ6Control/Discrete PID Controller/Saturation Fdbk/Disabled'
 * '<S56>'  : 'APJ6Control/Discrete PID Controller/Sum/Sum_PID'
 * '<S57>'  : 'APJ6Control/Discrete PID Controller/Sum Fdbk/Disabled'
 * '<S58>'  : 'APJ6Control/Discrete PID Controller/Tracking Mode/Disabled'
 * '<S59>'  : 'APJ6Control/Discrete PID Controller/Tracking Mode Sum/Passthrough'
 * '<S60>'  : 'APJ6Control/Discrete PID Controller/Tsamp - Integral/TsSignalSpecification'
 * '<S61>'  : 'APJ6Control/Discrete PID Controller/Tsamp - Ngain/Passthrough'
 * '<S62>'  : 'APJ6Control/Discrete PID Controller/postSat Signal/Forward_Path'
 * '<S63>'  : 'APJ6Control/Discrete PID Controller/preInt Signal/Internal PreInt'
 * '<S64>'  : 'APJ6Control/Discrete PID Controller/preSat Signal/Forward_Path'
 */
#endif                                 /* APJ6Control_h_ */
