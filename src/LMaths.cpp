// Large Numbers
// MIT License (C) 2026 - , Enrico P. Metzner

#include <math.h>

#include <LargeNumbers/LNumber.h>
#include <LargeNumbers/LConstants.h>
#include <LargeNumbers/LMaths.h>

namespace std { // Real Numbers

    LMath::LNumber& floor(LMath::LNumber& x)
    {
        LMath::LNumber* res = new LMath::LNumber(x);
        if(isnan(x) || isinf(x) || LMath::is0(x))
        {
            return *res;
        }
        if(x.expo()+1>=(int)x.length())
        {
            return *res;
        }
        LMath::LNumber f = x.fract(); //has the same sign as x
        if(LMath::is0(f))
        {
            return *res;
        }
        *res = x-f;
        if(!LMath::is0(f) && !x.sign())
        {
            *res -= 1;
        }
        return *res;
    }

    LMath::LNumber& ceil(LMath::LNumber& x)
    {
        LMath::LNumber* res = new LMath::LNumber(x);
        if(isnan(x) || isinf(x) || LMath::is0(x))
        {
            return *res;
        }
        if(x.expo()+1>=(int)x.length())
        {
            return *res;
        }
        LMath::LNumber f = x.fract(); //has the same sign as x
        if(LMath::is0(f))
        {
            return *res;
        }
        *res = x-f;
        if(!LMath::is0(f) && x.sign())
        {
            *res += 1;
        }
        return *res;
    }

    LMath::LNumber& mod(LMath::LNumber& x, LMath::LNumber& m)
    {
        LMath::LNumber *res = new LMath::LNumber(x/m);
        if(isnan(*res) || LMath::is0(*res))
        {
            return *res;
        }
        if(isinf(*res))
        {
            res->setnan();
            return *res;
        }
        if(m.sign())
        {
            *res = x - (floor(*res) * m);
        }
        else
        {
            *res = x - (ceil(*res) * m);
        }
        return *res;
    }




    LMath::LNumber& min(LMath::LNumber& x, LMath::LNumber& y)
    {
        if(isnan(x))
        {
            return x;
        }
        if(isnan(y))
        {
            return y;
        }
        if((LMath::is0(x) && LMath::is0(y)) || (isinf(x) && isinf(y)))
        {
            if(x.sign()==y.sign())
            {
                return x;
            }
            else
            {
                if(x.sign())
                {
                    return y;
                }
                else
                {
                    return x;
                }
            }
        }
        if(y < x)
        {
            return y;
        }
        else
        {
            return x;
        }
    }

    LMath::LNumber& max(LMath::LNumber& x, LMath::LNumber& y)
    {
        if(isnan(x))
        {
            return x;
        }
        if(isnan(y))
        {
            return y;
        }
        if((LMath::is0(x) && LMath::is0(y)) || (isinf(x) && isinf(y)))
        {
            if(x.sign()==y.sign())
            {
                return x;
            }
            else
            {
                if(x.sign())
                {
                    return x;
                }
                else
                {
                    return y;
                }
            }
        }
        if(y > x)
        {
            return y;
        }
        else
        {
            return x;
        }
    }




    LMath::LNumber& invsqrt(LMath::LNumber& x)
    {
        return 1.0/sqrt(x);
    }

    LMath::LNumber& sqrt(LMath::LNumber& x)
    {
        LMath::LNumber *res = new LMath::LNumber(x);
        //check for NaN, INF and ZERO
        if(!x.sign())
        {
            res->setnan();
            return *res;
        }
        if(isnan(x) || isinf(x) || LMath::is0(x))
        {
            return *res;
        }
        // **** calculates via the Heron-algorithm ****
        // first estimate: half the exponent
        LMath::LNumber rt(x);
        rt.setPrecision(x.length()+2u);
        int dExpo = x.expo()/2;
        rt.setExpo(x.expo()-dExpo);
        int dSubExpo = ((x.expo()&1)*31+x.subexpo()) >> 1;
        rt = rt >> dSubExpo;
        int dSteps = 10 + (int) (log(x.length()+3u)/log(2.0));
//        std::cout << "[DEBUG] dSteps = " << dSteps << std::endl;
        for(int s=0; s<=dSteps; s++) {
            rt = (x / rt + rt) >> 1;
        }
        *res = rt;
        res->setPrecision(x.length());
        return *res;
    }

    LMath::LNumber& cbrt(LMath::LNumber& x)
    {
        LMath::LNumber *res = new LMath::LNumber(x);
        //check for NaN, INF and ZERO
        if(isnan(x) || isinf(x) || LMath::is0(x))
        {
            return *res;
        }
        // **** calculates via the Heron-algorithm ****
        // first estimate: one third of the exponent
        LMath::LNumber rt(x);
        rt.setPrecision(x.length()+2u);
        long long int dExpo = (2ll*(long long int)x.expo())/3ll;
        rt.setExpo(x.expo()-(int)dExpo);
//        int dSubExpo = (((x.expo()%2)*31+x.subexpo())/2);
//        rt = rt >> dSubExpo;
        int dSteps = 10 + ((int) (log(x.length()+3.0)/log(3.0)));
        LMath::LNumber r3,diff;
        for(int s=0; s<=dSteps; s++) {
            r3 = rt*rt*rt;
            rt *= (r3 + x + x) / (r3 + r3 + x);
        }
        *res = rt;
        res->setPrecision(x.length());
        return *res;
    }

    LMath::LNumber& hypot(LMath::LNumber& x, LMath::LNumber& y)
    {
        unsigned int p = max(x.length(),y.length());
        LMath::LNumber* res = new LMath::LNumber(0, p);
        if(isnan(x) || isnan(y)) {
            res->setnan();
            return *res;
        }
        if(isinf(x) || isinf(y)) {
            res->setinf();
            return *res;
        }
        if(is0(x)) {
            *res = y;
            return *res;
        }
        if(is0(y)) {
            *res = x;
            return *res;
        }
        if(p < (LMath::expo_inf>>1)-5u) {
            // fast way, if no overflow occures
            *res = sqrt(x*x + y*y);
            return *res;
        }
        LMath::LNumber ax(abs(x));
        LMath::LNumber ay(abs(y));
        if(ax > ay)
        {
            LMath::LNumber r(ay/ax);
            *res = ax*sqrt(r*r+1.0);
        }
        else
        {
            LMath::LNumber r(ax/ay);
            *res = ay*sqrt(r*r+1.0);
        }
        return *res;
    }




