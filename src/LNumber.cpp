// Large Numbers
// MIT License (C) 2026 - , Enrico P. Metzner

#include <algorithm>
#include <complex>
#include <iostream>
#include <string>

#include <LargeNumbers/LNumber.h>
#include <LargeNumbers/LMaths.h>

namespace LMath { // Real Numbers

    unsigned int LNUMBER_WORKING_PRECISION = 3;

    void setLNumberWorkingPrecision(unsigned int wp)
    {
        //as for now, cap the precision to 10^6 digits (1digit = 31bits)
        LNUMBER_WORKING_PRECISION = std::min(std::max(3u,wp),1000000u);
    }

    void printPrecision() {
        std::cout << "Working precision: " << LNUMBER_WORKING_PRECISION << std::endl;
    }



    // ******************************************
    // **** constructor/deconstructpr ***********
    // ******************************************

    LNumber::LNumber()
    {
        m_pos = true;
        m_expo = expo_zero;
        m_length = LNUMBER_WORKING_PRECISION;
        m_num = new unsigned int[m_length];
        m_num[0] = 0;
    }

    LNumber::~LNumber()
    {
        delete this->m_num;
    }

    LNumber::LNumber(int ivalue)
    {
        this->m_pos = true;
        this->m_expo = 0;
        this->m_length = std::max(LNUMBER_WORKING_PRECISION,1u);
        this->m_num = new unsigned int[this->m_length];
        *this = ivalue;
    }

    LNumber::LNumber(int ivalue, unsigned int prec)
    {
        this->m_pos = true;
        this->m_expo = 0;
        this->m_length = std::max(prec,1u);
        this->m_num = new unsigned int[this->m_length];
        *this = ivalue;
    }

    LNumber::LNumber(long long int lvalue)
    {
        this->m_pos = true;
        this->m_expo = 0;
        this->m_length = std::max(LNUMBER_WORKING_PRECISION,3u);
        this->m_num = new unsigned int[this->m_length];
        *this = lvalue;
    }

    LNumber::LNumber(long long int lvalue, unsigned int prec)
    {
        this->m_pos = true;
        this->m_expo = 0;
        this->m_length = std::max(prec,3u);
        this->m_num = new unsigned int[this->m_length];
        *this = lvalue;
    }

    LNumber::LNumber(float fvalue)
    {
        this->m_pos = true;
        this->m_expo = 0;
        this->m_length = std::max(LNUMBER_WORKING_PRECISION,2u);
        this->m_num = new unsigned int[this->m_length];
        *this = fvalue;
    }

    LNumber::LNumber(float fvalue, unsigned int prec)
    {
        this->m_pos = true;
        this->m_expo = 0;
        this->m_length = std::max(prec,2u);
        this->m_num = new unsigned int[this->m_length];
        *this = fvalue;
    }

    LNumber::LNumber(double dvalue)
    {
        this->m_pos = true;
        this->m_expo = 0;
        this->m_length = std::max(LNUMBER_WORKING_PRECISION,3u);
        this->m_num = new unsigned int[this->m_length];
        *this = dvalue;
    }

    LNumber::LNumber(double dvalue, unsigned int prec)
    {
        this->m_pos = true;
        this->m_expo = 0;
        this->m_length = std::max(prec,3u);
        this->m_num = new unsigned int[this->m_length];
        *this = dvalue;
    }

    LNumber::LNumber(const char *c)
    {
        this->m_pos = true;
        this->m_expo = expo_zero;
        this->m_length = LNUMBER_WORKING_PRECISION;
        this->m_num = new unsigned int[this->m_length];
        for(unsigned int i=0; i<this->m_length; i++)
            this->m_num[i] = 0;
        this->parse(c);//.setPrecision(LNUMBER_WORKING_PRECISION);
    }

    LNumber::LNumber(bool sign, int exponent, unsigned int arraylength, unsigned int *array)
    {
        this->m_pos = sign;
        this->m_expo = exponent;
        this->m_length = arraylength;
        this->m_num = new unsigned int[this->m_length];
        for(unsigned int i=0; i<this->m_length; i++)
        {
            this->m_num[i] = array[i];
        }
    }

    LNumber::LNumber(LNumber& other)
    {
        this->m_pos = other.m_pos;
        this->m_expo = other.m_expo;
        this->m_length = other.m_length;
        this->m_num = new unsigned int[this->m_length];
        for(unsigned int i=0; i<this->m_length; i++)
            this->m_num[i] = other.m_num[i];
    }




    // ******************************************
    // **** initializers ************************
    // ******************************************

    LNumber& LNumber::operator=(int ivalue)
    {
        this->m_pos = (ivalue>=0);
        this->m_expo = ivalue==0 ? expo_zero : 0;
        for(unsigned int i=0; i<this->m_length; i++)
            this->m_num[i] = i==0 ? (unsigned int) std::abs(ivalue) : 0u;
        return *this;
    }

    LNumber& LNumber::operator=(long long int lvalue)
    {
        this->m_pos = (lvalue>=0ll);
        if(this->m_length < 3 && lvalue!=0ll)
        {
            delete this->m_num;
            this->m_length = 3u;
            this->m_num = new unsigned int[3u];
        }
        for(unsigned int i=0; i<this->m_length; i++)
            this->m_num[i] = 0u;
        if(lvalue==0ll)
        {
            this->m_expo = expo_zero;
            return *this;
        }
        long long int lv = lvalue < 0ll ? -lvalue : lvalue;
        if(lv >= 0x4000000000000000ll)
        {
            this->m_expo = 2;
            this->m_num[0] = (unsigned int)((lv>>62) & 0x000000007fffffffll);
            this->m_num[1] = (unsigned int)((lv>>31) & 0x000000007fffffffll);
            this->m_num[2] = (unsigned int)( lv      & 0x000000007fffffffll);
        }
        else
        if(lv >= 0x0000000080000000ll)
        {
            this->m_expo = 1;
            this->m_num[0] = (unsigned int)((lv>>31) & 0x000000007fffffffll);
            this->m_num[1] = (unsigned int)( lv      & 0x000000007fffffffll);
        }
        else
        {
            this->m_expo = 0;
            this->m_num[0] = (unsigned int)( lv      & 0x000000007fffffffll);
        }
        return *this;
    }

    LNumber& LNumber::operator=(float fvalue)
    {
        if(std::isnan(fvalue))
        {
            return *this;
        }
        if(fvalue==0.0f || fvalue==-0.0f)
        {
            this->m_pos = !std::signbit(fvalue);
            this->m_expo = expo_zero;
            for(unsigned int i=0; i<this->m_length; i++)
                this->m_num[i] = 0;
            return *this;
        }
        this->m_pos = (fvalue>0.0f);
        float fv = std::abs(fvalue);
        this->m_expo = 0;
        while(fv>=2147483648.0f)
        {
            fv /= 2147483648.0f;
            this->m_expo++;
        }
        while(fv<1.0f)
        {
            fv *= 2147483648.0f;
            this->m_expo--;
        }
        if(this->m_length<2)
        {
            delete this->m_num;
            this->m_length = 2u;
            this->m_num = new unsigned int[this->m_length];
        }
        for(unsigned int i=0; i<this->m_length; i++)
            this->m_num[i] = 0u;
        this->m_num[0] = (unsigned int) fv;
        fv -= (float)this->m_num[0];
        fv *= 2147483648.0f;
        this->m_num[1] = (unsigned int) fv;
        return *this;
    }

    LNumber& LNumber::operator=(double dvalue)
    {
        if(std::isnan(dvalue))
        {
            return *this;
        }
        if(dvalue==0.0 || dvalue==-0.0)
        {
            this->m_pos = !std::signbit(dvalue);
            this->m_expo = expo_zero;
            for(unsigned int i=0; i<this->m_length; i++)
                this->m_num[i] = 0;
            return *this;
        }
        this->m_pos = (dvalue>0.0);
        double dv = std::abs(dvalue);
        this->m_expo = 0;
        while(dv>=2147483648.0)
        {
            dv /= 2147483648.0;
            this->m_expo++;
        }
        while(dv<1.0)
        {
            dv *= 2147483648.0;
            this->m_expo--;
        }
        if(this->m_length<3)
        {
            delete this->m_num;
            this->m_length = 3;
            this->m_num = new unsigned int[this->m_length];
        }
        for(unsigned int i=0; i<this->m_length; i++)
            this->m_num[i] = 0;
        this->m_num[0] = (unsigned int) dv;
        dv -= this->m_num[0];
        dv *= 2147483648.0;
        this->m_num[1] = (unsigned int) dv;
        dv -= this->m_num[1];
        dv *= 2147483648.0;
        this->m_num[2] = (unsigned int) dv;
        return *this;
    }

    LNumber& LNumber::operator=(LNumber& other)
    {
        if(&other != this)
        {
            this->m_pos = other.m_pos;
            this->m_expo = other.m_expo;
            if(this->m_length != other.m_length)
            {
                delete this->m_num;
                this->m_length = other.m_length;
                this->m_num = new unsigned int[this->m_length];
            }
            for(unsigned int i=0; i<this->m_length; i++)
                this->m_num[i] = other.m_num[i];
        }
        return *this;
    }

