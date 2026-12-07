// Large Numbers
// MIT License (C) 2026 - , Enrico P. Metzner

#ifndef LNUMBER_LCONSTANTS_H_
#define LNUMBER_LCONSTANTS_H_

#include <LargeNumbers/LNumber.h>

namespace LMath {

    LNumber& LNUMBER_MIN(unsigned int prec);
    LNumber& LNUMBER_MAX(unsigned int prec);

    LNumber& E();
    LNumber& E(unsigned int prec);
    LNumber& PI();
    LNumber& PI(unsigned int prec);

    LNumber& Artin_constant();
    LNumber& Artin_constant(unsigned int prec);
    LNumber& euler_mascheroni();
    LNumber& euler_mascheroni(unsigned int prec);
    LNumber& Feigenbaum_alpha();
    LNumber& Feigenbaum_alpha(unsigned int prec);
    LNumber& Feigenbaum_delta();
    LNumber& Feigenbaum_delta(unsigned int prec);
    LNumber& Foias_constant();
    LNumber& Foias_constant(unsigned int prec);
    LNumber& NNCF_constant();
    LNumber& NNCF_constant(unsigned int prec);

    LNumber& ln2();
    LNumber& ln2(unsigned int prec);
    LNumber& ln10();
    LNumber& ln10(unsigned int prec);
    LNumber& ln2p31();
    LNumber& ln2p31(unsigned int prec);
    LNumber& rootpi();
    LNumber& rootpi(unsigned int prec);
    LNumber& lnrt2pi();
    LNumber& lnrt2pi(unsigned int prec);

    LNumber& Ai0();
    LNumber& Ai0(unsigned int prec);
    LNumber& Aip0();
    LNumber& Aip0(unsigned int prec);
    LNumber& Bi0();
    LNumber& Bi0(unsigned int prec);
    LNumber& Bip0();
    LNumber& Bip0(unsigned int prec);

}

#endif /* LNUMBER_LCONSTANTS_H_ */