    // *****************************
    // **** exponential, powers ****
    // *****************************

    LMath::LNumber& exp(LMath::LNumber& x)
    {
        LMath::LNumber* res = new LMath::LNumber(x);
        //check for Nan and INF
        if(isnan(x))
        {
            return *res;
        }
        if(isinf(x))
        {
            if(!x.sign())
            {
                res->set0();
            }
            return *res;
        }
        if(LMath::is0(x))
        {
            *res = 1;
            return *res;
        }
        if(abs((long long int)x) > 23025850972ll)
        {
            //if value is too large in magnitude, the exponential is not accurately representable
            //and will definitely be INF or zero
            if(x.sign())
            {
                res->setinf();
            }
            else
            {
                *res = 0;
            }
            return *res;
        }
        //calculate Integer-part and Floating-part seperatly
        unsigned int xlen = x.length();
        LMath::LNumber xf(x);
        if(xf.expo()>=0)
        {
            LMath::LNumber xi(floor(x));
            xf = x - xi;
//            std::cout << "[DEBUG] xi = " << xi << std::endl;
//            std::cout << "[DEBUG] xf = " << xf << std::endl;
            long long int lxi = (long long int)xi;
            *res = pow(LMath::E(xlen/10+xlen), lxi).setPrecision(xlen);
        }
        else
        {
            *res = 1;
        }
//        std::cout << "[DEBUG] exp(xi) = " << *res << std::endl;
        if(!LMath::is0(xf))
        {
            //shift xf to apropriate range
            int ms = std::min(100,std::max(0, 2+(int)xf.length()/100+xf.expo()));
            xf.setExpo(xf.expo()-ms);
//            std::clog << "shift: " << ms << std::endl;
            //estimate number of neccessary taylor terms
            unsigned int nmax = std::max(1u,xf.length()/ms);
            nmax = 4u+std::max(1u,xf.length()/ms - (int)((nmax*std::log(nmax)-nmax-2)/21.5));
            nmax = 4u+std::max(1u,xf.length()/ms - (int)((nmax*std::log(nmax)-nmax-2)/21.5));
//            std::clog << "terms: " << nmax << std::endl;
            //calc taylor expansion
            int prec_off = 2*ms + 1;
            xf.setPrecision(xlen + prec_off);
            LMath::LNumber eflt(1.0);
            LMath::LNumber* summands = new LMath::LNumber[nmax];
            LMath::LNumber xp(1.0);
            LMath::LNumber gm(1.0);
            for(unsigned int i=0; i<nmax; i++)
            {
                xp *= xf;
                gm *= 1+(int)i;
                summands[i] = xp / gm;
                if(i%1024u==1023u)
                {
                    xp /= gm;
                    gm = 1.0;
                }
                if(i%31u==30u)
                {
                    unsigned int np = xlen + prec_off - i/31;
                    xp.setPrecision(np);
                    gm.setPrecision(np);
                }
            }
            for(int i=(int)nmax-2; i>=0; i--)
            {
                summands[i] += summands[i+1u];
            }
            eflt += summands[0];
//            std::clog << "eflt befor squaring: " << eflt << std::endl;
            for(int i=31*ms; i>0; i--)
            {
                eflt *= eflt;
            }
//            std::clog << "[DEBUG] eflt after squaring: " << eflt << std::endl;
            eflt.setPrecision(xlen);
            *res *= eflt;
            delete summands;
        }
        return *res;
    }

    LMath::LNumber& expm1(LMath::LNumber& x)
    {
        LMath::LNumber* res = new LMath::LNumber(x);
        //check for Nan and INF
        if(isnan(x) || LMath::is0(x))
        {
            return *res;
        }
        if(isinf(x))
        {
            if(!x.sign())
            {
                *res = -1.0;
            }
            return *res;
        }
        if(x.expo()>=0)
        {
            *res = exp(*res) - 1.0;
            return *res;
        }
        *res = 0;
//        std::cout << "[DEBUG] exp(xi) = " << *res << std::endl;
        unsigned int xlen = x.length();
        int shift = xlen<10000 ? 0 : xlen < 100000 ? 31 : 62;
        unsigned int nmax = 0;
        double l10 = std::log10(xlen);
//        std::cout << "[DEBUG] for xf: expo=" << xf.expo() << ", subexpo=" << xf.subexpo() << std::endl;
        int se = (int)std::ceil(10.0*l10*l10);
//        std::cout << "[DEBUG] shift towards " << se << std::endl;
        se = std::max(se+x.subexpo()+31*x.expo(),0);
//        std::cout << "[DEBUG] shift executed " << se << std::endl;
        int prec_off = (se+30)/31 + 1;
        LMath::LNumber xf(x);
        xf.setPrecision(xlen + prec_off);
        if(shift==0)
        {
            nmax = (unsigned int) std::ceil(1.8*std::pow((double)xlen,0.75)+30.0124);
        }
        if(shift==1)
        {
            nmax = (unsigned int) std::ceil(1.04858*std::pow((double)xlen,0.810462868283));
        }
        if(shift==2)
        {
            nmax = (unsigned int) std::ceil(0.708298*std::pow((double)xlen,0.844539844334));
        }
//            std::cout << "[DEBUG] nmax " << nmax << std::endl;
        if(se>0)
        {
            xf = xf >> se;
        }
//            std::cout << "[DEBUG] xf after shift: " << xf << std::endl;
        LMath::LNumber* summands = new LMath::LNumber[nmax];
        LMath::LNumber xp(1.0);
        LMath::LNumber gm(1.0);
        for(unsigned int i=0; i<nmax; i++)
        {
            xp *= xf;
            gm *= 1+(int)i;
            summands[i] = xp / gm;
            if(i%1024u==1023u)
            {
                xp /= gm;
                gm = 1.0;
            }
            if(i%31u==30u)
            {
                unsigned int np = xlen + prec_off - i/31;
                xp.setPrecision(np);
                gm.setPrecision(np);
            }
        }
        for(int i=(int)nmax-2; i>=0; i--)
        {
            summands[i] += summands[i+1];
        }
        *res = summands[0];
//        std::cout << "[DEBUG] eflt befor squaring: " << eflt << std::endl;
        for(int i=se; i>0; i--)
        {
            *res *= *res;
        }
//        std::cout << "[DEBUG] eflt after squaring: " << eflt << std::endl;
        res->setPrecision(xlen);
        delete summands;
        return *res;
    }

