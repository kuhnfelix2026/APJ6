/*
 * APJ6Control_data.c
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

#include "APJ6Control.h"

/* Block parameters (default storage) */
P_APJ6Control_T APJ6Control_P = {
  /* Mask Parameter: CompareToConstant1_const
   * Referenced by: '<S3>/Constant'
   */
  0,

  /* Mask Parameter: DiscretePIDController_D
   * Referenced by: '<S40>/Derivative Gain'
   */
  0.0F,

  /* Mask Parameter: DiscretePIDController_I
   * Referenced by: '<S44>/Integral Gain'
   */
  0.25F,

  /* Mask Parameter: Difference_ICPrevInput
   * Referenced by: '<S10>/UD'
   */
  1500.0F,

  /* Mask Parameter: DiscretePIDController_InitialCo
   * Referenced by: '<S42>/Filter'
   */
  0.0F,

  /* Mask Parameter: DiscretePIDController_Initial_k
   * Referenced by: '<S47>/Integrator'
   */
  0.0F,

  /* Mask Parameter: DiscretePIDController_LowerSatu
   * Referenced by:
   *   '<S54>/Saturation'
   *   '<S39>/DeadZone'
   */
  0.0F,

  /* Mask Parameter: DiscretePIDController_N
   * Referenced by: '<S50>/Filter Coefficient'
   */
  100.0F,

  /* Mask Parameter: DiscretePIDController_P
   * Referenced by: '<S52>/Proportional Gain'
   */
  0.15F,

  /* Mask Parameter: DiscretePIDController_UpperSatu
   * Referenced by:
   *   '<S54>/Saturation'
   *   '<S39>/DeadZone'
   */
  200.0F,

  /* Mask Parameter: CompareToConstant1_const_f
   * Referenced by: '<S9>/Constant'
   */
  120.0F,

  /* Mask Parameter: CompareToConstant_const
   * Referenced by: '<S8>/Constant'
   */
  1400.0F,

  /* Mask Parameter: CompareToConstant_const_c
   * Referenced by: '<S2>/Constant'
   */
  0.0F,

  /* Expression: 1500
   * Referenced by: '<Root>/Rate Limiter1'
   */
  1500.0,

  /* Expression: -5000
   * Referenced by: '<Root>/Rate Limiter1'
   */
  -5000.0,

  /* Expression: "testcar"
   * Referenced by: '<S5>/String Constant'
   */
  "testcar",

  /* Expression: "12345678"
   * Referenced by: '<S5>/String Constant1'
   */
  "12345678",

  /* Computed Parameter: Constant_Value
   * Referenced by: '<S1>/Constant'
   */
  400.0F,

  /* Computed Parameter: Switch_Threshold
   * Referenced by: '<S1>/Switch'
   */
  0.0F,

  /* Computed Parameter: Gain1_Gain
   * Referenced by: '<S1>/Gain1'
   */
  1.0F,

  /* Computed Parameter: Saturation_UpperSat
   * Referenced by: '<S1>/Saturation'
   */
  0.0F,

  /* Computed Parameter: Saturation_LowerSat
   * Referenced by: '<S1>/Saturation'
   */
  0.0F,

  /* Computed Parameter: DeadZone_Start
   * Referenced by: '<S7>/Dead Zone'
   */
  -20.0F,

  /* Computed Parameter: DeadZone_End
   * Referenced by: '<S7>/Dead Zone'
   */
  20.0F,

  /* Computed Parameter: Gain_Gain
   * Referenced by: '<S7>/Gain'
   */
  0.17F,

  /* Computed Parameter: Saturation_UpperSat_c
   * Referenced by: '<S7>/Saturation'
   */
  50.0F,

  /* Computed Parameter: Saturation_LowerSat_c
   * Referenced by: '<S7>/Saturation'
   */
  0.0F,

  /* Computed Parameter: Constant_Value_g
   * Referenced by: '<S7>/Constant'
   */
  0.0F,

  /* Computed Parameter: Constant1_Value
   * Referenced by: '<S37>/Constant1'
   */
  0.0F,

  /* Computed Parameter: UnitDelay1_InitialCondition
   * Referenced by: '<S1>/Unit Delay1'
   */
  1500.0F,

  /* Computed Parameter: UnitDelay_InitialCondition
   * Referenced by: '<S1>/Unit Delay'
   */
  1500.0F,

  /* Computed Parameter: Constant1_Value_l
   * Referenced by: '<S1>/Constant1'
   */
  0.0F,

  /* Computed Parameter: DiscreteFIRFilter_InitialStates
   * Referenced by: '<Root>/Discrete FIR Filter'
   */
  0.0F,

  /* Computed Parameter: DiscreteFIRFilter_Coefficients
   * Referenced by: '<Root>/Discrete FIR Filter'
   */
  { 0.5F, 0.5F },

  /* Computed Parameter: Gain_Gain_e
   * Referenced by: '<S1>/Gain'
   */
  20.0F,

  /* Computed Parameter: DiscreteTransferFcn_NumCoef
   * Referenced by: '<S1>/Discrete Transfer Fcn'
   */
  { 0.3F, 0.0F },

  /* Computed Parameter: DiscreteTransferFcn_DenCoef
   * Referenced by: '<S1>/Discrete Transfer Fcn'
   */
  { 1.0F, -0.7F },

  /* Computed Parameter: DiscreteTransferFcn_InitialStat
   * Referenced by: '<S1>/Discrete Transfer Fcn'
   */
  0.0F,

  /* Computed Parameter: RateLimiter1_IC
   * Referenced by: '<Root>/Rate Limiter1'
   */
  0.0F,

  /* Computed Parameter: Integrator_gainval
   * Referenced by: '<S47>/Integrator'
   */
  0.05F,

  /* Computed Parameter: Filter_gainval
   * Referenced by: '<S42>/Filter'
   */
  0.05F,

  /* Computed Parameter: Clamping_zero_Value
   * Referenced by: '<S37>/Clamping_zero'
   */
  0.0F,

  /* Computed Parameter: Switch_Threshold_b
   * Referenced by: '<S7>/Switch'
   */
  0.0F,

  /* Computed Parameter: Saturation1_UpperSat
   * Referenced by: '<S7>/Saturation1'
   */
  200.0F,

  /* Computed Parameter: Saturation1_LowerSat
   * Referenced by: '<S7>/Saturation1'
   */
  0.0F,

  /* Computed Parameter: UnitDelay2_InitialCondition
   * Referenced by: '<S1>/Unit Delay2'
   */
  false,

  /* Computed Parameter: UnitDelay3_InitialCondition
   * Referenced by: '<S1>/Unit Delay3'
   */
  false,

  /* Computed Parameter: UnitDelay4_InitialCondition
   * Referenced by: '<S1>/Unit Delay4'
   */
  false,

  /* Computed Parameter: Constant_Value_p
   * Referenced by: '<S37>/Constant'
   */
  1,

  /* Computed Parameter: Constant2_Value
   * Referenced by: '<S37>/Constant2'
   */
  -1,

  /* Computed Parameter: Constant3_Value
   * Referenced by: '<S37>/Constant3'
   */
  1,

  /* Computed Parameter: Constant4_Value
   * Referenced by: '<S37>/Constant4'
   */
  -1
};
