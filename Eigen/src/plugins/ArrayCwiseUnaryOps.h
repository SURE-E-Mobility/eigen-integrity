#ifndef EIGEN_PLUGINS_ARRAYCWISEUNARYOPS_H // MISRA 19.2.1
#define EIGEN_PLUGINS_ARRAYCWISEUNARYOPS_H // MISRA 19.2.1


typedef CwiseUnaryOp<internal::scalar_abs_op<Scalar>, const Derived> AbsReturnType;
typedef CwiseUnaryOp<internal::scalar_arg_op<Scalar>, const Derived> ArgReturnType;
typedef CwiseUnaryOp<internal::scalar_abs2_op<Scalar>, const Derived> Abs2ReturnType;
typedef CwiseUnaryOp<internal::scalar_sqrt_op<Scalar>, const Derived> SqrtReturnType;
typedef CwiseUnaryOp<internal::scalar_rsqrt_op<Scalar>, const Derived> RsqrtReturnType;
typedef CwiseUnaryOp<internal::scalar_sign_op<Scalar>, const Derived> SignReturnType;
typedef CwiseUnaryOp<internal::scalar_inverse_op<Scalar>, const Derived> InverseReturnType;
typedef CwiseUnaryOp<internal::scalar_boolean_not_op<Scalar>, const Derived> BooleanNotReturnType;

typedef CwiseUnaryOp<internal::scalar_exp_op<Scalar>, const Derived> ExpReturnType;
typedef CwiseUnaryOp<internal::scalar_expm1_op<Scalar>, const Derived> Expm1ReturnType;
typedef CwiseUnaryOp<internal::scalar_log_op<Scalar>, const Derived> LogReturnType;
typedef CwiseUnaryOp<internal::scalar_log1p_op<Scalar>, const Derived> Log1pReturnType;
typedef CwiseUnaryOp<internal::scalar_log10_op<Scalar>, const Derived> Log10ReturnType;
typedef CwiseUnaryOp<internal::scalar_log2_op<Scalar>, const Derived> Log2ReturnType;
typedef CwiseUnaryOp<internal::scalar_cos_op<Scalar>, const Derived> CosReturnType;
typedef CwiseUnaryOp<internal::scalar_sin_op<Scalar>, const Derived> SinReturnType;
typedef CwiseUnaryOp<internal::scalar_tan_op<Scalar>, const Derived> TanReturnType;
typedef CwiseUnaryOp<internal::scalar_acos_op<Scalar>, const Derived> AcosReturnType;
typedef CwiseUnaryOp<internal::scalar_asin_op<Scalar>, const Derived> AsinReturnType;
typedef CwiseUnaryOp<internal::scalar_atan_op<Scalar>, const Derived> AtanReturnType;
typedef CwiseUnaryOp<internal::scalar_tanh_op<Scalar>, const Derived> TanhReturnType;
typedef CwiseUnaryOp<internal::scalar_logistic_op<Scalar>, const Derived> LogisticReturnType;
typedef CwiseUnaryOp<internal::scalar_sinh_op<Scalar>, const Derived> SinhReturnType;
#if EIGEN_HAS_CXX11_MATH
typedef CwiseUnaryOp<internal::scalar_atanh_op<Scalar>, const Derived> AtanhReturnType;
typedef CwiseUnaryOp<internal::scalar_asinh_op<Scalar>, const Derived> AsinhReturnType;
typedef CwiseUnaryOp<internal::scalar_acosh_op<Scalar>, const Derived> AcoshReturnType;
#endif
typedef CwiseUnaryOp<internal::scalar_cosh_op<Scalar>, const Derived> CoshReturnType;
typedef CwiseUnaryOp<internal::scalar_square_op<Scalar>, const Derived> SquareReturnType;
typedef CwiseUnaryOp<internal::scalar_cube_op<Scalar>, const Derived> CubeReturnType;
typedef CwiseUnaryOp<internal::scalar_round_op<Scalar>, const Derived> RoundReturnType;
typedef CwiseUnaryOp<internal::scalar_rint_op<Scalar>, const Derived> RintReturnType;
typedef CwiseUnaryOp<internal::scalar_floor_op<Scalar>, const Derived> FloorReturnType;
typedef CwiseUnaryOp<internal::scalar_ceil_op<Scalar>, const Derived> CeilReturnType;
typedef CwiseUnaryOp<internal::scalar_isnan_op<Scalar>, const Derived> IsNaNReturnType;
typedef CwiseUnaryOp<internal::scalar_isinf_op<Scalar>, const Derived> IsInfReturnType;
typedef CwiseUnaryOp<internal::scalar_isfinite_op<Scalar>, const Derived> IsFiniteReturnType;

EIGEN_STRONG_INLINE const AbsReturnType
abs() const
{
  return AbsReturnType(derived());
}

EIGEN_STRONG_INLINE const ArgReturnType
arg() const
{
  return ArgReturnType(derived());
}

EIGEN_STRONG_INLINE const Abs2ReturnType
abs2() const
{
  return Abs2ReturnType(derived());
}

inline const ExpReturnType
exp() const
{
  return ExpReturnType(derived());
}

inline const Expm1ReturnType
expm1() const
{
  return Expm1ReturnType(derived());
}

inline const LogReturnType
log() const
{
  return LogReturnType(derived());
}