    LMath::LNumber& pow(LMath::LNumber& x, int e)
    {
        int ae = std::abs(e);
        LMath::LNumber *res = new LMath::LNumber(1,x.length());
        if(std::isnan(x))
        {
            res->setnan();
            return *res;
        }
        if(is0(x))
        {
            if(e<=0)
            {
                res->setnan();
            }
            else
            {
                res->set0();
            }
            return *res;
        }
        if(std::isinf(x)) {
            if(e==0)
            {
                res->setnan();
            }
            else
            if(e<0)
            {
                res->set0();
            }
            else
            {
                res->setinf();
                if(!x.sign() && (e&1)==1)
                {
                    res->negate();
                }
            }
            return *res;
        }
        if(e==0)
        {
            return *res;
        }
        LMath::LNumber p(x);
        while(ae>0)
        {
            if((ae&1)==1)
            {
                *res *= p;
            }
            p *= p;
            ae >>= 1;
        }
        if(e<0)
        {
            *res = 1.0 / *res;
        }
        return *res;
    }

    LMath::LNumber& pow(LMath::LNumber& x, long long int e)
    {
        long long int ae = std::abs(e);
        LMath::LNumber *res = new LMath::LNumber(1,x.length());
        if(std::isnan(x))
        {
            res->setnan();
            return *res;
        }
        if(is0(x))
        {
            if(e<=0ll)
            {
                res->setnan();
            }
            else
            {
                res->set0();
            }
            return *res;
        }
        if(std::isinf(x)) {
            if(e==0ll)
            {
                res->setnan();
            }
            else
            if(e<0ll)
            {
                res->set0();
            }
            else
            {
                res->setinf();
                if(!x.sign() && (e&1ll)==1ll)
                {
                    res->negate();
                }
            }
            return *res;
        }
        if(e==0ll)
        {
            return *res;
        }
        LMath::LNumber p(x);
        while(ae>0ll)
        {
            if((ae&1ll)==1ll)
            {
                *res *= p;
            }
            p *= p;
            ae >>= 1;
        }
        if(e<0ll)
        {
            *res = 1.0 / *res;
        }
        return *res;
    }

    LMath::LNumber& pow(LMath::LNumber& x, LMath::LNumber& e)
    {
        unsigned int mxl = std::max(x.length(),e.length());
        if(!LMath::is0(e.fract()))
        {
            LMath::LNumber xc(x);
            xc.setPrecision(mxl);
            return exp(log(xc)*e);
        }
        LMath::LNumber *res = new LMath::LNumber(1,mxl);
        if(LMath::is0(e))
        {
            return *res;
        }
        double dm = (31.0*x.expo()+x.subexpo())*std::log(2.0);
        dm *= (double)e;
        if(std::abs(dm)>23025850972.0)
        {
            if(dm<0.0)
            {
                res->set0();
            }
            else
            {
                res->setinf();
            }
            return *res;
        }
        LMath::LNumber p(x);
        p.setPrecision(mxl);
        for(int m=e.expo(); m>=0; --m)
        {
            if(m>=(int)e.length())
            {
                for(int i=0; i<31; ++i)
                    p *= p;
            }
            else
            {
                unsigned int an = e.num()[m];
                while(an>0)
                {
                    if((an&1)==1)
                        *res *= p;
                    p *= p;
                    an >>= 1;
                }
            }
        }
        if(!e.sign())
        {
            *res = 1.0 / *res;
        }
        return *res;
    }

    LMath::LNumber& log(LMath::LNumber& x)
    {
        LMath::LNumber *res = new LMath::LNumber(x);
        if(isnan(x))
        {
            return *res;
        }
        if(LMath::is0(x) || !x.sign())
        {
            res->setnan();
            return *res;
        }
        if(isinf(x))
        {
            return *res;
        }
//        std::clog << "X = " << x.copy().setPrecision(30) << std::endl;
        //*****************************************
        // Taylor:
        //                ____
        //                \   inf    (-1)^i    / x-1 \^(2i+1)
        //    ln(x) = 2 *  >         ------  * | --- |
        //                /___i=0     2i+1     \ x+1 /
        //
        //    optimal when x ~ 1.0
        //
        // Optimisations:
        //
        //  ln(x) = ln(x*x)/2 <- not useful, because |x^2-1|>|x-1|
        //  ln(x) = ln(x*2^k)-k*ln(2) -> find k s.t.  0.5 <= (x*2^k)^2 <= 2.0
        //*****************************************
        unsigned int wp = x.length();
        long long int me = 31ll * x.expo();
        me += (long long int)x.subexpo();
        LMath::LNumber shifted(x);
        shifted.setExpo(0);
        shifted = shifted.setMiniumPrecision(wp+10u) >> x.subexpo();
        if(shifted.length()>1) {
            // root 2 ~ LNumber[+|1,889516851,2096050754,...]
            if(shifted.num()[1] > 889516851) {
                me++;
                shifted = shifted >> 1;
            }
        }
//        std::clog << "shifted value: " << shifted << std::endl;
        *res = LMath::ln2(wp+10u) * me;
        //Taylor series
        unsigned int nmax = 86;
        LMath::LNumber u((shifted-1.0)/(shifted+1.0));
        LMath::LNumber u2(u*u);
        LMath::LNumber* summands = new LMath::LNumber[nmax];
        summands[0] = u;
        for(unsigned int i=1; i<nmax; i++)
        {
            u *= u2;
            summands[i] = u / (int)(i+i+1);
        }
        for(int i=(int)nmax-2; i>=0; i--)
        {
            summands[i] += summands[i+1];
        }
        *res += summands[0] << 1; // == multiply by 2
//        std::clog << "before halley refinement: " << *res << std::endl;
        // Refinement with halley approximation
        // source: https://www.hvks.com/Numerical/Downloads/HVE%20Fast%20Log()%20calculation%20for%20arbitrary%20precision.pdf
        // word = 2^31, bits = 31*len(x)
        // ratio len(x)/14 results from u=(r2-1)/(r2+1)~0.171572... and (u^(2*nmax+1))/(2*nmax+1) ~ (1/word)^14 size of last summand
        // offset by 2 to be sure
        nmax = 2u + (unsigned int) std::max(0.0, std::log(x.length()/14.0)/std::log(3.0));
//        std::clog << "halley steps: " << nmax << std::endl;
        for(unsigned int i=0; i<nmax; i++)
        {
            LMath::LNumber approx(std::exp(*res));
            *res += ((x-approx)/(x+approx)) << 1;
            // if ( i+1u < nmax )
            // {
            //     std::clog << "during halley refinement: " << *res << std::endl;
            // }
        }
//        std::clog << "after halley refinement:  " << *res << std::endl;
        delete summands;
        return res->setPrecision(wp);
    }




