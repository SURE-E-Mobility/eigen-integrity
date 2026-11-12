// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2008-2010 Gael Guennebaud <gael.guennebaud@inria.fr>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/.

#ifndef EIGEN_STL_FUNCTORS_H
#define EIGEN_STL_FUNCTORS_H

namespace Eigen {

// Portable replacements for certain functors.
namespace numext {

template<typename T = void>
struct equal_to {
  typedef bool result_type;
  EIGEN_DEVICE_FUNC bool operator()(const T& lhs, const T& rhs) const {
    return lhs == rhs;
  }
};

template<typename T = void>
struct not_equal_to {
  typedef bool result_type;
  EIGEN_DEVICE_FUNC bool operator()(const T& lhs, const T& rhs) const {
    return lhs != rhs;
  }
};

}


namespace internal {

// default functor traits for STL functors:

template<typename T>
struct functor_traits<std::multiplies<T> >
{ enum : int { Cost = NumTraits<T>::MulCost, PacketAccess = false }; }; // MISRA 10.2.1

template<typename T>
struct functor_traits<std::divides<T> >
{ enum : int { Cost = NumTraits<T>::MulCost, PacketAccess = false }; }; // MISRA 10.2.1

template<typename T>
struct functor_traits<std::plus<T> >
{ enum : int { Cost = NumTraits<T>::AddCost, PacketAccess = false }; }; // MISRA 10.2.1

template<typename T>
struct functor_traits<std::minus<T> >
{ enum : int { Cost = NumTraits<T>::AddCost, PacketAccess = false }; }; // MISRA 10.2.1

template<typename T>
struct functor_traits<std::negate<T> >
{ enum : int { Cost = NumTraits<T>::AddCost, PacketAccess = false }; }; // MISRA 10.2.1

template<typename T>
struct functor_traits<std::logical_or<T> >
{ enum : int { Cost = 1, PacketAccess = false }; }; // MISRA 10.2.1

template<typename T>
struct functor_traits<std::logical_and<T> >
{ enum : int { Cost = 1, PacketAccess = false }; }; // MISRA 10.2.1

template<typename T>
struct functor_traits<std::logical_not<T> >
{ enum : int { Cost = 1, PacketAccess = false }; }; // MISRA 10.2.1

template<typename T>
struct functor_traits<std::greater<T> >
{ enum : int { Cost = 1, PacketAccess = false }; }; // MISRA 10.2.1

template<typename T>
struct functor_traits<std::less<T> >
{ enum : int { Cost = 1, PacketAccess = false }; }; // MISRA 10.2.1

template<typename T>
struct functor_traits<std::greater_equal<T> >
{ enum : int { Cost = 1, PacketAccess = false }; }; // MISRA 10.2.1

template<typename T>
struct functor_traits<std::less_equal<T> >
{ enum : int { Cost = 1, PacketAccess = false }; }; // MISRA 10.2.1

template<typename T>
struct functor_traits<std::equal_to<T> >
{ enum : int { Cost = 1, PacketAccess = false }; }; // MISRA 10.2.1

template<typename T>
struct functor_traits<numext::equal_to<T> >
  : functor_traits<std::equal_to<T> > {};

template<typename T>
struct functor_traits<std::not_equal_to<T> >
{ enum : int { Cost = 1, PacketAccess = false }; }; // MISRA 10.2.1

template<typename T>
struct functor_traits<numext::not_equal_to<T> >
  : functor_traits<std::not_equal_to<T> > {};




// allow to add new functors and specializations of functor_traits from outside Eigen.
// this macro is really needed because functor_traits must be specialized after it is declared but before it is used...
#ifdef EIGEN_FUNCTORS_PLUGIN
#include EIGEN_FUNCTORS_PLUGIN
#endif

} // end namespace internal

} // end namespace Eigen

#endif // EIGEN_STL_FUNCTORS_H