inline const Log1pReturnType
log1p() const
{
  return Log1pReturnType(derived());
}

inline const Log10ReturnType
log10() const
{
  return Log10ReturnType(derived());
}

inline const Log2ReturnType
log2() const
{
  return Log2ReturnType(derived());
}

inline const SqrtReturnType
sqrt() const
{
  return SqrtReturnType(derived());
}

inline const RsqrtReturnType
rsqrt() const
{
  return RsqrtReturnType(derived());
}

inline const SignReturnType
sign() const
{
  return SignReturnType(derived());
}


inline const CosReturnType
cos() const
{
  return CosReturnType(derived());
}


inline const SinReturnType
sin() const
{
  return SinReturnType(derived());
}

inline const TanReturnType
tan() const
{
  return TanReturnType(derived());
}

inline const AtanReturnType
atan() const
{
  return AtanReturnType(derived());
}

inline const AcosReturnType
acos() const
{
  return AcosReturnType(derived());
}

inline const AsinReturnType
asin() const
{
  return AsinReturnType(derived());
}

inline const TanhReturnType
tanh() const
{
  return TanhReturnType(derived());
}

inline const SinhReturnType
sinh() const
{
  return SinhReturnType(derived());
}

inline const CoshReturnType
cosh() const
{
  return CoshReturnType(derived());
}

#if EIGEN_HAS_CXX11_MATH
inline const AtanhReturnType
atanh() const
{
  return AtanhReturnType(derived());
}

inline const AsinhReturnType
asinh() const
{
  return AsinhReturnType(derived());
}

inline const AcoshReturnType
acosh() const
{
  return AcoshReturnType(derived());
}
#endif

inline const LogisticReturnType
logistic() const
{
  return LogisticReturnType(derived());
}

inline const InverseReturnType
inverse() const
{
  return InverseReturnType(derived());
}

inline const SquareReturnType
square() const
{
  return SquareReturnType(derived());
}

inline const CubeReturnType
cube() const
{
  return CubeReturnType(derived());
}

inline const RintReturnType
rint() const
{
  return RintReturnType(derived());
}

inline const RoundReturnType
round() const
{
  return RoundReturnType(derived());
}

inline const FloorReturnType
floor() const
{
  return FloorReturnType(derived());
}

inline const CeilReturnType
ceil() const
{
  return CeilReturnType(derived());
}

template<int N> struct ShiftRightXpr {
  typedef CwiseUnaryOp<internal::scalar_shift_right_op<Scalar, N>, const Derived> Type;
};

/** \returns an expression of \c *this with the \a Scalar type arithmetically
  * shifted right by \a N bit positions.
  *
  * The template parameter \a N specifies the number of bit positions to shift.
  * 
  * \sa shiftLeft()
  */
template<int N>
typename ShiftRightXpr<N>::Type
shiftRight() const
{
  return typename ShiftRightXpr<N>::Type(derived());
}


template<int N> struct ShiftLeftXpr {
  typedef CwiseUnaryOp<internal::scalar_shift_left_op<Scalar, N>, const Derived> Type;
};

/** \returns an expression of \c *this with the \a Scalar type logically
  * shifted left by \a N bit positions.
  *
  * The template parameter \a N specifies the number of bit positions to shift.
  *
  * \sa shiftRight()
  */
template<int N>
typename ShiftLeftXpr<N>::Type
shiftLeft() const
{
  return typename ShiftLeftXpr<N>::Type(derived());
}

inline const IsNaNReturnType
isNaN() const
{
  return IsNaNReturnType(derived());
}

inline const IsInfReturnType
isInf() const
{
  return IsInfReturnType(derived());
}

inline const IsFiniteReturnType
isFinite() const
{
  return IsFiniteReturnType(derived());
}

inline const BooleanNotReturnType
operator!() const
{
  EIGEN_STATIC_ASSERT((internal::is_same<bool,Scalar>::value),
                      THIS_METHOD_IS_ONLY_FOR_EXPRESSIONS_OF_BOOL);
  return BooleanNotReturnType(derived());
}


// --- SpecialFunctions module ---

typedef CwiseUnaryOp<internal::scalar_lgamma_op<Scalar>, const Derived> LgammaReturnType;
typedef CwiseUnaryOp<internal::scalar_digamma_op<Scalar>, const Derived> DigammaReturnType;
typedef CwiseUnaryOp<internal::scalar_erf_op<Scalar>, const Derived> ErfReturnType;
typedef CwiseUnaryOp<internal::scalar_erfc_op<Scalar>, const Derived> ErfcReturnType;
typedef CwiseUnaryOp<internal::scalar_ndtri_op<Scalar>, const Derived> NdtriReturnType;

inline const LgammaReturnType
lgamma() const
{
  return LgammaReturnType(derived());
}

inline const DigammaReturnType
digamma() const
{
  return DigammaReturnType(derived());
}

inline const ErfReturnType
erf() const
{
  return ErfReturnType(derived());
}

inline const ErfcReturnType
erfc() const
{
  return ErfcReturnType(derived());
}

inline const NdtriReturnType
ndtri() const
{
  return NdtriReturnType(derived());
}

#endif /* MISRA 19.2.1 */ // EIGEN_PLUGINS_ARRAYCWISEUNARYOPS_H