    // ************************
    // **** trigonometrics ****
    // ************************

    LMath::LNumber& sin(LMath::LNumber& x)
    {
        LMath::LNumber *res = new LMath::LNumber(x);
        if(LMath::is0(x) || isnan(x))
        {
            return *res;
        }
        LMath::LNumber pi = LMath::PI(x.length());
        LMath::LNumber xr = x / pi;
        int xre = xr.expo();
        unsigned int xrl = xr.length();
        int off = (int)std::min(4u,xrl/10u);
        if(xre-off>=(int)xr.length())
        {
            res->setnan();
            return *res;
        }
        if(xre>0)
        {
            if((xr.num()[xre]&1)==1)
            {
                xr.negate();
            }
        }
        LMath::LNumber xm = xr.fract()*pi;
        if(LMath::is0(xm))
        {
            res->set0();
            return *res;
        }
        *res = xm;
        int minexpo = xm.expo() - (int)xm.length()-2;
        if(xm.expo()<=(int)xm.length()+2+LMath::expo_zero)
        {
            minexpo = LMath::expo_zero;
        }
//        std::cout << "[DENUG] minexpo = " << minexpo << std::endl;
        unsigned int ilen = 543142u/20u; // 5068560;
        LMath::LNumber* summands = new LMath::LNumber[ilen];
//        std::cout << "[DEBUG] allocation successful" << std::endl;
        int i=0;
        LMath::LNumber xp(xm);
        LMath::LNumber pt(1.0,x.length()+2u);
        long long int lli = 0;
        xm *= xm;
        for(i=0; i<(int)ilen; i++)
        {
            lli += 2ll;
            xp *= xm;
            pt *= lli*(lli+1ll);
            summands[i] = xp / pt;
            if(((i+1)&511)==0)
            {
                xp /= pt;
                pt = 1;
                pt.setPrecision(x.length());
            }
//            std::cout << "[DEBUG] summand["<<i<<"] = " << summands[i] << "  (expo=" << summands[i].expo() << ")" << std::endl;
            if(summands[i].expo() <= minexpo)
            {
                break;
            }
        }
//        std::cout << "[DEBUG] collect " << (i+1) << " summands" << std::endl;
        for(i=i-1; i>=0; i--)
        {
            summands[i] -= summands[i+1];
        }
        *res -= summands[0];
        res->setPrecision(x.length());
        delete summands;
        return *res;
    }

    LMath::LNumber& cos(LMath::LNumber& x)
    {
        LMath::LNumber *res = new LMath::LNumber(x);
        if(isnan(x))
        {
            return *res;
        }
        *res = 1.0;
        res->setPrecision(x.length());
        if(LMath::is0(x))
        {
            return *res;
        }
        LMath::LNumber pi = LMath::PI(x.length());
        LMath::LNumber xr = x / pi;
        int xre = xr.expo();
        unsigned int xrl = xr.length();
        int off = (int)std::min(4u,xrl/10u);
        if(xre-off>=(int)xr.length())
        {
            res->setnan();
            return *res;
        }
        if(xre>0)
        {
            if((xr.num()[xre]&1)==1)
            {
                res->negate();
                xr.negate();
            }
        }
        LMath::LNumber xm = xr.fract()*pi;
        if(LMath::is0(xm))
        {
            //res set to 1.0 or -1.0
            return *res;
        }
        int minexpo = xm.expo() - (int)xm.length()-2;
        if(xm.expo()<=(int)xm.length()+2+LMath::expo_zero)
        {
            minexpo = LMath::expo_zero;
        }
//        std::cout << "[DENUG] minexpo = " << minexpo << std::endl;
        unsigned int ilen = 543142u/20u; // 5068560;
        LMath::LNumber* summands = new LMath::LNumber[ilen];
//        std::cout << "[DEBUG] allocation successful" << std::endl;
        int i=0;
        LMath::LNumber xp(1.0,x.length()+2u);
        LMath::LNumber pt(1.0,x.length()+2u);
        long long int lli = -1ll;
        xm *= xm;
        for(i=0; i<(int)ilen; i++)
        {
            lli += 2ll;
            xp *= xm;
            pt *= lli*(lli+1ll);
            summands[i] = xp / pt;
            if(((i+1)&511)==0)
            {
                xp /= pt;
                pt = 1;
                pt.setPrecision(x.length());
            }
//            std::cout << "[DEBUG] summand["<<i<<"] = " << summands[i] << "  (expo=" << summands[i].expo() << ")" << std::endl;
            if(summands[i].expo() <= minexpo)
            {
                break;
            }
        }
//        std::cout << "[DEBUG] collect " << (i+1) << " summands" << std::endl;
        for(i=i-1; i>=0; i--)
        {
            summands[i] -= summands[i+1];
        }
        *res -= summands[0];
        res->setPrecision(x.length());
        delete summands;
        return *res;
    }

    LMath::LNumber& tan(LMath::LNumber& x)
    {
        return sin(x)/cos(x);
    }

    LMath::LNumber& csc(LMath::LNumber& x)
    {
        return 1.0/sin(x);
    }

    LMath::LNumber& sec(LMath::LNumber& x)
    {
        return 1.0/cos(x);
    }

    LMath::LNumber& cot(LMath::LNumber& x)
    {
        return cos(x)/sin(x);
    }



