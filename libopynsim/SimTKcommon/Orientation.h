#pragma once

/** @file
 *
 * These are numerical utility classes for dealing with the relative orientations
 * of geometric objects. These build on the basic arithmetic classes for small
 * vectors and matrices.
 */

#include <SimTKcommon/internal/common.h>
#include <SimTKcommon/Constants.h>

//-----------------------------------------------------------------------------
// Some handy conversion constants.
// Use templatized inline conversion routines instead whenever possible.
// These are defined so that you can multiply by them. For example, if you have
// an angle qRad in radians and want to convert to degrees, write qDeg = qRad*SimTK_RTD.
// Note that the expressions here will always be evaluated at compile time, yielding
// long double results which you can cast to smaller sizes if you want.
//-----------------------------------------------------------------------------
#define SimTK_RTD (180/SimTK_PI)
#define SimTK_DTR (SimTK_PI/180)

//-----------------------------------------------------------------------------
namespace SimTK {

inline static Real  convertRadiansToDegrees(const Real rad) { return rad*Real(SimTK_RTD); }
inline static Real  convertDegreesToRadians(const Real deg) { return deg*Real(SimTK_DTR); }


//------------------------------------------------------------------------------
}  // End of namespace SimTK