    LNumber& LNumber::parse(const char *c)
    {
        unsigned int wp = this->m_length;
        int clen = 0, lsp = -1, tsp = 0;
        while(c[clen]>0) {
            tsp++;
            if(c[clen]!=' ')
            {
                tsp = 0;
                if(lsp<0) lsp = clen;
            }
            clen++;
        }
//        std::clog << "[DEBUG] parse(" << c << ")" << std::endl;
//        std::clog << "[DEBUG]   -> clen=" << clen << "  spaces: leading=" << lsp << "  trailing=" << tsp << std::endl;
        if(c[lsp]=='-')
        {
            this->m_pos = false;
            lsp++;
        }
        if(clen-tsp-lsp>=3)
        {
            if((c[lsp]=='n'||c[lsp]=='N') && (c[lsp+1]=='a'||c[lsp+1]=='A') && (c[lsp+2]=='n'||c[lsp+2]=='N'))
            {
                this->setnan();
                return *this;
            }
            if((c[lsp]=='i'||c[lsp]=='I') && (c[lsp+1]=='n'||c[lsp+1]=='N') && (c[lsp+2]=='f'||c[lsp+2]=='F'))
            {
                this->setinf();
                return *this;
            }
        }
        int cpos = -1, epos = -1;
        for(int i=lsp; i<clen-tsp; i++)
        {
            if(c[i]=='.')
            {
                if(cpos<0)
                {
                    cpos = i;
                }
                else
                {
                    std::cerr << "Invalid number format: found second comma/dot." << std::endl;
                    this->setnan();
                    return *this;
                }
                continue;
            }
            if(c[i]=='e' || c[i]=='E')
            {
                if(epos<0)
                {
                    epos = i;
                }
                else
                {
                    std::cerr << "Invalid number format: found second order of magnitude identifier e/E." << std::endl;
                    this->setnan();
                    return *this;
                }
                continue;
            }
            if(i-epos!=1 && (c[i]<'0' || c[i]>'9'))
            {
                std::cerr << "Invalid number format." << std::endl;
                this->setnan();
                return *this;
            }
            if(i-epos==1 && (c[i]!='-' && c[i]!='+' && (c[i]<'0' || c[i]>'9')))
            {
                std::cerr << "Invalid number format. Exponent for magnitude of order has not valid integer format." << std::endl;
                this->setnan();
                return *this;
            }
        }
//        std::clog << "[DEBUG]   -> cpos=" << cpos << "  epos=" << epos << std::endl;
        int esign = 0;
        if(epos+1<clen-tsp)
        {
            if(c[epos+1]=='+' || c[epos+1]=='-')
            {
                esign = c[epos+1]=='-' ? -1 : c[epos+1]=='+' ? 1 : 0;
            }
        }
        if(epos+(esign==0?1:2)>=clen-tsp)
        {
            std::cerr << "Invalid number format. Exponent for magnitude of order has not valid integer format." << std::endl;
            this->setnan();
            return *this;
        }
        //read integer part:
        LNumber l_int(0.0,wp+2);
        int ti = 0, pw = 1;
        int intend = cpos>=0 ? cpos : epos>=0 ? epos : clen-tsp;
        for(int i=lsp; i<intend; i++)
        {
            ti = 10*ti + (int)(c[i]-'0');
            pw *= 10;
            if(pw==10000)
            {
//                std::clog << "[DEBUG]  l_int <- l_int * " << pw << " + " << ti << std::endl;
                l_int *= pw;
                l_int += ti;
                ti = 0;
                pw = 1;
            }
        }
        if(pw>1)
        {
//            std::cout << "[DEBUG]  l_int <- l_int * " << pw << " + " << ti << std::endl;
            l_int *= pw;
            l_int += ti;
        }
//        std::clog << "[DEBUG]   -> l_int=" << l_int << "  (" << (double)l_int << ")" << std::endl;
        //read floating part
        int fltend = epos>=0 ? epos : clen-tsp;
        int lzc = 0;
        for(int i=intend+1; i<fltend; i++)
        {
            if(c[i]!='0')
                break;
            lzc++;
        }
        fltend = std::min(fltend, intend+lzc+31+10*(int)wp);
//        std::clog << "[DEBUG]   -> leading zeros in floatpart: " << lzc << std::endl;
        if(fltend>intend+1+lzc)
        {
            LNumber den10(1.0,wp+2u);
            LNumber l_flt(0.0,wp+2u);
            ti = 0;
            pw = 1;
            for(int i=intend+1+lzc; i<fltend; i++)
            {
                ti = 10*ti + (int)(c[i]-'0');
                pw *= 10;
                if(pw==100000000)
                {
                    l_flt *= pw;
                    l_flt += ti;
                    den10 *= pw;
                    ti = 0;
                    pw = 1;
                }
            }
            if(pw>1)
            {
                l_flt *= pw;
                l_flt += ti;
                den10 *= pw;
            }
            LNumber mul10(10.0,wp+2);
            while(lzc>0)
            {
                if((lzc&1)==1)
                {
                    den10 *= mul10;
                }
                lzc >>= 1;
                mul10 *= mul10;
            }
            l_flt /= den10;
//            std::cout << "[DEBUG]   -> l_flt=" << l_flt << "  (" << (double)l_flt << ")" << std::endl;
            l_int += l_flt;
        }
        if(epos>0)
        {
            if(esign!=0)
            {
                epos++;
            }
            long long int tli = 0;
            for(int i=epos+1; i<clen-tsp; i++)
                tli = 10ll*tli + (int)(c[i]-'0');
//            std::clog << "[DEBUG]   -> order of magnitude (tli) = " << tli << std::endl;
            LNumber exp10(1.0,wp+2);
            LNumber mul10(10.0,wp+2);
            while(tli>0)
            {
                if((tli&1)==1)
                {
                    exp10 *= mul10;
                }
                mul10 *= mul10;
                tli >>= 1;
            }
//            l_int.debug(std::clog << "[DEBUG]   -> l_int = ") << std::endl;
//            exp10.debug(std::clog << "[DEBUG]   -> exp10 = ") << std::endl;
//            std::clog << "[DEBUG]   -> " << (esign<0 ? "divide by" : "multiply with") << " exp10=" << exp10.toShortString(5) << std::endl;
            exp10 = std::sqrt(exp10);
            if(esign==-1)
            {
                l_int /= exp10;
                l_int /= exp10;
            }
            else
            {
                l_int *= exp10;
                l_int *= exp10;
            }
        }
        this->m_expo = l_int.m_expo;
        for(unsigned int i=0; i<wp; i++)
        {
            this->m_num[i] = l_int.m_num[i];
        }
        return *this;
    }




    // ******************************************
    // **** auto casting ************************
    // ******************************************

    LNumber::operator int()
    {
        int res = 0;
        if(this->m_expo > 1)
        {
            res = 2147483647;
        }
        else
        if(this->m_expo < 0)
        {
            res = 0;
        }
        else
        {
            res = (int)this->m_num[0];
        }
        return res*(this->m_pos ? 1 : -1);
    }

    LNumber::operator long long int()
    {
        long long int res = 0L;
        switch(this->m_expo)
        {
            case 0:
                res = (long long int) this->m_num[0];
                if(!this->m_pos)
                    res = -res;
                break;
            case 1:
                res = (long long int) this->m_num[0];
                res <<= 31;
                res |= (long long int) this->m_num[1];
                if(!this->m_pos)
                    res = -res;
                break;
            case 2:
                if(this->m_num[0] > 1)
                {
                    res = this->m_pos ? 9223372036854775807L : -9223372036854775807L;
                }
                else
                {
                    res = (long long int) this->m_num[0];
                    res <<= 31;
                    res |= (long long int) this->m_num[1];
                    res <<= 31;
                    res |= (long long int) this->m_num[2];
                    if(!this->m_pos)
                        res = -res;
                }
                break;
            default:
                if(this->m_expo>0)
                {
                    res = this->m_pos ? 9223372036854775807L : -9223372036854775807L;
                }
                else
                {
                    res = 0;
                }
        }
        return res;
    }

    LNumber::operator float()
    {
        if(std::isnan(*this))
        {
            return std::numeric_limits<float>::quiet_NaN();
        }
        if(std::isinf(*this))
        {
            return (this->m_pos ? 1.0f : -1.0f)*std::numeric_limits<float>::infinity();
        }
        if(is0(*this))
        {
            return this->m_pos ? 0.0f : -0.0f;
        }
        if(std::abs(this->m_expo)>9) // 7 or 8 or 9
        {
            return this->m_expo<0 ? (this->m_pos ? 0.0f : -0.0f) : (this->m_pos ? 1.0f : -1.0f)*std::numeric_limits<float>::infinity();
        }
        float fres = (float)this->m_num[1] / 2147483648.0f + (float)this->m_num[0];
        int ce = this->m_expo;
        while(ce>0)
        {
            fres *= 2147483648.0f;
            ce--;
        }
        while(ce<0)
        {
            fres /= 2147483648.0f;
            ce++;
        }
        if(!this->m_pos)
            fres = -fres;
        return fres;
    }