    LMath::LNumber& asin(LMath::LNumber& x)
    {
        LMath::LNumber *res = new LMath::LNumber(x);
        if(isnan(x) || LMath::is0(x))
        {
            return *res;
        }
        LMath::LNumber one(1.0,1);
        if(abs(x)>one)
        {
            res->setnan();
            return *res;
        }
        LMath::LNumber pi(LMath::PI(x.length()));
        if(abs(x)==one)
        {
            *res = pi >> 1;
            if(!x.sign())
            {
                res->negate();
            }
            return *res;
        }
        //first guess
        LMath::LNumber x2(1.0-abs(x));
        LMath::LNumber summands[10];
        summands[0] = 1.0;
        summands[1] = 1*summands[0]*x2/6;
        summands[2] = 9*summands[1]*x2/20;
        summands[3] = 25*summands[2]*x2/42;
        summands[4] = 49*summands[3]*x2/72;
        summands[5] = 81*summands[4]*x2/110;
        summands[6] = 121*summands[5]*x2/156;
        summands[7] = 169*summands[6]*x2/210;
        summands[8] = 225*summands[7]*x2/272;
        summands[9] = 289*summands[8]*x2/342;
        summands[8] += summands[9];
        summands[7] += summands[8];
        summands[6] += summands[7];
        summands[5] += summands[6];
        summands[4] += summands[5];
        summands[3] += summands[4];
        summands[2] += summands[3];
        summands[1] += summands[2];
        summands[0] += summands[1];
        summands[0] *= sqrt(x2<<1);
        *res = (pi>>1) - summands[0];
        if(!x.sign())
        {
            res->negate();
        }
        LMath::LNumber xt(x);
        xt.setPrecision(x.length()+2u);
        res->setPrecision(x.length()+2u);
        int nmax = 1 + (int)(std::log(31.0*x.length())/std::log(2.0)+0.5);
        for(int i=0; i<nmax; i++)
        {
            *res += (xt-sin(*res))/cos(*res);
        }
        res->setPrecision(x.length());
        return *res;
    }

    LMath::LNumber& acos(LMath::LNumber& x)
    {
        LMath::LNumber *res = new LMath::LNumber(x);
        if(isnan(x))
        {
            return *res;
        }
        LMath::LNumber pi(LMath::PI(x.length()));
        if(LMath::is0(x))
        {
            *res = pi >> 1;
            return *res;
        }
        LMath::LNumber one(1.0,1);
        if(abs(x)>one)
        {
            res->setnan();
            return *res;
        }
        if(abs(x)==one)
        {
            *res = pi;
            if(x.sign())
            {
                *res = 0.0;
                res->setPrecision(x.length());
            }
            return *res;
        }
        //first guess
        LMath::LNumber x2(1.0-abs(x));
        LMath::LNumber summands[10];
        summands[0] = 1.0;
        summands[1] = 1*summands[0]*x2/6;
        summands[2] = 9*summands[1]*x2/20;
        summands[3] = 25*summands[2]*x2/42;
        summands[4] = 49*summands[3]*x2/72;
        summands[5] = 81*summands[4]*x2/110;
        summands[6] = 121*summands[5]*x2/156;
        summands[7] = 169*summands[6]*x2/210;
        summands[8] = 225*summands[7]*x2/272;
        summands[9] = 289*summands[8]*x2/342;
        summands[8] += summands[9];
        summands[7] += summands[8];
        summands[6] += summands[7];
        summands[5] += summands[6];
        summands[4] += summands[5];
        summands[3] += summands[4];
        summands[2] += summands[3];
        summands[1] += summands[2];
        summands[0] += summands[1];
        summands[0] *= sqrt(x2<<1);
        *res = summands[0];
        if(!x.sign())
        {
            *res = pi - *res;
        }
        //refine
        LMath::LNumber xt(x);
        xt.setPrecision(x.length()+2u);
        res->setPrecision(x.length()+2u);
        int nmax = 1 + (int)(std::log(31.0*x.length())/std::log(2.0)+0.5);
        for(int i=0; i<nmax; i++)
        {
            *res += (cos(*res)-xt)/abs(sin(*res));
        }
        res->setPrecision(x.length());
        return *res;
    }

    LMath::LNumber& atan(LMath::LNumber& x)
    {
        LMath::LNumber *res = new LMath::LNumber(x);
        if(isnan(x) || LMath::is0(x))
        {
            return *res;
        }
        LMath::LNumber pi(LMath::PI(x.length()));
        LMath::LNumber one(1.0,1);
        if(abs(x)==one)
        {
            *res = pi >> 2;
            if(!x.sign())
            {
                res->negate();
            }
            return *res;
        }
        if(abs(x)>one)
        {
            *res = 1.0/x;
        }
        //first guess
        LMath::LNumber x2(*res*(*res));
        LMath::LNumber summands[10];
        summands[0] = *res;
        summands[1] = 0.3333333333333333*summands[0]*x2;
        summands[2] = 0.6000000000000000*summands[1]*x2;
        summands[3] = 0.7142857142857142*summands[2]*x2;
        summands[4] = 0.7777777777777778*summands[3]*x2;
        summands[5] = 0.9090909090909091*summands[4]*x2;
        summands[6] = 0.8461538461538463*summands[5]*x2;
        summands[7] = 0.8666666666666667*summands[6]*x2;
        summands[8] = 0.8823529411764706*summands[7]*x2;
        summands[9] = 0.8947368421052632*summands[8]*x2;
        summands[8] -= summands[9];
        summands[7] -= summands[8];
        summands[6] -= summands[7];
        summands[5] -= summands[6];
        summands[4] -= summands[5];
        summands[3] -= summands[4];
        summands[2] -= summands[3];
        summands[1] -= summands[2];
        summands[0] -= summands[1];
        *res = summands[0];
        if(abs(x)>one)
        {
            *res = (pi>>1) - *res;
        }
        if(!x.sign())
        {
            res->negate();
        }
        //refine
        LMath::LNumber xt(x);
        LMath::LNumber tt(1.0,x.length()+2);
        xt.setPrecision(x.length()+2u);
        res->setPrecision(x.length()+2u);
        int nmax = 1 + (int)(std::log(31.0*x.length())/std::log(2.0)+0.5);
        for(int i=0; i<nmax; i++)
        {
            tt = tan(*res);
            *res += (xt-tt)/(tt*tt+1.0);
        }
        res->setPrecision(x.length());
        return *res;
    }

    LMath::LNumber& atan2(LMath::LNumber& y, LMath::LNumber& x) {
        unsigned int p = max(x.length(),y.length());
        LMath::LNumber* res = new LMath::LNumber();
        if(isnan(x) || isnan(y) || (is0(x) && is0(y)) || (isinf(x) && isinf(y))) {
            res->setnan();
            return *res;
        }
        if(isinf(x) || is0(y)) {
            if(!x.sign()) {
                *res = LMath::PI(p);
            }
            return *res;
        }
        if(isinf(y) || is0(x)) {
            *res = LMath::PI(p) >> 1; //division by 2
            res->setSign(y.sign());
            return *res;
        }

        *res = atan(y/x);
        if(!x.sign()) {
            bool sav_pos = res->sign();
            res->setSign(true);
            *res += LMath::PI(p);
            res->setSign(sav_pos);
        }
        return *res;
    }

