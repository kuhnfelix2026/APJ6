/*
 * APJ6Control.c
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
#include "rtwtypes.h"
#include <string.h>
#include "rt_nonfinite.h"
#include <math.h>
#include "zero_crossing_types.h"
#define APJ6Control_period             (0.05F)

/* Block signals (default storage) */
B_APJ6Control_T APJ6Control_B;

/* Block states (default storage) */
DW_APJ6Control_T APJ6Control_DW;

/* Previous zero-crossings (trigger) states */
PrevZCX_APJ6Control_T APJ6Control_PrevZCX;

/* Real-time model */
static RT_MODEL_APJ6Control_T APJ6Control_M_;
RT_MODEL_APJ6Control_T *const APJ6Control_M = &APJ6Control_M_;

/* Model step function */
void APJ6Control_step(void)
{
  int32_T rtb_CCaller1;
  int32_T rtb_DataTypeConversion;
  real32_T DiscreteTransferFcn_tmp;
  real32_T rtb_CCallerbatt;
  real32_T rtb_DiscreteFIRFilter;
  real32_T rtb_MinMax3;
  real32_T rtb_Saturation1;
  real32_T rtb_Saturation_d;
  real32_T rtb_Saturation_i;
  real32_T rtb_UnitDelay1;
  int8_T tmp;
  int8_T tmp_0;
  boolean_T rtb_Compare;
  boolean_T rtb_Compare_k;
  boolean_T rtb_LogicalOperator1;
  boolean_T rtb_LogicalOperator2;
  boolean_T rtb_UnitDelay2;
  boolean_T rtb_UnitDelay3;
  boolean_T rtb_seen;

  /* CCaller: '<Root>/C Caller distance' */
  rtb_DataTypeConversion = APJ6_Car_get_distance();

  /* UnitDelay: '<S1>/Unit Delay1' */
  rtb_UnitDelay1 = APJ6Control_DW.UnitDelay1_DSTATE;

  /* MinMax: '<S1>/MinMax' incorporates:
   *  DataTypeConversion: '<S1>/Data Type Conversion2'
   *  UnitDelay: '<S1>/Unit Delay1'
   */
  if ((rtb_DataTypeConversion <= APJ6Control_DW.UnitDelay1_DSTATE) || rtIsNaNF
      (APJ6Control_DW.UnitDelay1_DSTATE)) {
    DiscreteTransferFcn_tmp = (real32_T)rtb_DataTypeConversion;
  } else {
    DiscreteTransferFcn_tmp = APJ6Control_DW.UnitDelay1_DSTATE;
  }

  /* End of MinMax: '<S1>/MinMax' */

  /* MinMax: '<S1>/MinMax2' incorporates:
   *  DataTypeConversion: '<S1>/Data Type Conversion2'
   *  UnitDelay: '<S1>/Unit Delay1'
   */
  if ((rtb_DataTypeConversion >= APJ6Control_DW.UnitDelay1_DSTATE) || rtIsNaNF
      (APJ6Control_DW.UnitDelay1_DSTATE)) {
    rtb_MinMax3 = (real32_T)rtb_DataTypeConversion;
  } else {
    rtb_MinMax3 = APJ6Control_DW.UnitDelay1_DSTATE;
  }

  /* End of MinMax: '<S1>/MinMax2' */

  /* MinMax: '<S1>/MinMax1' incorporates:
   *  UnitDelay: '<S1>/Unit Delay'
   */
  if ((!(rtb_MinMax3 <= APJ6Control_DW.UnitDelay_DSTATE)) && (!rtIsNaNF
       (APJ6Control_DW.UnitDelay_DSTATE))) {
    rtb_MinMax3 = APJ6Control_DW.UnitDelay_DSTATE;
  }

  /* End of MinMax: '<S1>/MinMax1' */

  /* MinMax: '<S1>/MinMax3' */
  if (DiscreteTransferFcn_tmp >= rtb_MinMax3) {
    rtb_MinMax3 = DiscreteTransferFcn_tmp;
  }

  /* End of MinMax: '<S1>/MinMax3' */

  /* RelationalOperator: '<S9>/Compare' incorporates:
   *  Constant: '<S9>/Constant'
   */
  rtb_Compare = (rtb_MinMax3 < APJ6Control_P.CompareToConstant1_const_f);

  /* RelationalOperator: '<S8>/Compare' incorporates:
   *  Constant: '<S8>/Constant'
   */
  rtb_Compare_k = (rtb_MinMax3 < APJ6Control_P.CompareToConstant_const);

  /* UnitDelay: '<S1>/Unit Delay2' */
  rtb_UnitDelay2 = APJ6Control_DW.UnitDelay2_DSTATE;

  /* UnitDelay: '<S1>/Unit Delay3' */
  rtb_UnitDelay3 = APJ6Control_DW.UnitDelay3_DSTATE;

  /* Logic: '<S1>/Logical Operator' incorporates:
   *  UnitDelay: '<S1>/Unit Delay2'
   *  UnitDelay: '<S1>/Unit Delay3'
   */
  rtb_seen = (rtb_Compare_k && APJ6Control_DW.UnitDelay2_DSTATE &&
              APJ6Control_DW.UnitDelay3_DSTATE);

  /* CCaller: '<Root>/C Caller input' */
  APJ6_Car_receive_signals(&APJ6Control_B.CCallerinput_o1,
    &APJ6Control_B.CCallerinput_o2, &APJ6Control_B.CCallerinput_o3,
    &APJ6Control_B.CCallerinput_o4, &APJ6Control_B.CCallerinput_o5,
    &APJ6Control_B.CCallerinput_o6, &APJ6Control_B.CCallerinput_o7,
    &APJ6Control_B.CCallerinput_o8);

  /* CCaller: '<Root>/C Caller' */
  APJ6Control_B.CCaller = APJ6_Car_get_speed();

  /* DiscreteFir: '<Root>/Discrete FIR Filter' */
  rtb_DiscreteFIRFilter = APJ6Control_B.CCaller *
    APJ6Control_P.DiscreteFIRFilter_Coefficients[0] +
    APJ6Control_DW.DiscreteFIRFilter_states *
    APJ6Control_P.DiscreteFIRFilter_Coefficients[1];

  /* Logic: '<S1>/Logical Operator1' incorporates:
   *  UnitDelay: '<S1>/Unit Delay4'
   */
  rtb_LogicalOperator1 = (APJ6Control_DW.UnitDelay4_DSTATE && rtb_seen);

  /* Logic: '<S1>/Logical Operator2' */
  rtb_LogicalOperator2 = !rtb_LogicalOperator1;

  /* DiscreteTransferFcn: '<S1>/Discrete Transfer Fcn' incorporates:
   *  Gain: '<S1>/Gain'
   *  Sum: '<S10>/Diff'
   *  UnitDelay: '<S10>/UD'
   */
  if ((((APJ6Control_PrevZCX.DiscreteTransferFcn_Reset_ZCE == POS_ZCSIG) !=
        (int32_T)rtb_LogicalOperator2) &&
       (APJ6Control_PrevZCX.DiscreteTransferFcn_Reset_ZCE != UNINITIALIZED_ZCSIG))
      || rtb_LogicalOperator2) {
    APJ6Control_DW.DiscreteTransferFcn_states =
      APJ6Control_P.DiscreteTransferFcn_InitialStat;
  }

  APJ6Control_PrevZCX.DiscreteTransferFcn_Reset_ZCE = rtb_LogicalOperator2;
  DiscreteTransferFcn_tmp = ((rtb_MinMax3 - APJ6Control_DW.UD_DSTATE) *
    APJ6Control_P.Gain_Gain_e - APJ6Control_P.DiscreteTransferFcn_DenCoef[1] *
    APJ6Control_DW.DiscreteTransferFcn_states) /
    APJ6Control_P.DiscreteTransferFcn_DenCoef[0];

  /* Switch: '<S1>/Switch2' incorporates:
   *  Constant: '<S1>/Constant1'
   *  Logic: '<S1>/Logical Operator3'
   *  Switch: '<S1>/Switch1'
   */
  if (rtb_Compare && rtb_seen) {
    rtb_Saturation1 = APJ6Control_P.Constant1_Value_l;
  } else if (rtb_seen) {
    /* Switch: '<S1>/Switch' incorporates:
     *  Constant: '<S1>/Constant'
     *  Switch: '<S1>/Switch1'
     */
    if (APJ6Control_B.CCallerinput_o2 > APJ6Control_P.Switch_Threshold) {
      rtb_Saturation_i = APJ6Control_B.CCallerinput_o2;
    } else {
      rtb_Saturation_i = APJ6Control_P.Constant_Value;
    }

    /* End of Switch: '<S1>/Switch' */

    /* Switch: '<S1>/Switch3' incorporates:
     *  Constant: '<S1>/Constant1'
     *  DiscreteTransferFcn: '<S1>/Discrete Transfer Fcn'
     *  Switch: '<S1>/Switch1'
     */
    if (rtb_LogicalOperator1) {
      rtb_Saturation1 = APJ6Control_P.DiscreteTransferFcn_NumCoef[0] *
        DiscreteTransferFcn_tmp + APJ6Control_P.DiscreteTransferFcn_NumCoef[1] *
        APJ6Control_DW.DiscreteTransferFcn_states;
    } else {
      rtb_Saturation1 = APJ6Control_P.Constant1_Value_l;
    }

    /* Sum: '<S1>/Sum1' incorporates:
     *  Gain: '<S1>/Gain1'
     *  Sum: '<S1>/Sum'
     *  Switch: '<S1>/Switch1'
     *  Switch: '<S1>/Switch3'
     */
    rtb_Saturation1 = (rtb_MinMax3 - rtb_Saturation_i) *
      APJ6Control_P.Gain1_Gain + (rtb_DiscreteFIRFilter + rtb_Saturation1);

    /* Saturate: '<S1>/Saturation' incorporates:
     *  Switch: '<S1>/Switch1'
     */
    if (rtb_Saturation1 > APJ6Control_P.Saturation_UpperSat) {
      rtb_Saturation1 = APJ6Control_P.Saturation_UpperSat;
    } else if (rtb_Saturation1 < APJ6Control_P.Saturation_LowerSat) {
      rtb_Saturation1 = APJ6Control_P.Saturation_LowerSat;
    }

    /* End of Saturate: '<S1>/Saturation' */

    /* MinMax: '<S1>/MinMax4' incorporates:
     *  Switch: '<S1>/Switch1'
     */
    rtb_Saturation_i = APJ6Control_B.CCallerinput_o1;
    if ((rtb_Saturation_i <= rtb_Saturation1) || rtIsNaNF(rtb_Saturation1)) {
      rtb_Saturation1 = rtb_Saturation_i;
    }

    /* End of MinMax: '<S1>/MinMax4' */
  } else {
    /* Switch: '<S1>/Switch1' */
    rtb_Saturation1 = APJ6Control_B.CCallerinput_o1;
  }

  /* End of Switch: '<S1>/Switch2' */

  /* RateLimiter: '<Root>/Rate Limiter1' */
  rtb_Saturation_i = rtb_Saturation1 - APJ6Control_DW.PrevY;
  if (rtb_Saturation_i > (real32_T)APJ6Control_P.RateLimiter1_RisingLim *
      APJ6Control_period) {
    rtb_Saturation1 = (real32_T)APJ6Control_P.RateLimiter1_RisingLim *
      APJ6Control_period + APJ6Control_DW.PrevY;
  } else if (rtb_Saturation_i < (real32_T)APJ6Control_P.RateLimiter1_FallingLim *
             APJ6Control_period) {
    rtb_Saturation1 = (real32_T)APJ6Control_P.RateLimiter1_FallingLim *
      APJ6Control_period + APJ6Control_DW.PrevY;
  }

  APJ6Control_DW.PrevY = rtb_Saturation1;

  /* End of RateLimiter: '<Root>/Rate Limiter1' */

  /* RelationalOperator: '<S3>/Compare' incorporates:
   *  Constant: '<S3>/Constant'
   */
  rtb_Compare = (APJ6Control_B.CCallerinput_o8 !=
                 APJ6Control_P.CompareToConstant1_const);

  /* Logic: '<Root>/OR' incorporates:
   *  Constant: '<S2>/Constant'
   *  RelationalOperator: '<S2>/Compare'
   */
  rtb_Compare = ((rtb_Saturation1 <= APJ6Control_P.CompareToConstant_const_c) ||
                 rtb_Compare);

  /* DiscreteIntegrator: '<S47>/Integrator' */
  if (rtb_Compare || (APJ6Control_DW.Integrator_PrevResetState != 0)) {
    APJ6Control_DW.Integrator_DSTATE =
      APJ6Control_P.DiscretePIDController_Initial_k;
  }

  /* Sum: '<Root>/Sum' */
  rtb_DiscreteFIRFilter = rtb_Saturation1 - rtb_DiscreteFIRFilter;

  /* DiscreteIntegrator: '<S42>/Filter' */
  if (rtb_Compare || (APJ6Control_DW.Filter_PrevResetState != 0)) {
    APJ6Control_DW.Filter_DSTATE = APJ6Control_P.DiscretePIDController_InitialCo;
  }

  /* Gain: '<S50>/Filter Coefficient' incorporates:
   *  DiscreteIntegrator: '<S42>/Filter'
   *  Gain: '<S40>/Derivative Gain'
   *  Sum: '<S42>/SumD'
   */
  rtb_Saturation_i = (APJ6Control_P.DiscretePIDController_D *
                      rtb_DiscreteFIRFilter - APJ6Control_DW.Filter_DSTATE) *
    APJ6Control_P.DiscretePIDController_N;

  /* Sum: '<S56>/Sum' incorporates:
   *  DiscreteIntegrator: '<S47>/Integrator'
   *  Gain: '<S52>/Proportional Gain'
   */
  rtb_Saturation_d = (APJ6Control_P.DiscretePIDController_P *
                      rtb_DiscreteFIRFilter + APJ6Control_DW.Integrator_DSTATE)
    + rtb_Saturation_i;

  /* DeadZone: '<S39>/DeadZone' */
  if (rtb_Saturation_d > APJ6Control_P.DiscretePIDController_UpperSatu) {
    rtb_CCallerbatt = rtb_Saturation_d -
      APJ6Control_P.DiscretePIDController_UpperSatu;
  } else if (rtb_Saturation_d >= APJ6Control_P.DiscretePIDController_LowerSatu)
  {
    rtb_CCallerbatt = 0.0F;
  } else {
    rtb_CCallerbatt = rtb_Saturation_d -
      APJ6Control_P.DiscretePIDController_LowerSatu;
  }

  /* End of DeadZone: '<S39>/DeadZone' */

  /* Gain: '<S44>/Integral Gain' */
  rtb_DiscreteFIRFilter *= APJ6Control_P.DiscretePIDController_I;

  /* Switch: '<S37>/Switch1' incorporates:
   *  Constant: '<S37>/Clamping_zero'
   *  Constant: '<S37>/Constant'
   *  Constant: '<S37>/Constant2'
   *  RelationalOperator: '<S37>/fix for DT propagation issue'
   */
  if (rtb_CCallerbatt > APJ6Control_P.Clamping_zero_Value) {
    tmp = APJ6Control_P.Constant_Value_p;
  } else {
    tmp = APJ6Control_P.Constant2_Value;
  }

  /* Switch: '<S37>/Switch2' incorporates:
   *  Constant: '<S37>/Clamping_zero'
   *  Constant: '<S37>/Constant3'
   *  Constant: '<S37>/Constant4'
   *  RelationalOperator: '<S37>/fix for DT propagation issue1'
   */
  if (rtb_DiscreteFIRFilter > APJ6Control_P.Clamping_zero_Value) {
    tmp_0 = APJ6Control_P.Constant3_Value;
  } else {
    tmp_0 = APJ6Control_P.Constant4_Value;
  }

  /* Switch: '<S37>/Switch' incorporates:
   *  Constant: '<S37>/Clamping_zero'
   *  Constant: '<S37>/Constant1'
   *  Logic: '<S37>/AND3'
   *  RelationalOperator: '<S37>/Equal1'
   *  RelationalOperator: '<S37>/Relational Operator'
   *  Switch: '<S37>/Switch1'
   *  Switch: '<S37>/Switch2'
   */
  if ((APJ6Control_P.Clamping_zero_Value != rtb_CCallerbatt) && (tmp == tmp_0))
  {
    rtb_DiscreteFIRFilter = APJ6Control_P.Constant1_Value;
  }

  /* End of Switch: '<S37>/Switch' */

  /* Saturate: '<S54>/Saturation' */
  if (rtb_Saturation_d > APJ6Control_P.DiscretePIDController_UpperSatu) {
    rtb_Saturation_d = APJ6Control_P.DiscretePIDController_UpperSatu;
  } else if (rtb_Saturation_d < APJ6Control_P.DiscretePIDController_LowerSatu) {
    rtb_Saturation_d = APJ6Control_P.DiscretePIDController_LowerSatu;
  }

  /* End of Saturate: '<S54>/Saturation' */

  /* CCaller: '<Root>/C Caller1' */
  rtb_CCaller1 = APJ6_Car_get_vertical_gyro();

  /* Switch: '<S7>/Switch' incorporates:
   *  Constant: '<S7>/Constant'
   */
  if (rtb_Saturation1 > APJ6Control_P.Switch_Threshold_b) {
    /* Abs: '<S7>/Abs' incorporates:
     *  DataTypeConversion: '<Root>/Data Type Conversion2'
     */
    rtb_Saturation1 = (real32_T)fabs((real32_T)rtb_CCaller1);

    /* DeadZone: '<S7>/Dead Zone' */
    if (rtb_Saturation1 > APJ6Control_P.DeadZone_End) {
      rtb_Saturation1 -= APJ6Control_P.DeadZone_End;
    } else if (rtb_Saturation1 >= APJ6Control_P.DeadZone_Start) {
      rtb_Saturation1 = 0.0F;
    } else {
      rtb_Saturation1 -= APJ6Control_P.DeadZone_Start;
    }

    /* Gain: '<S7>/Gain' incorporates:
     *  DeadZone: '<S7>/Dead Zone'
     */
    rtb_Saturation1 *= APJ6Control_P.Gain_Gain;

    /* Saturate: '<S7>/Saturation' */
    if (rtb_Saturation1 > APJ6Control_P.Saturation_UpperSat_c) {
      rtb_Saturation1 = APJ6Control_P.Saturation_UpperSat_c;
    } else if (rtb_Saturation1 < APJ6Control_P.Saturation_LowerSat_c) {
      rtb_Saturation1 = APJ6Control_P.Saturation_LowerSat_c;
    }

    /* End of Saturate: '<S7>/Saturation' */
  } else {
    rtb_Saturation1 = APJ6Control_P.Constant_Value_g;
  }

  /* End of Switch: '<S7>/Switch' */

  /* Sum: '<S7>/Sum1' */
  rtb_Saturation1 += rtb_Saturation_d;

  /* Saturate: '<S7>/Saturation1' */
  if (rtb_Saturation1 > APJ6Control_P.Saturation1_UpperSat) {
    rtb_Saturation1 = APJ6Control_P.Saturation1_UpperSat;
  } else if (rtb_Saturation1 < APJ6Control_P.Saturation1_LowerSat) {
    rtb_Saturation1 = APJ6Control_P.Saturation1_LowerSat;
  }

  /* End of Saturate: '<S7>/Saturation1' */

  /* CCaller: '<Root>/C Caller batt' */
  rtb_CCallerbatt = APJ6_Car_get_batt_voltage();

  /* CCaller: '<Root>/C Caller output' */
  APJ6_Car_send_signals(rtb_MinMax3, APJ6Control_B.CCallerinput_o1,
                        rtb_Saturation_d, rtb_Saturation1, rtb_CCallerbatt);

  /* DataTypeConversion: '<Root>/Data Type Conversion' */
  rtb_Saturation1 = (real32_T)floor(rtb_Saturation1);
  if (rtIsNaNF(rtb_Saturation1) || rtIsInfF(rtb_Saturation1)) {
    rtb_Saturation1 = 0.0F;
  } else {
    rtb_Saturation1 = (real32_T)fmod(rtb_Saturation1, 4.294967296E+9);
  }

  /* CCaller: '<Root>/C Caller power' incorporates:
   *  DataTypeConversion: '<Root>/Data Type Conversion'
   */
  APJ6_Car_set_power(rtb_Saturation1 < 0.0F ? -(int32_T)(uint32_T)
                     -rtb_Saturation1 : (int32_T)(uint32_T)rtb_Saturation1);

  /* Update for UnitDelay: '<S1>/Unit Delay1' incorporates:
   *  DataTypeConversion: '<S1>/Data Type Conversion2'
   */
  APJ6Control_DW.UnitDelay1_DSTATE = (real32_T)rtb_DataTypeConversion;

  /* Update for UnitDelay: '<S1>/Unit Delay' */
  APJ6Control_DW.UnitDelay_DSTATE = rtb_UnitDelay1;

  /* Update for UnitDelay: '<S1>/Unit Delay2' */
  APJ6Control_DW.UnitDelay2_DSTATE = rtb_Compare_k;

  /* Update for UnitDelay: '<S1>/Unit Delay3' */
  APJ6Control_DW.UnitDelay3_DSTATE = rtb_UnitDelay2;

  /* Update for DiscreteFir: '<Root>/Discrete FIR Filter' */
  /* Update states */
  APJ6Control_DW.DiscreteFIRFilter_states = APJ6Control_B.CCaller;

  /* Update for UnitDelay: '<S1>/Unit Delay4' */
  APJ6Control_DW.UnitDelay4_DSTATE = rtb_UnitDelay3;

  /* Update for UnitDelay: '<S10>/UD' */
  APJ6Control_DW.UD_DSTATE = rtb_MinMax3;

  /* Update for DiscreteTransferFcn: '<S1>/Discrete Transfer Fcn' */
  APJ6Control_DW.DiscreteTransferFcn_states = DiscreteTransferFcn_tmp;

  /* Update for DiscreteIntegrator: '<S47>/Integrator' */
  APJ6Control_DW.Integrator_DSTATE += APJ6Control_P.Integrator_gainval *
    rtb_DiscreteFIRFilter;
  APJ6Control_DW.Integrator_PrevResetState = (int8_T)rtb_Compare;

  /* Update for DiscreteIntegrator: '<S42>/Filter' incorporates:
   *  DiscreteIntegrator: '<S47>/Integrator'
   */
  APJ6Control_DW.Filter_DSTATE += APJ6Control_P.Filter_gainval *
    rtb_Saturation_i;
  APJ6Control_DW.Filter_PrevResetState = (int8_T)rtb_Compare;
}