    LNumber::operator double()
    {
        if(std::isnan(*this))
        {
            return std::numeric_limits<double>::quiet_NaN();
        }
        if(std::isinf(*this))
        {
            return (this->m_pos ? 1.0 : -1.0)*std::numeric_limits<double>::infinity();
        }
        if(is0(*this))
        {
            return this->m_pos ? 0.0 : -0.0;
        }
        if(std::abs(this->m_expo)>67) // 65 or 66 or 67
        {
            return this->m_expo<0 ? (this->m_pos ? 0.0 : -0.0) : (this->m_pos ? 1.0 : -1.0)*std::numeric_limits<double>::infinity();
        }
        double dres = ( this->m_num[2] / 2147483648.0 + this->m_num[1]) / 2147483648.0 + this->m_num[0];
        int ce = this->m_expo;
        while(ce>0)
        {
            dres *= 2147483648.0;
            ce--;
        }
        while(ce<0)
        {
            dres /= 2147483648.0;
            ce++;
        }
        if(!this->m_pos)
            dres = -dres;
        return dres;
    }

    /*
    LNumber::operator char *()
    {
        return this->toString();
    }
    */

    LNumber& LNumber::copy()
    {
        return *(new LNumber(*this));
    }

    std::ostream& operator<<(std::ostream& os, LNumber& ln)
    {
        if(std::abs(ln.expo())>10)
        {
            int wp = std::max(1, (int)(9.3319298655834170516259*(ln.length()-1)));
            os << ln.toShortString(wp);
        }
        else
        {
            int wp = -std::min(0,1+ln.m_expo-(int)ln.m_length);
            wp = std::max(1, (int)(9.3319298655834170516259*wp));
            os << ln.toLongString(wp);
        }
        return os;
    }

    std::ostream& LNumber::debug(std::ostream& os)
    {
        os << "{" << (this->m_pos?"+":"-") << "," << this->m_expo << "|" << this->m_num[0];
        for(unsigned int i=1u; i<this->m_length; i++)
            os << "," << this->m_num[i];
        os << "}";
        return os;
    }

    std::string LNumber::toString(int e_num)
    {
        if(std::abs(this->m_expo)>10)
        {
            return this->toShortString(e_num);
        }
        else
        {
            return this->toLongString(e_num);
        }
    }

    std::string LNumber::toShortString(int e_num)
    {
        if(std::isnan(*this))
        {
            return std::string("nan");
        }
        if(std::isinf(*this))
        {
            return std::string(this->m_pos?"+":"-")+std::string("inf");
        }
        if(is0(*this))
        {
            return std::string(this->m_pos?"+":"-")+std::string("0.0");
        }
        unsigned int wp = 1u+std::max(LNUMBER_WORKING_PRECISION,this->m_length);
        LMath::LNumber tl(10,wp);
        tl = std::log(*this)/std::log(tl);
        long long int ee10 = (long long int)tl;
        if(!tl.m_pos)
        {
            ee10--;
        }
        tl = 10.0;
        tl.setPrecision(wp);
        if(ee10<0)
        {
            tl = *this * std::pow(tl,-ee10);
        }
        else
        {
            tl = *this / std::pow(tl,ee10);
        }
        tl.setPrecision(this->m_length);
        return tl.toLongString(e_num) + std::string(ee10<0 ? "e-" : "e+") + std::to_string(std::abs(ee10));
    }

    std::string LNumber::toLongString(int e_num)
    {
        if(std::isnan(*this))
        {
            return std::string("nan");
        }
        if(std::isinf(*this))
        {
            return std::string(this->m_pos?"+":"-")+std::string("inf");
        }
        if(is0(*this))
        {
            return std::string(this->m_pos?"+":"-")+std::string("0.0");
        }
        if(this->m_expo > (int)this->m_length)
        {
            return this->toShortString(e_num);
        }
//        int ilmd = Math.max(l_exponent+2, lmd);
//        if(this.expo>=this.num.length)
//            return lNum2DecString(ilmd-2);
//        System.out.println("[DEBUG]  format: "+lmd+"."+l_exponent+"f");
        std::string lnstr = (this->m_pos ? "+" : "-");
        std::string intstr = "";
        unsigned int wp = 1u+std::max(LNUMBER_WORKING_PRECISION,this->m_length);
        char cnum[10];
        cnum[9] = '\0';
        LNumber b10(10.0,wp);
        LNumber rounding(std::pow(b10,-e_num) >> 1);
//        std::cout << "[DEBUG] e_num " << e_num << std::endl;
//        rounding.debug(std::cout << "[DEBUG] ") << std::endl;
        LNumber int_part(std::abs(*this)+rounding);
        LNumber flt_part(int_part.fract());
        int_part -= flt_part;
        int int_expo = int_part.m_expo;
        if(is0(int_part))
        {
            intstr = "0";
        }
        else
        {
            cnum[8] = '\0';
//            System.out.println("[DEBUG] part I="+int_part.getAsDouble());
            LNumber hndmil(100000000,1);
            LNumber ooth(1000,wp);
            ooth = 1.0 / ooth;
            while(int_expo>=0 && int_expo<(int)this->m_length) {
                long long int iv = 0;
                for(int e=0; e<=int_expo; e++)
                {
                    iv <<= 31;
                    iv += (long long int) int_part.m_num[e];
                    iv %= 100000000ll;
                }
                for(int i=0; i<8; i++)
                {
                    cnum[7-i] = '0'+(iv%10);
                    iv /= 10;
                }
                intstr = std::string(cnum) + intstr;
                int_part = std::floor((int_part - iv)/hndmil + ooth);
                int_expo = int_part.m_expo;
            }
            intstr.erase(0, std::min(intstr.find_first_not_of('0'), intstr.size() - 1));
        }
        std::string fltstr = "";
        LNumber billion(1000000000,1);
        while((int)fltstr.length()+9<=e_num) {
            flt_part *= billion;
            if(flt_part.m_expo==0)
            {
                unsigned int iv = flt_part.m_num[0];
                for(int i=0; i<9; i++)
                {
                    cnum[8-i] = '0'+(int)(iv%10u);
                    iv /= 10u;
                }
                fltstr += std::string(cnum);
                flt_part = flt_part.fract();
            }
            else
            {
                fltstr += "000000000";
            }
        }
        if((int)fltstr.length()<e_num)
        {
            int expo_dif = e_num - (int)fltstr.length();
            int mlt = 1;
            for(int i=0; i<expo_dif; i++)
                mlt *= 10;
            flt_part = flt_part * mlt;
            cnum[expo_dif] = '\0';
            unsigned int iv = flt_part.m_expo==0 ? flt_part.m_num[0] : 0;
            for(int i=expo_dif-1; i>=0; i--)
            {
                cnum[i] = '0'+(int)(iv%10u);
                iv /= 10u;
            }
            fltstr += std::string(cnum);
        }
        lnstr += intstr+"."+fltstr;
//        if(lnstr.length()>ilmd) {
//            lnstr = "#";
//            while(lnstr.length()+10<ilmd) lnstr += "##########";
//            while(lnstr.length()+1<ilmd) lnstr += "#";
//        }
////        System.out.println("[DEBUG] preresult: "+lnstr);
//        for(int np=lnstr.length()-1; np>=2; np--) {
//            if( lnstr.charAt(np)!='0' ) {
//                if( np>=lnstr.length()-2 ) break;
//                if( lnstr.charAt(np)=='.' ) {
//                    lnstr = lnstr.substring(0,np+2);
//                } else {
//                    lnstr = lnstr.substring(0,np+1);
//                }
//                break;
//            }
//        }
        return lnstr;
    }

    /*
    char* LNumber::debug()
    {
        char *c = new char[31];
        for(int i=0; i<30; i++)
            c[i] = ' ';
        c[31] = '\0';
        int ci = this->num[0];
        int i = 30;
        if(ci==0) {
            c[i] = '0';
            i--;
        } else {
            while(ci>0) {
                c[i] = '0'+(ci%10);
                i--;
                ci = ci/10;
            }
        }
        if(!this->pos) c[i] = '-';
        return c;
    }
    */

    bool LNumber::sign()
    {
        return this->m_pos;
    }

    int LNumber::expo()
    {
        return this->m_expo;
    }

    int LNumber::subexpo()
    {
        for(int i=30; i>=0; i--)
        {
            if(this->m_num[0]>=(1u<<i))
                return i;
        }
        return 0;
    }

    unsigned int LNumber::length()
    {
        return this->m_length;
    }

    unsigned int* LNumber::num()
    {
        return this->m_num;
    }