    LMath::LNumber& acsc(LMath::LNumber& x)
    {
        return acos(1.0/x);
    }

    LMath::LNumber& asec(LMath::LNumber& x)
    {
        return asin(1.0/x);
    }

    LMath::LNumber& acot(LMath::LNumber& x)
    {
        return atan(1.0/x);
    }



    LMath::LNumber& sinh(LMath::LNumber& x)
    {
        LMath::LNumber *res = new LMath::LNumber(x);
        if(isnan(x) || isinf(x) || LMath::is0(x))
        {
            return *res;
        }
        *res = exp(abs(x));
        *res = (-1.0/(*res) + *res) >> 1;
        if(!x.sign())
        {
            res->negate();
        }
        return *res;
    }

    LMath::LNumber& cosh(LMath::LNumber& x)
    {
        LMath::LNumber *res = new LMath::LNumber(abs(x));
        if(isnan(x) || isinf(x))
        {
            return *res;
        }
        if(LMath::is0(x))
        {
            *res = 1.0;
            res->setPrecision(x.length());
            return *res;
        }
        *res = exp(*res);
        *res = (1.0/(*res) + *res) >> 1;
        return *res;
    }

    LMath::LNumber& tanh(LMath::LNumber& x)
    {
        LMath::LNumber *res = new LMath::LNumber(x);
        if(isnan(x) || isinf(x) || LMath::is0(x))
        {
            return *res;
        }
        *res = exp(abs(x));
        LMath::LNumber inv = (1.0/ *res);
        *res = (*res - inv) / (*res + inv);
        if(!x.sign())
        {
            res->negate();
        }
        return *res;
    }

    LMath::LNumber& csch(LMath::LNumber& x)
    {
        return 1.0/sinh(x);
    }

    LMath::LNumber& sech(LMath::LNumber& x)
    {
        return 1.0/cosh(x);
    }

    LMath::LNumber& coth(LMath::LNumber& x)
    {
        LMath::LNumber *res = new LMath::LNumber(x);
        if(isnan(x) || isinf(x) || LMath::is0(x))
        {
            return *res;
        }
        *res = exp(abs(x));
        LMath::LNumber inv = (1.0/ *res);
        *res = (*res + inv) / (*res - inv);
        if(!x.sign())
        {
            res->negate();
        }
        return *res;
    }



    LMath::LNumber& arsinh(LMath::LNumber& x)
    {
        LMath::LNumber *res = new LMath::LNumber(x);
        if(isnan(x) || isinf(x) || LMath::is0(x))
        {
            return *res;
        }
        LMath::LNumber one(1.0,x.length());
        *res = log(hypot(x,one)+abs(x));
        if(!x.sign())
        {
            res->negate();
        }
        return *res;
    }

    LMath::LNumber& arcosh(LMath::LNumber& x)
    {
        LMath::LNumber *res = new LMath::LNumber(x);
        if(isnan(x))
        {
            return *res;
        }
        LMath::LNumber one(1.0,x.length());
        if(x < one)
        {
            res->setnan();
            return *res;
        }
        if(isinf(x))
        {
            return *res;
        }
        if(x == one)
        {
            res->set0();
            return *res;
        }
        one /= x;
        one = 1.0+sqrt(1.0-(one*one));
        *res = log(x*one);
        return *res;
    }

    LMath::LNumber& artanh(LMath::LNumber& x)
    {
        LMath::LNumber *res = new LMath::LNumber(x);
        if(isnan(x) || LMath::is0(x))
        {
            return *res;
        }
        LMath::LNumber one(1.0, x.length());
        if(abs(x) > one)
        {
            res->setnan();
            return *res;
        }
        if(abs(x)==one)
        {
            res->setinf(); //sign is preserved by setting res=x at the beginning
            return *res;
        }
        *res = log((one+x)/(one-x)) >> 1;
        return *res;
    }

    LMath::LNumber& arcsch(LMath::LNumber& x)
    {
        return arsinh(1.0/x);
    }

    LMath::LNumber& arsech(LMath::LNumber& x)
    {
        return arcosh(1.0/x);
    }

    LMath::LNumber& arcoth(LMath::LNumber& x)
    {
        return artanh(1.0/x);
    }
}

namespace LMath {

    LComplex& unitCplxFromAngle(LNumber& x) {
        LComplex *res = new LComplex(std::cos(x),std::sin(x));
        return *res;
    }

}

namespace std { // Complex Numbers

    LMath::LNumber& sqmag(LMath::LComplex& z) {
        return (z.real()*z.real() + z.imag()*z.imag());
    }

    LMath::LNumber& arg(LMath::LComplex& z) {
        return atan2(z.imag(), z.real());
    }

    LMath::LComplex& sqrt(LMath::LComplex& z) {
        unsigned int p = z.real().length();
        LMath::LComplex* res = nullptr;
        if(isinf(z.real()) || isinf(z.imag())) {
            res = new LMath::LComplex(z);
        }
        if(isnan(z.real()) || isnan(z.imag())) {
            res = new LMath::LComplex(0,0,p);
            res->setnan();
        }
        if(res) {
            return *res;
        }
        bool r0 = LMath::is0(z.real());
        bool i0 = LMath::is0(z.imag());
        //root of 0 is 0
        if(r0 && i0) {
            res = new LMath::LComplex(0,0,p);
            return *res;
        }

        LMath::LNumber zm(sqrt(abs(z)));
        //pure real or imaginary numbers
        if(r0) {
            LMath::LNumber rt2(0.5,p);
            zm *= sqrt(rt2);
            res = new LMath::LComplex(zm,z.imag().sign()?zm:-zm);
            return *res;
        }
        if(i0) {
            LMath::LNumber z0(0,p);
            res = new LMath::LComplex(z0,z.real().sign()?zm:-zm);
            return *res;
        }

        //both real and imaginary part are nonzero
        LMath::LNumber delta(arg(z));
        delta /= 2;
        res = new LMath::LComplex(zm,zm);
        res->real() *= cos(delta);
        res->imag() *= sin(delta);
        return *res;
    }

