// Large Numbers
// MIT License (C) 2026 - , Enrico P. Metzner

#include <LargeNumbers/LNumber.h>

#ifndef LMATH_H_
#define LMATH_H_

// **********************
// **** Real Numbers ****
// **********************

namespace std {

    LMath::LNumber& floor(LMath::LNumber& x);
    LMath::LNumber& ceil(LMath::LNumber& x);
    LMath::LNumber& mod(LMath::LNumber& x, LMath::LNumber& m);

    LMath::LNumber& min(LMath::LNumber& x, LMath::LNumber& y);
    LMath::LNumber& max(LMath::LNumber& x, LMath::LNumber& y);

    LMath::LNumber& invsqrt(LMath::LNumber& x);
    LMath::LNumber& sqrt(LMath::LNumber& x);
    LMath::LNumber& hypot(LMath::LNumber& x, LMath::LNumber& y);
    LMath::LNumber& cbrt(LMath::LNumber& x);

    LMath::LNumber& exp(LMath::LNumber& x);
    LMath::LNumber& expm1(LMath::LNumber& x);
    LMath::LNumber& pow(LMath::LNumber& x, int e);
    LMath::LNumber& pow(LMath::LNumber& x, long long int e);
    LMath::LNumber& pow(LMath::LNumber& x, LMath::LNumber& e);
    LMath::LNumber& log(LMath::LNumber& x);

    LMath::LNumber& sin(LMath::LNumber& x);
    LMath::LNumber& cos(LMath::LNumber& x);
    LMath::LNumber& tan(LMath::LNumber& x);
    LMath::LNumber& csc(LMath::LNumber& x);
    LMath::LNumber& sec(LMath::LNumber& x);
    LMath::LNumber& cot(LMath::LNumber& x);

    LMath::LNumber& asin(LMath::LNumber& x);
    LMath::LNumber& acos(LMath::LNumber& x);
    LMath::LNumber& atan(LMath::LNumber& x);
    LMath::LNumber& atan2(LMath::LNumber& y, LMath::LNumber& x);
    LMath::LNumber& acsc(LMath::LNumber& x);
    LMath::LNumber& asec(LMath::LNumber& x);
    LMath::LNumber& acot(LMath::LNumber& x);

    LMath::LNumber& sinh(LMath::LNumber& x);
    LMath::LNumber& cosh(LMath::LNumber& x);
    LMath::LNumber& tanh(LMath::LNumber& x);
    LMath::LNumber& csch(LMath::LNumber& x);
    LMath::LNumber& sech(LMath::LNumber& x);
    LMath::LNumber& coth(LMath::LNumber& x);

    LMath::LNumber& arsinh(LMath::LNumber& x);
    LMath::LNumber& arcosh(LMath::LNumber& x);
    LMath::LNumber& artanh(LMath::LNumber& x);
    LMath::LNumber& arcsch(LMath::LNumber& x);
    LMath::LNumber& arsech(LMath::LNumber& x);
    LMath::LNumber& arcoth(LMath::LNumber& x);

} /* namespace std */

// *************************
// **** Complex Numbers ****
// *************************

namespace LMath {

    LComplex& unitCplxFromAngle(LNumber& x);

}

namespace std {

    LMath::LNumber& sqmag(LMath::LComplex& z);
    LMath::LNumber& arg(LMath::LComplex& z);

    LMath::LComplex& sqrt(LMath::LComplex& z);
    LMath::LComplex& cbrt(LMath::LComplex& z);

    LMath::LComplex& exp(LMath::LComplex& z);
    LMath::LComplex& log(LMath::LComplex& z);
    LMath::LComplex& pow(LMath::LComplex& z, int e);
    LMath::LComplex& pow(LMath::LComplex& z, long long int e);
    LMath::LComplex& pow(LMath::LComplex& z, LMath::LNumber& e);
    LMath::LComplex& pow(LMath::LComplex& z, LMath::LComplex& e);

    LMath::LComplex& sin(LMath::LComplex& z);
    LMath::LComplex& cos(LMath::LComplex& z);
    LMath::LComplex& tan(LMath::LComplex& z);
    LMath::LComplex& csc(LMath::LComplex& z);
    LMath::LComplex& sec(LMath::LComplex& z);
    LMath::LComplex& cot(LMath::LComplex& z);

    LMath::LComplex& asin(LMath::LComplex& z);
    LMath::LComplex& acos(LMath::LComplex& z);
    LMath::LComplex& atan(LMath::LComplex& z);
    LMath::LComplex& acsc(LMath::LComplex& z);
    LMath::LComplex& asec(LMath::LComplex& z);
    LMath::LComplex& acot(LMath::LComplex& z);

    LMath::LComplex& sinh(LMath::LComplex& z);
    LMath::LComplex& cosh(LMath::LComplex& z);
    LMath::LComplex& tanh(LMath::LComplex& z);
    LMath::LComplex& csch(LMath::LComplex& z);
    LMath::LComplex& sech(LMath::LComplex& z);
    LMath::LComplex& coth(LMath::LComplex& z);

    LMath::LComplex& arsinh(LMath::LComplex& z);
    LMath::LComplex& arcosh(LMath::LComplex& z);
    LMath::LComplex& artanh(LMath::LComplex& z);
    LMath::LComplex& arcsch(LMath::LComplex& z);
    LMath::LComplex& arsech(LMath::LComplex& z);
    LMath::LComplex& arcoth(LMath::LComplex& z);

}

#endif /* LNUMBER_LMATHS_H_ */