    // ***********************************
    // **** setters / changers ***********
    // ***********************************

    LNumber& LNumber::setinf()
    {
        this->m_expo = expo_inf;
        for(unsigned int i=0; i<this->m_length; i++)
            this->m_num[i] = 0;
        return *this;
    }

    LNumber& LNumber::setnan()
    {
        this->m_pos = true;
        this->m_expo = expo_nan;
        for(unsigned int i=0; i<this->m_length; i++)
            this->m_num[i] = 0;
        return *this;
    }

    LNumber& LNumber::set0()
    {
        this->m_expo = expo_zero;
        for(unsigned int i=0; i<this->m_length; i++)
            this->m_num[i] = 0;
        return *this;
    }

    LNumber& LNumber::setSign(bool s)
    {
        this->m_pos = s;
        return *this;
    }

    LNumber& LNumber::setExpo(int e)
    {
        this->m_expo = e;
        return *this;
    }

    LNumber& LNumber::setPrecision(unsigned int prec)
    {
        if(this->m_length==prec)
        {
            return *this;
        }
        if(this->m_length < prec)
        {
            this->setMiniumPrecision(prec);
        }
        else
        {
            this->setMaximumPrecision(prec);
        }
        return *this;
    }

    LNumber& LNumber::setMiniumPrecision(unsigned int prec)
    {
        if(this->m_length < prec)
        {
            unsigned int oldlen = this->m_length;
            unsigned int *num_copy = this->m_num;
            this->m_length = prec;
            this->m_num = new unsigned int[this->m_length];
            for(unsigned int i=0; i<prec; i++)
            {
                this->m_num[i] = 0;
                if(i<oldlen)
                    this->m_num[i] = num_copy[i];
            }
            delete num_copy;
        }
        return *this;
    }

    LNumber& LNumber::setMaximumPrecision(unsigned int prec)
    {
        if(this->m_length > prec)
        {
//            int oldlen = this->m_length;
            unsigned int *num_copy = this->m_num;
            this->m_length = prec;
            this->m_num = new unsigned int[this->m_length];
            int sum = 0;
            if(num_copy[prec] > 0x40000000 || (num_copy[prec]==0x40000000 && (num_copy[prec-1]&1)==1))
            {
                sum = 1;
            }
            for(int i=(int)prec-1; i>=0; i--)
            {
                sum += (int)num_copy[i];
                this->m_num[i] = (unsigned int) (sum & 0x7fffffff);
                sum = sum<0 ? 1 : 0;
            }
            if(sum==1)
            {
                if(this->m_expo == expo_inf)
                {
                    this->setinf();
                }
                else
                {
                    this->m_expo++;
                    for(unsigned int i=prec-1; i>0; i--)
                    {
                        this->m_num[i] = this->m_num[i-1];
                    }
                    this->m_num[0] = 1;
                }
            }
            delete num_copy;
        }
        return *this;
    }

    LNumber& LNumber::negate() {
        this->m_pos = !this->m_pos;
        return *this;
    }

    LNumber& LNumber::fract()
    {
        LNumber* res = new LNumber(*this);
        if(this->m_expo<0) //works also or NaN and 0.0
        {
            return *res;
        }
        if(std::isinf(*this) || this->m_expo+1>=(int)this->m_length)
        {
            res->set0();
            return *res;
        }
        unsigned int zc = 0;
        for(unsigned int i=this->m_expo+1u; i<this->m_length; i++)
        {
            if(this->m_num[i]!=0u)
                break;
            zc++;
        }
        if(this->m_expo+1+zc == this->m_length)
        {
            res->set0();
            return *res;
        }
        unsigned int off = this->m_expo + 1u + zc;
        for(unsigned int i=0; i<this->m_length; i++)
        {
            res->m_num[i] = 0;
            if(i+off>=this->m_length)
                continue;
            res->m_num[i] = this->m_num[i+off];
        }
        res->m_expo = -1 - (int)zc;
        return *res;
    }




    // ******************************************
    // **** checks for special values ***********
    // ******************************************

    bool is0(LNumber& number)
    {
        return number.expo() == expo_zero;
    }




    // ******************************************
    // **** basic math **************************
    // ******************************************

    LNumber& LNumber::operator+(int ivalue)
    {
        LNumber *res = new LNumber(*this);
        LNumber *rhs = new LNumber(ivalue);
        *res += *rhs;
        delete rhs;
        return *res;
    }

    LNumber& LNumber::operator+=(int ivalue)
    {
        LNumber *rhs = new LNumber(ivalue);
        *this += *rhs;
        delete rhs;
        return *this;
    }

    LNumber& LNumber::operator+(long long int lvalue)
    {
        LNumber *res = new LNumber(*this);
        LNumber *rhs = new LNumber(lvalue);
        *res += *rhs;
        delete rhs;
        return *res;
    }

    LNumber& LNumber::operator+=(long long int lvalue)
    {
        LNumber *rhs = new LNumber(lvalue);
        *this += *rhs;
        delete rhs;
        return *this;
    }

    LNumber& LNumber::operator+(float fvalue)
    {
        LNumber *res = new LNumber(*this);
        LNumber *rhs = new LNumber(fvalue);
        *res += *rhs;
        delete rhs;
        return *res;
    }

    LNumber& LNumber::operator+=(float fvalue)
    {
        LNumber *rhs = new LNumber(fvalue);
        *this += *rhs;
        delete rhs;
        return *this;
    }

    LNumber& LNumber::operator+(double dvalue)
    {
        LNumber *res = new LNumber(*this);
        LNumber *rhs = new LNumber(dvalue);
        *res += *rhs;
        delete rhs;
        return *res;
    }

    LNumber& LNumber::operator+=(double dvalue)
    {
        LNumber *rhs = new LNumber(dvalue);
        *this += *rhs;
        delete rhs;
        return *this;
    }

    LNumber& LNumber::operator+(LNumber& other)
    {
        LNumber *res = new LNumber(*this);
        *res += other;
        return *res;
    }

    LNumber& LNumber::operator+=(LNumber& other)
    {
        if(this->m_pos != other.m_pos)
        {
            LNumber o(other);
            o.m_pos = !o.m_pos;
            return this->operator-=(o);
        }
        unsigned int mxl = std::max(this->m_length,other.m_length);
        this->setPrecision(mxl);
        if(std::isnan(*this))
        {
            return *this;
        }
        if(std::isnan(other))
        {
            this->setnan();
            return *this;
        }
        if(std::isinf(*this))
        {
            return *this;
        }
        if(std::isinf(other))
        {
            this->setinf();
            this->m_pos = other.m_pos;
            return *this;
        }
        if(is0(*this))
        {
            if(is0(other))
            {
                this->m_pos = true;
                return *this;
            }
            *this = other;
            this->setPrecision(mxl);
            return *this;
        }
        if(is0(other))
        {
            return *this;
        }
        //check overlap
        if(this->m_expo>expo_zero+(int)mxl)
        {
            if(this->m_expo-(int)mxl > other.m_expo)
            {
                return *this;
            }
        }
        if(other.m_expo>expo_zero+(int)mxl)
        {
            if(other.m_expo-(int)mxl > this->m_expo)
            {
                *this = other;
                this->setPrecision(mxl);
                return *this;
            }
        }
        //overlap of "bits"
        bool res_pos = this->m_pos;
        int res_expo = std::max(this->m_expo,other.m_expo);
        int edif = this->m_expo - other.m_expo;
        int loff = edif >= 0 ? 0 : -edif;
        int roff = edif < 0  ? 0 :  edif;
        int sum = 0;
        if(mxl-loff<this->m_length && (int)mxl-loff>=0)
            sum += this->m_num[mxl-loff];
        if(mxl-roff<other.m_length && (int)mxl-roff>=0)
            sum += other.m_num[mxl-roff];
        int subsum = 0;
        if(mxl-loff-1<this->m_length && (int)mxl-loff-1>=0)
            subsum += this->m_num[mxl-loff-1];
        if(mxl-roff-1<other.m_length && (int)mxl-roff-1>=0)
            subsum += other.m_num[mxl-roff-1];
        sum = sum>0x40000000 || (sum==0x40000000 && (subsum&1)==1) ? 1 : 0;
        int presum = sum;
        unsigned int* res_num = new unsigned int[mxl];
        for(int i=(int)mxl-1; i>=0; i--)
        {
            if(i-loff<(int)this->m_length && i-loff>=0)
                sum += (int)this->m_num[i-loff];
            if(i-roff<(int)other.m_length && i-roff>=0)
                sum += (int)other.m_num[i-roff];
            res_num[i] = (unsigned int) (sum & 0x7fffffff);
            sum = sum<0 ? 1 : 0;
        }
        if(sum==0)
        {
            this->m_pos = res_pos;
            this->m_expo = res_expo;
            for(unsigned int i=0; i<mxl; i++)
                this->m_num[i] = res_num[i];
            return *this;
        }
        res_expo++;
        if(res_expo==expo_inf)
        {
            this->m_pos = res_pos;
            this->setinf();
            return *this;
        }
        res_num[mxl-1] -= presum;
        //correct rounding
        sum = res_num[mxl-1] > 0x40000000 || (res_num[mxl-1]==0x40000000 && (res_num[mxl-2]&1)==1) ? 1 : 0;
        for(unsigned int i=mxl-1u; i>0; i--)
        {
            sum += (int)res_num[i-1];
            this->m_num[i+1] = (unsigned int) (sum & 0x7fffffff);
            sum = sum<0 ? 1 : 0;
        }
        delete res_num;
        this->m_num[0] = (unsigned int) (1+sum);
        this->m_pos = res_pos;
        this->m_expo = res_expo;
        return *this;
    }