    LMath::LComplex& cbrt(LMath::LComplex& z) {
        unsigned int p = z.length();
        LMath::LComplex* res = nullptr;
        if(isinf(z.real()) || isinf(z.imag())) {
            res = new LMath::LComplex(z);
        }
        if(isnan(z.real()) || isnan(z.imag())) {
            res = new LMath::LComplex(0,0,p);
            res->setnan();
        }
        if(res) {
            return *res;
        }
        bool r0 = LMath::is0(z.real());
        bool i0 = LMath::is0(z.imag());
        //root of 0 is 0
        if(r0 && i0) {
            res = new LMath::LComplex(0,0,p);
            return *res;
        }

        LMath::LNumber zm(cbrt(abs(z)));
        LMath::LNumber rt30(3.0,p);
        LMath::LNumber rt15(1.5,p);
        //pure real or imaginary numbers
        if(r0) {
            res = new LMath::LComplex(zm/sqrt(rt15),(z.imag().sign()?zm:-zm)/sqrt(rt30));
            return *res;
        }
        if(i0) {
            LMath::LNumber one(1,p);
            res = new LMath::LComplex(zm/(z.real().sign()?one:sqrt(rt30)),(z.real().sign()?zm:-zm)/rt15);
            return *res;
        }

        //both real and imaginary part are nonzero
        LMath::LNumber delta(arg(z));
        delta /= 3;
        res = new LMath::LComplex(zm,zm);
        res->real() *= cos(delta);
        res->imag() *= sin(delta);
        return *res;
    }

    LMath::LComplex& exp(LMath::LComplex& z) {
        LMath::LComplex* res = new LMath::LComplex(LMath::unitCplxFromAngle(z.imag()));
        *res *= exp(z.real());
        return *res;
    }

    LMath::LComplex& log(LMath::LComplex& z) {
        LMath::LComplex* res = new LMath::LComplex(log(abs(z)), arg(z));
        return *res;
    }

    LMath::LComplex& pow(LMath::LComplex& z, int e)
    {
        int ae = std::abs(e);
        LMath::LComplex *res = new LMath::LComplex(1,0,max(z.real().length(),z.imag().length()));
        if(std::isnan(z))
        {
            res->setnan();
            return *res;
        }
        if(is0(z))
        {
            if(e<=0)
            {
                res->setnan();
            }
            else
            {
                res->set0();
            }
            return *res;
        }
        if(isinf(z))
        {
            if(e==0)
            {
                res->setnan();
            }
            else
            if(e<0)
            {
                res->set0();
            }
            else
            {
                res->setinf();
            }
            return *res;
        }
        if(e==0)
        {
            return *res;
        }
        LMath::LComplex p(z);
        while(ae>0)
        {
            if((ae&1)==1)
            {
                *res *= p;
            }
            p *= p;
            ae >>= 1;
        }
        if(e<0)
        {
            LMath::LNumber one(1,3);
            *res = one / *res;
        }
        return *res;
    }

    LMath::LComplex& pow(LMath::LComplex& z, long long int e)
    {
        long long int ae = std::abs(e);
        LMath::LComplex *res = new LMath::LComplex(1,0,std::max(z.real().length(),z.imag().length()));
        if(std::isnan(z))
        {
            res->setnan();
            return *res;
        }
        if(is0(z))
        {
            if(e<=0ll)
            {
                res->setnan();
            }
            else
            {
                res->set0();
            }
            return *res;
        }
        if(isinf(z))
        {
            if(e==0ll)
            {
                res->setnan();
            }
            else
            if(e<0ll)
            {
                res->set0();
            }
            else
            {
                res->setinf();
            }
            return *res;
        }
        if(e==0ll)
        {
            return *res;
        }
        LMath::LComplex p(z);
        while(ae>0ll)
        {
            if((ae&1ll)==1ll)
            {
                *res *= p;
            }
            p *= p;
            ae >>= 1;
        }
        if(e<0ll)
        {
            LMath::LNumber one(1,3);
            *res = one / *res;
        }
        return *res;
    }

    LMath::LComplex& pow(LMath::LComplex& z, LMath::LNumber& e)
    {
        return exp(log(z)*e);
    }

    LMath::LComplex& pow(LMath::LComplex& z, LMath::LComplex& e)
    {
        return exp(log(z)*e);
    }

    LMath::LComplex& sin(LMath::LComplex& z)
    {
        LMath::LNumber si(sin(z.real()));
        LMath::LNumber sh(sinh(z.imag()));
        LMath::LNumber co(cos(z.real()));
        LMath::LNumber ch(cosh(z.imag()));
        LMath::LComplex* res = new LMath::LComplex(si*ch,co*sh);
        return *res;
    }

    LMath::LComplex& cos(LMath::LComplex& z)
    {
        LMath::LNumber si(sin(z.real()).negate());
        LMath::LNumber sh(sinh(z.imag()));
        LMath::LNumber co(cos(z.real()));
        LMath::LNumber ch(cosh(z.imag()));
        LMath::LComplex* res = new LMath::LComplex(co*ch,si*sh);
        return *res;
    }

    LMath::LComplex& tan(LMath::LComplex& z)
    {
        LMath::LComplex i(0,1,1);
        LMath::LComplex* res = new LMath::LComplex(tanh(z*i));
        *res = -i;
        return *res;
    }

    LMath::LComplex& asin(LMath::LComplex& z)
    {
        unsigned int prec = max(z.real().length(),z.imag().length());
        LMath::LComplex one(1,0,1);
        LMath::LComplex i(0,1,1);
        LMath::LComplex *res = new LMath::LComplex(z);
        res->set0();
        LMath::LNumber x(abs(z.real()));
        if(is0(z.imag()) && x>=one.real()) {
            res->real() += LMath::PI(prec);
            res->imag() += log(sqrt(x*x-one.real())+x);
            if(!z.imag().sign()) {
                res->negate();
            }
        } else {
            *res += log(sqrt(one-z*z)+z*i)*i;
            res->negate();
        }
        return *res;
    }

    LMath::LComplex& acos(LMath::LComplex& z)
    {
        unsigned int prec = max(z.real().length(),z.imag().length());
        LMath::LComplex one(1,0,1);
        LMath::LComplex i(0,1,1);
        LMath::LComplex *res = new LMath::LComplex(z);
        res->set0();
        LMath::LNumber x(abs(z.real()));
        if(is0(z.imag()) && x>=one.real()) {
            if(!z.real().sign()) {
                res->real() += LMath::PI(prec);
            }
            res->imag() += log(sqrt(x*x-one.real())+x);
            if(z.imag().sign()) {
                res->negate();
            }
        } else {
            *res += log(sqrt(one-z*z)+z*i)*i;
            res->real() += LMath::PI(prec)>>1;
        }
        return *res;
    }