/* Model initialize function */
void APJ6Control_initialize(void)
{
  /* Registration code */

  /* initialize non-finites */
  rt_InitInfAndNaN(sizeof(real_T));

  /* non-finite (run-time) assignments */
  APJ6Control_P.Saturation_UpperSat = rtInfF;

  /* initialize error status */
  rtmSetErrorStatus(APJ6Control_M, (NULL));

  /* block I/O */
  (void) memset(((void *) &APJ6Control_B), 0,
                sizeof(B_APJ6Control_T));

  /* states (dwork) */
  (void) memset((void *)&APJ6Control_DW, 0,
                sizeof(DW_APJ6Control_T));
  APJ6Control_PrevZCX.DiscreteTransferFcn_Reset_ZCE = UNINITIALIZED_ZCSIG;

  /* InitializeConditions for UnitDelay: '<S1>/Unit Delay1' */
  APJ6Control_DW.UnitDelay1_DSTATE = APJ6Control_P.UnitDelay1_InitialCondition;

  /* InitializeConditions for UnitDelay: '<S1>/Unit Delay' */
  APJ6Control_DW.UnitDelay_DSTATE = APJ6Control_P.UnitDelay_InitialCondition;

  /* InitializeConditions for UnitDelay: '<S1>/Unit Delay2' */
  APJ6Control_DW.UnitDelay2_DSTATE = APJ6Control_P.UnitDelay2_InitialCondition;

  /* InitializeConditions for UnitDelay: '<S1>/Unit Delay3' */
  APJ6Control_DW.UnitDelay3_DSTATE = APJ6Control_P.UnitDelay3_InitialCondition;

  /* InitializeConditions for DiscreteFir: '<Root>/Discrete FIR Filter' */
  APJ6Control_DW.DiscreteFIRFilter_states =
    APJ6Control_P.DiscreteFIRFilter_InitialStates;

  /* InitializeConditions for UnitDelay: '<S1>/Unit Delay4' */
  APJ6Control_DW.UnitDelay4_DSTATE = APJ6Control_P.UnitDelay4_InitialCondition;

  /* InitializeConditions for UnitDelay: '<S10>/UD' */
  APJ6Control_DW.UD_DSTATE = APJ6Control_P.Difference_ICPrevInput;

  /* InitializeConditions for DiscreteTransferFcn: '<S1>/Discrete Transfer Fcn' */
  APJ6Control_DW.DiscreteTransferFcn_states =
    APJ6Control_P.DiscreteTransferFcn_InitialStat;

  /* InitializeConditions for RateLimiter: '<Root>/Rate Limiter1' */
  APJ6Control_DW.PrevY = APJ6Control_P.RateLimiter1_IC;

  /* InitializeConditions for DiscreteIntegrator: '<S47>/Integrator' */
  APJ6Control_DW.Integrator_DSTATE =
    APJ6Control_P.DiscretePIDController_Initial_k;
  APJ6Control_DW.Integrator_PrevResetState = 0;

  /* InitializeConditions for DiscreteIntegrator: '<S42>/Filter' */
  APJ6Control_DW.Filter_DSTATE = APJ6Control_P.DiscretePIDController_InitialCo;
  APJ6Control_DW.Filter_PrevResetState = 0;

  /* Outputs for Atomic SubSystem: '<Root>/Initialize Function' */
  /* StringConstant: '<S5>/String Constant' */
  strncpy(&APJ6Control_B.StringConstant[0],
          &APJ6Control_P.StringConstant_String[0], 255U);
  APJ6Control_B.StringConstant[255] = '\x00';

  /* StringConstant: '<S5>/String Constant1' */
  strncpy(&APJ6Control_B.StringConstant1[0],
          &APJ6Control_P.StringConstant1_String[0], 255U);
  APJ6Control_B.StringConstant1[255] = '\x00';

  /* CCaller: '<S5>/C Caller1' */
  APJ6_Car_initialize(&APJ6Control_B.StringConstant[0U],
                      &APJ6Control_B.StringConstant1[0U]);

  /* End of Outputs for SubSystem: '<Root>/Initialize Function' */
}

/* Model terminate function */
void APJ6Control_terminate(void)
{
  /* Outputs for Atomic SubSystem: '<Root>/Terminate Function' */
  /* CCaller: '<S6>/C Caller' */
  APJ6_Car_terminate();

  /* End of Outputs for SubSystem: '<Root>/Terminate Function' */
}