    LNumber& operator+(int lhs, LNumber& rhs)
    {
        LNumber *res = new LNumber(lhs,rhs.length());
        *res += rhs;
        return *res;
    }

    LNumber& operator+(long long int lhs, LNumber& rhs)
    {
        LNumber *res = new LNumber(lhs,rhs.length());
        *res += rhs;
        return *res;
    }

    LNumber& operator+(float lhs, LNumber& rhs)
    {
        LNumber *res = new LNumber(lhs,rhs.length());
        *res += rhs;
        return *res;
    }

    LNumber& operator+(double lhs, LNumber& rhs)
    {
        LNumber *res = new LNumber(lhs,rhs.length());
        *res += rhs;
        return *res;
    }

    LNumber& LNumber::operator-()
    {
        LNumber* res = new LNumber(*this);
        if(std::isnan(*res))
        {
            return *res;
        }
        res->m_pos = !this->m_pos;
        return *res;
    }

    LNumber& LNumber::operator-(int ivalue)
    {
        LNumber *res = new LNumber(*this);
        LNumber *rhs = new LNumber(ivalue);
        *res -= *rhs;
        delete rhs;
        return *res;
    }

    LNumber& LNumber::operator-=(int ivalue)
    {
        LNumber *rhs = new LNumber(ivalue);
        *this -= *rhs;
        delete rhs;
        return *this;
    }

    LNumber& LNumber::operator-(long long int lvalue)
    {
        LNumber *res = new LNumber(*this);
        LNumber *rhs = new LNumber(lvalue);
        *res -= *rhs;
        delete rhs;
        return *res;
    }

    LNumber& LNumber::operator-=(long long int lvalue)
    {
        LNumber *rhs = new LNumber(lvalue);
        *this -= *rhs;
        delete rhs;
        return *this;
    }

    LNumber& LNumber::operator-(float fvalue)
    {
        LNumber *res = new LNumber(*this);
        LNumber *rhs = new LNumber(fvalue);
        *res -= *rhs;
        delete rhs;
        return *res;
    }

    LNumber& LNumber::operator-=(float fvalue)
    {
        LNumber *rhs = new LNumber(fvalue);
        *this -= *new LNumber(fvalue);
        delete rhs;
        return *this;
    }

    LNumber& LNumber::operator-(double dvalue)
    {
        LNumber *res = new LNumber(*this);
        LNumber *rhs = new LNumber(dvalue);
        *res -= *rhs;
        delete rhs;
        return *res;
    }

    LNumber& LNumber::operator-=(double dvalue)
    {
        LNumber *rhs = new LNumber(dvalue);
        *this -= *rhs;
        delete rhs;
        return *this;
    }

    LNumber& LNumber::operator-(LNumber& other)
    {
        LNumber *res = new LNumber(*this);
        *res -= other;
        return *res;
    }

    LNumber& LNumber::operator-=(LNumber& other)
    {
        if(this->m_pos != other.m_pos)
        {
            LNumber o(other);
            o.m_pos = !o.m_pos;
            return this->operator+=(o);
        }
        unsigned int mxl = std::max(this->m_length,other.m_length);
        this->setPrecision(mxl);
        if(std::isnan(*this))
        {
            return *this;
        }
        if(std::isnan(other))
        {
            this->setnan();
            return *this;
        }
        if(std::isinf(*this))
        {
            if(std::isinf(other))
            {
                this->setnan();
            }
            return *this;
        }
        if(std::isinf(other))
        {
            *this = other;
            this->m_pos = !other.m_pos;
            this->setPrecision(mxl);
            return *this;
        }
        if(is0(*this))
        {
            if(is0(other))
            {
                this->m_pos = true;
                return *this;
            }
            *this = -other;
            this->setPrecision(mxl);
            return *this;
        }
        if(is0(other))
        {
            return *this;
        }
        //check overlap
        if(this->m_expo>expo_zero+(int)mxl)
        {
            if(this->m_expo-(int)mxl > other.m_expo)
            {
                return *this;
            }
        }
        if(other.m_expo>expo_zero+(int)mxl)
        {
            if(other.m_expo-(int)mxl > this->m_expo)
            {
                *this = -other;
                this->setPrecision(mxl);
                return *this;
            }
        }
        //overlap of "bits"
        int fct = this->m_expo<other.m_expo ? -1 : (this->m_expo>other.m_expo ? 1 : 0);
        if(fct==0)
        {
            unsigned int lhsn = 0;
            unsigned int rhsn = 0;
            for(unsigned int i=0; i<mxl; i++)
            {
                lhsn = 0;
                rhsn = 0;
                if(i<this->m_length)
                    lhsn = this->m_num[i];
                if(i<other.m_length)
                    rhsn = other.m_num[i];
                if(lhsn==rhsn)
                    continue;
                fct = lhsn>rhsn ? 1 : -1;
                break;
            }
        }

        if(fct==0)
        {
            this->set0();
            return *this;
        }
        //overlap of "bits"
        bool res_pos = fct>0 ? this->m_pos : !this->m_pos;
        int res_expo = std::max(this->m_expo,other.m_expo);
        int edif = this->m_expo - other.m_expo;
        int loff = edif >= 0 ? 0 : -edif;
        int roff = edif < 0  ? 0 :  edif;
        int sum = 0;
        //TODO: estimate rounding ...
//        if(mxl-loff<this->m_length && mxl-loff>=0)
//            sum += this->m_num[mxl-loff];
//        if(mxl-roff<other.m_length && mxl-roff>=0)
//            sum += other.m_num[mxl-roff];
//        int subsum = 0;
//        if(mxl-loff-1<this->m_length && mxl-loff-1>=0)
//            subsum += this->m_num[mxl-loff-1];
//        if(mxl-roff-1<other.m_length && mxl-roff-1>=0)
//            subsum += other.m_num[mxl-roff-1];
//        sum = sum>0x40000000 || (sum==0x40000000 && (subsum&1)==1) ? 1 : 0;
//        int presum = sum;
        unsigned int* res_num = new unsigned int[mxl];
        for(unsigned int i=mxl; i>0;)
        {
            i--;
            if(i-loff<this->m_length && (int)i-loff>=0)
                sum += fct*this->m_num[i-loff];
            if(i-roff<other.m_length && (int)i-roff>=0)
                sum -= fct*(int)other.m_num[i-roff];
            res_num[i] = (unsigned int) (sum & 0x7fffffff);
            sum = sum<0 ? -1 : 0;
        }
        unsigned int zc = 0;
        for(unsigned int i=0; i<mxl; i++)
        {
            if(res_num[i]!=0)
                break;
            zc++;
        }
        if(zc!=0)
        {
            if(res_expo <= expo_zero+(int)zc)
            {
                this->set0();
                this->m_pos = res_pos;
                return *this;
            }
            for(unsigned int i=0; i<mxl; i++)
            {
                this->m_num[i] = 0;
                if(i+zc<mxl)
                {
                    res_num[i] = res_num[i+zc];
                }
            }
            res_expo -= (int)zc;
        }
        this->m_pos = res_pos;
        this->m_expo = res_expo;
        for(unsigned int i=0; i<mxl; i++)
            this->m_num[i] = res_num[i];
        delete res_num;
        return *this;
    }

    LNumber& operator-(int lhs, LNumber& rhs)
    {
        LNumber *res = new LNumber(lhs,rhs.length());
        *res -= rhs;
        return *res;
    }

    LNumber& operator-(long long int lhs, LNumber& rhs)
    {
        LNumber *res = new LNumber(lhs,rhs.length());
        *res -= rhs;
        return *res;
    }

    LNumber& operator-(float lhs, LNumber& rhs)
    {
        LNumber *res = new LNumber(lhs,rhs.length());
        *res -= rhs;
        return *res;
    }

    LNumber& operator-(double lhs, LNumber& rhs)
    {
        LNumber *res = new LNumber(lhs,rhs.length());
        *res -= rhs;
        return *res;
    }

    LNumber& LNumber::operator*(int ivalue)
    {
        LNumber *res = new LNumber(*this);
        LNumber *rhs = new LNumber(ivalue,1);
        *res *= *rhs;
        delete rhs;
        return *res;
    }