    LMath::LComplex& atan(LMath::LComplex& z)
    {
        unsigned int prec = max(z.real().length(),z.imag().length());
        LMath::LNumber one(1,1);
        LMath::LComplex i(0,1,1);
        LMath::LComplex *res = new LMath::LComplex(z);
        res->set0();
        LMath::LNumber y(abs(z.imag()));
        if(is0(z.real()) && y>=one) {
            if(y==i.imag()) {
                res->setnan();
            } else {
                res->real() += LMath::PI(prec)>>1;
                res->imag() += log((z.imag()+one)/(z.imag()-one))>>1;
                if(!z.real().sign()) {
                    res->real().negate();
                }
            }
        } else {
            LMath::LComplex tmp(log((i+z)/(i-z))*i);
            res->real() += tmp.real()>>1;
            res->imag() += tmp.imag()>>1;
        }
        return *res;
    }

    LMath::LComplex& acsc(LMath::LComplex& z)
    {
        LMath::LComplex one(1,0,1);
        return asin(one/z);
    }

    LMath::LComplex& asec(LMath::LComplex& z)
    {
        LMath::LComplex one(1,0,1);
        return acos(one/z);
    }

    LMath::LComplex& acot(LMath::LComplex& z)
    {
        LMath::LComplex one(1,0,1);
        return atan(one/z);
    }

    LMath::LComplex& sinh(LMath::LComplex& z)
    {
        LMath::LNumber one(1,1);
        LMath::LComplex* res = new LMath::LComplex(exp(z));
        *res -= one/(*res);
        one = one>>1;
        res->real() *= one;
        res->imag() *= one;
        return *res;
    }

    LMath::LComplex& cosh(LMath::LComplex& z)
    {
        LMath::LNumber one(1,1);
        LMath::LComplex* res = new LMath::LComplex(exp(z));
        *res += one/(*res);
        one = one>>1;
        res->real() *= one;
        res->imag() *= one;
        return *res;
    }

    LMath::LComplex& tanh(LMath::LComplex& z)
    {
        LMath::LNumber one(1,1);
        LMath::LComplex i(0,1,1);
        LMath::LComplex e(exp(z));
        LMath::LComplex ne(one/e);
        LMath::LComplex* res = new LMath::LComplex(e);
        *res -= ne;
        *res /= e+ne;
        return *res;
    }

    LMath::LComplex& csch(LMath::LComplex& z)
    {
        LMath::LNumber one(1,1);
        LMath::LComplex* res = new LMath::LComplex(exp(z));
        *res -= one/(*res);
        *res = (one<<1)/(*res);
        return *res;
    }

    LMath::LComplex& sech(LMath::LComplex& z)
    {
        LMath::LNumber one(1,1);
        LMath::LComplex* res = new LMath::LComplex(exp(z));
        *res += one/(*res);
        *res = (one<<1)/(*res);
        return *res;
    }

    LMath::LComplex& coth(LMath::LComplex& z)
    {
        LMath::LNumber one(1,1);
        LMath::LComplex i(0,1,1);
        LMath::LComplex e(exp(z));
        LMath::LComplex ne(one/e);
        LMath::LComplex* res = new LMath::LComplex(e);
        *res += ne;
        *res /= e-ne;
        return *res;
    }

    LMath::LComplex& arsinh(LMath::LComplex& z)
    {
        unsigned int prec = max(z.real().length(),z.imag().length());
        LMath::LNumber one(1,1);
        LMath::LComplex *res = new LMath::LComplex(z);
        res->set0();
        LMath::LNumber y(abs(z.imag()));
        if(is0(z.real()) && y>=one) {
            res->real() += log(sqrt(y*y-one)+y);
            res->imag() += LMath::PI(prec);
            if(!z.real().sign()) {
                res->negate();
            }
        } else {
            *res += log(sqrt(z*z+one)+z);
        }
        return *res;
    }

    LMath::LComplex& arcosh(LMath::LComplex& z)
    {
        unsigned int prec = max(z.real().length(),z.imag().length());
        LMath::LNumber one(1,1);
        LMath::LComplex *res = new LMath::LComplex(z);
        res->set0();
        LMath::LNumber x(abs(z.real()));
        if(is0(z.imag()) && z.real()<=one) {
            if(z.real()>one.copy().negate()) {
                LMath::LComplex tmp(z.real(),sqrt(one-x*x));
                *res = log(tmp);
                if(!z.imag().sign()) {
                    res->negate();
                }
            } else {
                res->real() += log(sqrt(x*x-one)+x);
                res->imag() += LMath::PI(prec);
                if(!z.imag().sign()) {
                    res->imag().negate();
                }
            }
        } else {
            LMath::LComplex r(sqrt(z*z-one));
            if(!z.real().sign()) {
                r.negate();
            }
            *res += log(z+r);
        }
        return *res;
    }

    LMath::LComplex& artanh(LMath::LComplex& z)
    {
        unsigned int prec = max(z.real().length(),z.imag().length());
        LMath::LNumber one(1,1);
        LMath::LNumber x(abs(z.real()));
        LMath::LComplex* res = new LMath::LComplex(z);
        res->set0();
        if(is0(z.imag()) && x>=one) {
            if(x==one) {
                res->setnan();
            } else {
                res->real() += log((z.real()+one)/(z.imag()-one))>>1;
                res->imag() += LMath::PI(prec)>>1;
                if(!z.imag().sign()) {
                    res->imag().negate();
                }
            }
        } else {
            LMath::LComplex c_one(1,0,1);
            *res += log((c_one+z)/(c_one-z));
//            LMath::LNumber half(c_one.real()>>1);
//            res->real() *= half;
//            res->imag() *= half;
            res->real() >>= 1;
            res->imag() >>= 1;
        }
        return *res;
    }

    LMath::LComplex& arcsch(LMath::LComplex& z)
    {
        LMath::LComplex one(1,0,1);
        return arsinh(one/z);
    }

    LMath::LComplex& arsech(LMath::LComplex& z)
    {
        LMath::LComplex one(1,0,1);
        return arcosh(one/z);
    }

    LMath::LComplex& arcoth(LMath::LComplex& z)
    {
        LMath::LComplex one(1,0,1);
        return artanh(one/z);
    }

}