    LNumber& LNumber::operator*=(int ivalue)
    {
        LNumber *rhs = new LNumber(ivalue,1);
        *this *= *rhs;
        delete rhs;
        return *this;
    }

    LNumber& LNumber::operator*(long long int lvalue)
    {
        LNumber *res = new LNumber(*this);
        LNumber *rhs = new LNumber(lvalue,3);
        *res *= *rhs;
        delete rhs;
        return *res;
    }

    LNumber& LNumber::operator*=(long long int lvalue)
    {
        LNumber *rhs = new LNumber(lvalue,3);
        *this *= *rhs;
        delete rhs;
        return *this;
    }

    LNumber& LNumber::operator*(float fvalue)
    {
        LNumber *res = new LNumber(*this);
        LNumber *rhs = new LNumber(fvalue,2);
        *res *= *rhs;
        delete rhs;
        return *res;
    }

    LNumber& LNumber::operator*=(float fvalue)
    {
        LNumber *rhs = new LNumber(fvalue,2);
        *this *= *rhs;
        delete rhs;
        return *this;
    }

    LNumber& LNumber::operator*(double dvalue)
    {
        LNumber *res = new LNumber(*this);
        LNumber *rhs = new LNumber(dvalue,3);
        *res *= *rhs;
        delete rhs;
        return *res;
    }

    LNumber& LNumber::operator*=(double dvalue)
    {
        LNumber *rhs = new LNumber(dvalue,3);
        *this *= *rhs;
        delete rhs;
        return *this;
    }

    LNumber& LNumber::operator*(LNumber& other)
    {
        LNumber *res = new LNumber(*this);
        *res *= other;
        return *res;
    }

    LNumber& LNumber::operator*=(LNumber& other)
    {
        unsigned int mxl = std::max(this->m_length,other.m_length);
        this->setPrecision(mxl);
        if(std::isnan(*this))
        {
            return *this;
        }
        if(std::isnan(other))
        {
            this->setnan();
            return *this;
        }
        this->m_pos = this->m_pos==other.m_pos;
        if(std::isinf(*this))
        {
            if(is0(other))
            {
                this->setnan();
            }
            return *this;
        }
        if(std::isinf(other))
        {
            if(is0(*this)) //only possible if 0*inf or inf*0
            {
                this->setnan();
            }
            else
            {
                this->setinf();
            }
            return *this;
        }
        if(is0(*this))
        {
            return *this;
        }
        if(is0(other))
        {
            this->set0();
            return *this;
        }
        int nextexpo = this->m_expo + other.m_expo;
        if((nextexpo<0 || nextexpo==expo_inf) && this->m_expo>0 && other.m_expo>0)
        {
            this->setinf();
            return *this;
        }
        if((nextexpo>0 || nextexpo<=expo_zero) && this->m_expo<0 && other.m_expo<0)
        {
            this->set0();
            return *this;
        }
        //apply product
        unsigned int idx = 0;
        long long int carry=0;
        long long int prod=0;
        unsigned int mlen = this->m_length+other.m_length;
        unsigned int* mem = new unsigned int[mlen];
        for(unsigned int i=0; i<mlen; i++)
            mem[i] = 0u;
        for(unsigned int t=this->m_length; t>0;)
        {
            t--;
            carry = 0ll;
            for(unsigned int o=other.m_length; o>0;)
            {
                idx = t+o;
                o--;
                prod = (long long int)this->m_num[t] * (long long int)other.m_num[o];
                prod += carry + (long long)mem[idx];
                mem[idx] = (unsigned int)(prod & 0x000000007fffffffll);
                carry = prod >> 31;
            }
            idx = t+1;
            while(carry>0ll && idx>0)
            {
                idx--;
                carry += (long long)mem[idx];
                mem[idx] = (unsigned int) (carry & 0x000000007fffffffL);
                carry >>= 31;
            }
            if(carry > 0ll)
            {
                //TODO: find way to express errors...
                std::cerr << "Something very wrong happend in multiplication: carry-value is still greater zero after carrying out all internal additions." << std::endl;
//                throw new ImplementationError("Something very wrong happend in multiplication: carry-value is still greater zero after carrying out all internal additions.");
                this->setnan();
                return *this;
            }
        }
        //round the product
        idx = mxl + (mem[0]==0 ? 1 : 0);
        if(idx<mlen)
        {
            //correct rounding to next "even number"
            if(mem[idx] > 0x40000000 || (mem[idx]==0x40000000 && (mem[idx-1]&1)==1) )
            {
                carry = 1;
                while(idx>0)
                {
                    idx--;
                    carry += (long long)mem[idx];
                    mem[idx] = (unsigned int) (carry & 0x000000007fffffffL);
                    carry >>= 31;
                }
                if(carry > 0L)
                {
                    std::cerr << "Something very wrong happend in multiplication: carry-value is still greater zero after carrying out all internal additions." << std::endl;
//                    throw new ImplementationError("Something very wrong happend in multiplication: carry-value is still greater zero after carrying out all internal additions.");
                    this->setnan();
                    return *this;
                }
            }
        }
        unsigned int idxoff = 1;
        if(mem[0]!=0)
        {
            idxoff = 0;
            nextexpo++;
            if(nextexpo==expo_inf)
            {
                this->setinf();
                return *this;
            }
        }
        else
        {
            if(nextexpo<=expo_zero) {
                this->set0();
                return *this;
            }
        }
        this->m_expo = nextexpo;
        for(idx=mxl; idx>0;)
        {
            idx--;
            this->m_num[idx] = 0;
            if(idx+idxoff >= mlen)
                continue;
            this->m_num[idx] = mem[idx+idxoff];
        }
        delete mem;
        return *this;
    }

    LNumber& operator*(int lhs, LNumber& rhs)
    {
        LNumber *res = new LNumber(rhs);
        LNumber *tmp = new LNumber(lhs,1);
        *res *= *tmp;
        delete tmp;
        return *res;
    }

    LNumber& operator*(long long int lhs, LNumber& rhs)
    {
        LNumber *res = new LNumber(rhs);
        LNumber *tmp = new LNumber(lhs,3);
        *res *= *tmp;
        delete tmp;
        return *res;
    }

    LNumber& operator*(float lhs, LNumber& rhs)
    {
        LNumber *res = new LNumber(rhs);
        LNumber *tmp = new LNumber(lhs,2);
        *res *= *tmp;
        delete tmp;
        return *res;
    }

    LNumber& operator*(double lhs, LNumber& rhs)
    {
        LNumber *res = new LNumber(rhs);
        LNumber *tmp = new LNumber(lhs,3);
        *res *= *tmp;
        delete tmp;
        return *res;
    }

    LNumber& LNumber::operator/(int ivalue)
    {
        LNumber *res = new LNumber(*this);
        LNumber *rhs = new LNumber(ivalue,std::max(this->m_length,2u));
        *res /= *rhs;
        delete rhs;
        return *res;
    }

    LNumber& LNumber::operator/=(int ivalue)
    {
        LNumber *rhs = new LNumber(ivalue,this->m_length);
        *this /= *rhs;
        return *this;
    }

    LNumber& LNumber::operator/(long long int lvalue)
    {
        LNumber *res = new LNumber(*this);
        LNumber *rhs = new LNumber(lvalue,this->m_length);
        *res /= *rhs;
        delete rhs;
        return *res;
    }

    LNumber& LNumber::operator/=(long long int lvalue)
    {
        LNumber *rhs = new LNumber(lvalue,this->m_length);
        *this /= *rhs;
        delete rhs;
        return *this;
    }

    LNumber& LNumber::operator/(float fvalue)
    {
        LNumber *res = new LNumber(*this);
        LNumber *rhs = new LNumber(fvalue,this->m_length);
        *res /= *rhs;
        delete rhs;
        return *res;
    }

    LNumber& LNumber::operator/=(float fvalue)
    {
        LNumber *rhs = new LNumber(fvalue,this->m_length);
        *this /= *rhs;
        delete rhs;
        return *this;
    }

    LNumber& LNumber::operator/(double dvalue)
    {
        LNumber *res = new LNumber(*this);
        LNumber *rhs = new LNumber(dvalue,this->m_length);
        *res /= *rhs;
        delete rhs;
        return *res;
    }

    LNumber& LNumber::operator/=(double dvalue)
    {
        LNumber *rhs = new LNumber(dvalue,this->m_length);
        *this /= *rhs;
        delete rhs;
        return *this;
    }

    LNumber& LNumber::operator/(LNumber& other)
    {
        LNumber *res = new LNumber(*this);
        *res /= other;
        return *res;
    }

    LNumber& LNumber::operator/=(LNumber& other)
    {
        unsigned int mxl = std::max(this->m_length,other.m_length);
        this->setPrecision(mxl);
        if(std::isnan(*this))
        {
            return *this;
        }
        if(std::isnan(other))
        {
            this->setnan();
            return *this;
        }
        this->m_pos = this->m_pos==other.m_pos;
        if(is0(*this))
        {
            if(is0(other))
            {
                this->setnan();
            }
            return *this;
        }
        if(is0(other))
        {
            this->setinf();
            return *this;
        }
        if(std::isinf(*this))
        {
            if(std::isinf(other))
            {
                this->setnan();
            }
            return *this;
        }
        if(std::isinf(other))
        {
            this->set0();
            return *this;
        }
        int nextexpo = this->m_expo - other.m_expo;
        if((nextexpo<0 || nextexpo==expo_inf) && this->m_expo>0 && other.m_expo<0)
        {
            //overflow of exponent -> indicates infinity;
            this->setinf();
            return *this;
        }
        if((nextexpo>0 || nextexpo<=expo_zero) && this->m_expo<0 && other.m_expo>0)
        {
            this->set0();
            return *this;
        }
        // **** apply Newton-Raphson-algorithm ****
        // shift, so the denominator is between 0.5 and 1.0
        long long int edif = (long long int)this->m_expo - (long long int)other.m_expo;
        int dShift = 1+other.subexpo();
        LNumber numerator(*this);
        numerator.m_pos = true;
        numerator.m_expo = 0;
        numerator = numerator >> dShift;
        LNumber denominator(other);
        denominator.m_pos = true;
        denominator.m_expo = 0;
        denominator = denominator >> dShift;
        // estimate the count of steps
        int dSteps = 6 + (int) (std::log((other.m_length+1.0)*0.25)/std::log(2.0));
        // estimate the first value of _x = 48/17 - _d*32/17
        LNumber xx(32.0/17.0,mxl+2u);
        LNumber x(48.0/17.0,mxl+2u);
        xx *= denominator;
        x -= xx;
        LNumber two(2,mxl+2u);
        LNumber tmp(0.0);
        for(int s=0; s<=dSteps; s++)
        {
            tmp = denominator;
            tmp.m_pos = !tmp.m_pos;
            tmp *= x;
            tmp += two;
            x *= tmp;
        }
        x *= numerator;
        //set this number to the value of _x
        x.setPrecision(mxl);
        edif += x.m_expo;
        if(edif <= (long long int)expo_zero)
        {
            this->set0();
            return *this;
        }
        if(edif >= (long long int)expo_inf)
        {
            this->setinf();
            return *this;
        }
        this->m_expo = (int)edif;
        for(unsigned int i=0; i<mxl; i++)
        {
            this->m_num[i] = 0;
            if(i>=x.m_length)
                continue;
            this->m_num[i] = x.m_num[i];
        }
        return *this;
    }

    LNumber& operator/(int lhs, LNumber& rhs)
    {
        LNumber *res = new LNumber(lhs,std::max(rhs.length(),2u));
        *res /= rhs;
        return *res;
    }

    LNumber& operator/(long long int lhs, LNumber& rhs)
    {
        LNumber *res = new LNumber(lhs,rhs.length());
        *res /= rhs;
        return *res;
    }

    LNumber& operator/(float lhs, LNumber& rhs)
    {
        LNumber *res = new LNumber(lhs,rhs.length());
        *res /= rhs;
        return *res;
    }

    LNumber& operator/(double lhs, LNumber& rhs)
    {
        LNumber *res = new LNumber(lhs,rhs.length());
        *res /= rhs;
        return *res;
    }




    // *******************
    // **** Compartor ****
    // *******************

    bool LNumber::operator==(LNumber& other)
    {
        if(std::isnan(*this) || std::isnan(other))
        {
            return false;
        }
        if(is0(*this) && is0(other)) // compliant with IEEE-754 and IEEE-758 standards -> 0.0==-0.0
        {
            return true;
        }
        if(this->m_pos != other.m_pos)
        {
            return false;
        }
        if(this->m_expo != other.m_expo)
        {
            return false;
        }
        unsigned int mxl = std::max(this->m_length,other.m_length);
        for(unsigned int i=0; i<mxl; i++)
        {
            unsigned int tn = 0;
            if(i<this->m_length) tn = this->m_num[i];
            unsigned int on = 0;
            if(i<other.m_length) on = other.m_num[i];
            if(tn!=on)
            {
                return false;
            }
        }
        return true;
    }

    bool LNumber::operator!=(LNumber& other)
    {
        return !(*this == other);
    }

    bool LNumber::operator<(LNumber& other)
    {
        return other > *this;
    }

    bool LNumber::operator<=(LNumber& other)
    {
        return !(*this > other);
    }

    bool LNumber::operator>(LNumber& other)
    {
        if(std::isnan(*this) || std::isnan(other))
        {
            return false;
        }
        if(is0(*this) && is0(other)) // compliant with IEEE-754 and IEEE-758 standards -> 0.0==-0.0
        {
            return false;
        }
        if(this->m_pos != other.m_pos)
        {
            return this->m_pos;
        }
        if(this->m_expo != other.m_expo)
        {
            if(this->m_pos)
            {
                return this->m_expo > other.m_expo;
            }
            else
            {
                return this->m_expo < other.m_expo;
            }
        }
        unsigned int mxl = std::max(this->m_length,other.m_length);
        for(unsigned int i=0; i<mxl; i++)
        {
            unsigned int tn = 0;
            if(i<this->m_length) tn = this->m_num[i];
            unsigned int on = 0;
            if(i<other.m_length) on = other.m_num[i];
            if(tn!=on)
            {
                if(this->m_pos)
                {
                    return tn > on;
                }
                else
                {
                    return tn < on;
                }
            }
        }
        return false;
    }

    bool LNumber::operator>=(LNumber& other)
    {
        return !(other > *this);
    }




    // ************************
    // **** Bit operations ****
    // ************************

    LNumber& LNumber::operator<<(int s)
    {
        if(s<0)
        {
            return *this>>(-s);
        }
        LNumber* res = new LNumber(*this);
        if(s==0)
        {
            return *res;
        }
        int se = s/31;
        int si = (s%31);
        int sx = this->subexpo();
        if(si+sx>=31)
        {
            se++;
            si -= 31;
        }
        if(res->m_expo >= expo_inf-se)
        {
            res->setinf();
            return *res;
        }
        res->m_expo += se;
        if(si==0)
        {
            return *res;
        }
        if(si>0)
        {
            //effectively lnumber<<si
            for(unsigned int i=0; i<this->m_length; i++)
            {
                long long int tmp = this->m_num[i];
                tmp <<= si;
                if(i+1<this->m_length)
                {
                    tmp += (this->m_num[i+1] >> (31-si));
                }
                res->m_num[i] = (unsigned int) (tmp & 0x000000007fffffffll);
            }
        }
        else
        {
            si = -si;
            //effectively lnumber>>si
            for(unsigned int i=this->m_length; i>0;)
            {
                i--;
                long long int tmp = 0ll;
                if(i>0)
                {
                    tmp += this->m_num[i-1];
                    tmp <<= 31;
                }
                tmp += this->m_num[i];
                tmp >>= si;
                res->m_num[i] = (unsigned int) (tmp & 0x000000007fffffffll);
            }
        }
        return *res;
    }

    LNumber& LNumber::operator<<=(int s)
    {
        *this = *this << s;
        return *this;
    }

    LNumber& LNumber::operator<<(long long int s)
    {
        if(s<0)
        {
            return this->operator>>(-s);
        }
        LNumber *res = new LNumber(*this);
        if(s>133143986144ll)
        {
            res->setinf();
            return *res;
        }
        long long int ls = s;
        while(ls>2147483647ll)
        {
            *res = *res << 2147483647;
            ls -= 2147483647ll;
        }
        if(ls>0)
        {
            *res = *res << (int)ls;
        }
        return *res;
    }

    LNumber& LNumber::operator<<=(long long int s)
    {
        *this = *this << s;
        return *this;
    }

    LNumber& LNumber::operator>>(int s)
    {
        if(s<0)
        {
            return *this<<(-s);
        }
        LNumber* res = new LNumber();
        *res = *this;
        if(s==0)
        {
            return *res;
        }
        int se = s/31;
        int si = (s%31);
        int sx = this->subexpo();
        if(sx-si<0)
        {
            se++;
            si -= 31;
        }
        if(res->m_expo <= expo_zero+se)
        {
            res->set0();
            return *res;
        }
        res->m_expo -= se;
        if(si==0)
        {
            return *res;
        }
        if(si<0)
        {
            si = -si;
            //effectively lnumber<<si
            for(unsigned int i=0; i<this->m_length; i++)
            {
                long long int tmp = this->m_num[i];
                tmp <<= si;
                if(i+1<this->m_length)
                {
                    tmp += (this->m_num[i+1] >> (31-si));
                }
                res->m_num[i] = (unsigned int) (tmp & 0x000000007fffffffll);
            }
        }
        else
        {
            //effectively lnumber>>si
            for(unsigned int i=this->m_length; i>0;)
            {
                i--;
                long long int tmp = 0ll;
                if(i>0)
                {
                    tmp += this->m_num[i-1];
                    tmp <<= 31;
                }
                tmp += this->m_num[i];
                tmp >>= si;
                res->m_num[i] = (unsigned int) (tmp & 0x000000007fffffffll);
            }
        }
        return *res;
    }

    LNumber& LNumber::operator>>=(int s)
    {
        *this = *this >> s;
        return *this;
    }

    LNumber& LNumber::operator>>(long long int s)
    {
        if(s<0)
        {
            return this->operator<<(-s);
        }
        LNumber *res = new LNumber(*this);
        if(s>133143986144ll)
        {
            res->setinf();
            return *res;
        }
        long long int ls = s;
        while(ls>2147483647ll)
        {
            *res = *res >> 2147483647;
            ls -= 2147483647ll;
        }
        if(ls>0)
        {
            *res = *res >> (int)ls;
        }
        return *res;
    }

    LNumber& LNumber::operator>>=(long long int s)
    {
        *this = *this >> s;
        return *this;
    }
}

namespace LMath { // Complex Numbers

    // ******************************************
    // **** constructor/deconstructpr ***********
    // ******************************************

    LComplex::LComplex()
    {
        this->re = new LNumber();
        this->im = new LNumber();
    }

    LComplex::LComplex(int r, int i, unsigned int prec)
    {
        *this->re = r;
        *this->im = i;
        this->re->setMiniumPrecision(prec);
        this->im->setMiniumPrecision(prec);
    }

    LComplex::LComplex(long long int r, long long int i, unsigned int prec)
    {
        *this->re = r;
        *this->im = i;
        this->re->setMiniumPrecision(prec);
        this->im->setMiniumPrecision(prec);
    }

    LComplex::LComplex(float r, float i, unsigned int prec)
    {
        *this->re = r;
        *this->im = i;
        this->re->setMiniumPrecision(prec);
        this->im->setMiniumPrecision(prec);
    }

    LComplex::LComplex(double r, double i, unsigned int prec)
    {
        *this->re = r;
        *this->im = i;
        this->re->setMiniumPrecision(prec);
        this->im->setMiniumPrecision(prec);
    }

    LComplex::LComplex(LComplex &other)
    {
        *this->re = other.real();
        *this->im = other.imag();
    }

    LComplex::LComplex(LNumber& r, LNumber& i)
    {
        *this->re = r;
        *this->im = i;
        unsigned int mxl = std::max(r.length(), i.length());
        this->re->setMiniumPrecision(mxl);
        this->im->setMiniumPrecision(mxl);
    }

    LComplex::~LComplex()
    {
//        std::clog << "DEBUG: called LComplex deconstructor" << std::endl;
        delete this->re;
        delete this->im;
    }




    // ******************************************
    // **** initializers ************************
    // ******************************************

    LComplex& LComplex::operator=(LNumber& other)
    {
        *this->re = other;
        this->im->set0();
        this->im->setPrecision(other.length());
        return *this;
    }

    LComplex& LComplex::operator=(LComplex &other)
    {
        *this->re = other.real();
        *this->im = other.imag();
        return *this;
    }




    // ******************************************
    // **** auto casting ************************
    // ******************************************

    LComplex::operator std::complex<float>()
    {
        std::complex<float> res((float)*this->re, (float)*this->im);
        return res;
    }

    LComplex::operator std::complex<double>()
    {
        std::complex<double> res((double)*this->re, (double)*this->im);
        return res;
    }

    std::ostream& operator<<(std::ostream& os, LComplex& lc)
    {
        os << "(" << lc.real() << "," << lc.imag() << ")";
        return os;
    }



    // ***********************************
    // **** setters / changers ***********
    // ***********************************

    LNumber& LComplex::real()
    {
        return *this->re;
    }

    LNumber& LComplex::imag()
    {
        return *this->im;
    }

    unsigned int LComplex::length()
    {
        return std::max(this->re->length(),this->im->length());
    }

    void LComplex::set0()
    {
        this->re->set0();
        this->im->set0();
    }

    void LComplex::setinf()
    {
        this->re->setinf();
        this->im->setinf();
    }

    void LComplex::setnan()
    {
        this->re->setnan();
        this->im->setnan();
    }

    void LComplex::negate()
    {
        this->re->negate();
        this->im->negate();
    }




    // ******************************************
    // **** checks for special values ***********
    // ******************************************

    bool is0(LComplex& z)
    {
        return is0(z.real()) && is0(z.imag());
    }




    // ******************************************
    // **** basic math **************************
    // ******************************************

    LComplex& LComplex::operator+(LNumber& other)
    {
        LComplex* res = new LComplex(*this);
        res->real() += other;
        return *res;
    }

    LComplex& LComplex::operator+(LComplex& other)
    {
        LComplex* res = new LComplex(*this);
        res->real() += other.real();
        res->imag() += other.imag();
        return *res;
    }

    LComplex& LComplex::operator+=(LNumber& other)
    {
        this->re += other;
        return *this;
    }

    LComplex& LComplex::operator+=(LComplex& other)
    {
        this->re += other.real();
        this->im += other.imag();
        return *this;
    }

    LComplex& LComplex::operator-()
    {
        LComplex* res = new LComplex(*this);
        res->negate();
        return *res;
    }

    LComplex& LComplex::operator-(LNumber& other)
    {
        LComplex* res = new LComplex(*this);
        res->real() -= other;
        return *res;
    }

    LComplex& LComplex::operator-(LComplex& other)
    {
        LComplex* res = new LComplex(*this);
        res->real() -= other.real();
        res->imag() -= other.imag();
        return *res;
    }

    LComplex& LComplex::operator-=(LNumber& other)
    {
        this->re -= other;
        return *this;
    }

    LComplex& LComplex::operator-=(LComplex& other)
    {
        this->re -= other.real();
        this->im -= other.imag();
        return *this;
    }

    LComplex& LComplex::operator*(LNumber& other)
    {
        LComplex* res = new LComplex(*this);
        res->real() *= other;
        res->imag() *= other;
        return *res;
    }

    LComplex& LComplex::operator*(LComplex& other)
    {
        LComplex* res = new LComplex(
                *this->re*other.real() - *this->im*other.imag(),
                *this->re*other.imag() + *this->im*other.real());
        return *res;
    }

    LComplex& LComplex::operator*=(LNumber& other)
    {
        *this->re *= other;
        *this->im *= other;
        return *this;
    }

    LComplex& LComplex::operator*=(LComplex& other)
    {
        LNumber tmpr(*this->re*other.imag());
        tmpr += *this->im*other.real();
        *this->re *= other.real();
        *this->im *= other.imag();
        *this->re -= *this->im;
        *this->im = tmpr;
        return *this;
    }

    LComplex& LComplex::operator/(LNumber& other)
    {
        LComplex* res = new LComplex(*this);
        res->real() /= other;
        res->imag() /= other;
        return *res;
    }

    LComplex& LComplex::operator/(LComplex& other)
    {
        LComplex* res = new LComplex(*this);
        *res /= other;
        return *res;
    }

    LComplex& LComplex::operator/=(LNumber& other)
    {
        *this->re /= other;
        *this->im /= other;
        return *this;
    }

    LComplex& LComplex::operator/=(LComplex& other)
    {
        LComplex *res = new LComplex(other);
        long long int temax = std::max(this->re->expo(), this->im->expo());
        long long int oemax = std::max(other.real().expo(), other.imag().expo());
        //over-/underflow check
        if(std::abs(temax)+std::abs(oemax) < expo_inf-10 && 2*std::abs(oemax) < expo_inf-10)
        {
            //fast way
            *res *= *this / (other.real()*other.real()+other.imag()*other.imag());
        }
        else
        {
            //slower way but less overflow/underflow problems
            LNumber *scl = new LNumber(std::abs(other));
            *scl = 1.0 / *scl;
            *res *= *scl;
            *res *= (*this * *scl);
            delete scl;
        }
        return *this;
    }

    LComplex& operator/(LNumber& lnum, LComplex& cplx)
    {
        LNumber *zero = new LNumber(0, lnum.length());
        LComplex* res = new LComplex(lnum, *zero);
        *res /= cplx;
        delete zero;
        return *res;
    }

}

namespace std { // Real Numbers

    int isinf(LMath::LNumber& number)
    {
        return number.expo() != LMath::expo_inf ? 0 : (number.sign() ? 1 : -1);
    }

    bool isnan(LMath::LNumber& number)
    {
        return number.expo() == LMath::expo_nan;
    }

    LMath::LNumber& abs(LMath::LNumber& number)
    {
        LMath::LNumber *res = new LMath::LNumber(number);
        res->setSign(true);
        return *res;
    }

    bool isinf(LMath::LComplex& z)
    {
        return isinf(z.real()) || isinf(z.imag());
    }

    bool isnan(LMath::LComplex& z)
    {
        return isnan(z.real()) || isnan(z.imag());
    }

    LMath::LNumber& abs(LMath::LComplex& number)
    {
        LMath::LNumber *res = new LMath::LNumber(hypot(number.real(),number.imag()));
        return *res;
    }

}
