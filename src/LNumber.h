// Large Numbers
// MIT License (C) 2026 - , Enrico P. Metzner

#ifndef LNUMBER_LNUMBER_H_
#define LNUMBER_LNUMBER_H_

#include <iostream>
#include <complex>

#define LNUM_DIGIT_SIZE 9.3319298655834170516259

namespace LMath {

    extern unsigned int LNUMBER_WORKING_PRECISION;

    void setLNumberWorkingPrecision(unsigned int wp);
    void printPrecision();

    static const int expo_inf  = 0x7fffffff;
    static const int expo_nan  = 0x80000000;
    static const int expo_zero = 0x80000001;

    // *********************
    // **** Real Number ****
    // *********************

    class LNumber {
    private:
        int m_expo = 0;
        unsigned int m_length;
        unsigned int *m_num;
        bool m_pos = true;
    public:
        LNumber();
        ~LNumber();

        //constructing/assignment
        LNumber(int ivalue);
        LNumber(int ivalue, unsigned int prec);
        LNumber(long long int lvalue);
        LNumber(long long int lvalue, unsigned int prec);
        LNumber(float fvalue);
        LNumber(float fvalue, unsigned int prec);
        LNumber(double dvalue);
        LNumber(double dvalue, unsigned int prec);
        LNumber(const char *c);
        LNumber(bool sign, int exponent, unsigned int arraylength, unsigned int *array);
        LNumber(LNumber& other);
        LNumber& operator=(int i);
        LNumber& operator=(long long l);
        LNumber& operator=(float f);
        LNumber& operator=(double d);
        LNumber& operator=(LNumber& other);
        LNumber& parse(const char *c);

        //casting/copy
        operator int();
        operator long long int();
        operator float();
        operator double();
        LNumber& copy();
//        operator char*();

        //getter/print
        bool sign();
        int expo();
        int subexpo();
        unsigned int length();
        unsigned int* num();
        LNumber& setSign(bool s);
        LNumber& setExpo(int e);
        friend std::ostream& operator<<(std::ostream& os, LNumber& ln);
        std::string toString(int e_num);
        std::string toShortString(int e_num);
        std::string toLongString(int e_num);
//        char* debug();
        std::ostream& debug(std::ostream& os);

        //basic math
        LNumber& operator+ (int ivalue);
        LNumber& operator+=(int ivalue);
        LNumber& operator+ (long long int lvalue);
        LNumber& operator+=(long long int lvalue);
        LNumber& operator+ (float fvalue);
        LNumber& operator+=(float fvalue);
        LNumber& operator+ (double dvalue);
        LNumber& operator+=(double dvalue);
        LNumber& operator+ (LNumber& other);
        LNumber& operator+=(LNumber& other);
        LNumber& operator-(); //unary minus
        LNumber& operator- (int ivalue);
        LNumber& operator-=(int ivalue);
        LNumber& operator- (long long int lvalue);
        LNumber& operator-=(long long int lvalue);
        LNumber& operator- (float fvalue);
        LNumber& operator-=(float fvalue);
        LNumber& operator- (double dvalue);
        LNumber& operator-=(double dvalue);
        LNumber& operator- (LNumber& other);
        LNumber& operator-=(LNumber& other);
        LNumber& operator* (int ivalue);
        LNumber& operator*=(int ivalue);
        LNumber& operator* (long long int lvalue);
        LNumber& operator*=(long long int lvalue);
        LNumber& operator* (float fvalue);
        LNumber& operator*=(float fvalue);
        LNumber& operator* (double dvalue);
        LNumber& operator*=(double dvalue);
        LNumber& operator* (LNumber& other);
        LNumber& operator*=(LNumber& other);
        LNumber& operator/ (int ivalue);
        LNumber& operator/=(int ivalue);
        LNumber& operator/ (long long int lvalue);
        LNumber& operator/=(long long int lvalue);
        LNumber& operator/ (float fvalue);
        LNumber& operator/=(float fvalue);
        LNumber& operator/ (double dvalue);
        LNumber& operator/=(double dvalue);
        LNumber& operator/ (LNumber& other);
        LNumber& operator/=(LNumber& other);

        //comparators
        bool operator==(LNumber& other);
        bool operator!=(LNumber& other);
        bool operator<(LNumber& other);
        bool operator<=(LNumber& other);
        bool operator>(LNumber& other);
        bool operator>=(LNumber& other);

        //shift operators
        LNumber& operator<< (int s);
        LNumber& operator<<=(int s);
        LNumber& operator<< (long long int s);
        LNumber& operator<<=(long long int s);
        LNumber& operator>> (int s);
        LNumber& operator>>=(int s);
        LNumber& operator>> (long long int s);
        LNumber& operator>>=(long long int s);

        //setters
        LNumber& setinf();
        LNumber& setnan();
        LNumber& set0();
        LNumber& setPrecision(unsigned int prec);
        LNumber& setMiniumPrecision(unsigned int prec);
        LNumber& setMaximumPrecision(unsigned int prec);

        /** negates the number and returns it self */
        LNumber& negate();
        /** gives the fractional part (i.e. everything after the decimal point) as a new number */
        LNumber& fract();
    };

    /** checks, whether a number is zero or not */
    bool is0(LMath::LNumber& number);

    //more basic math
    LNumber& operator+(int lhs, LNumber& rhs);
    LNumber& operator+(long long int lhs, LNumber& rhs);
    LNumber& operator+(float lhs, LNumber& rhs);
    LNumber& operator+(double lhs, LNumber& rhs);
    LNumber& operator-(int lhs, LNumber& rhs);
    LNumber& operator-(long long int lhs, LNumber& rhs);
    LNumber& operator-(float lhs, LNumber& rhs);
    LNumber& operator-(double lhs, LNumber& rhs);
    LNumber& operator*(int lhs, LNumber& rhs);
    LNumber& operator*(long long int lhs, LNumber& rhs);
    LNumber& operator*(float lhs, LNumber& rhs);
    LNumber& operator*(double lhs, LNumber& rhs);
    LNumber& operator/(int lhs, LNumber& rhs);
    LNumber& operator/(long long int lhs, LNumber& rhs);
    LNumber& operator/(float lhs, LNumber& rhs);
    LNumber& operator/(double lhs, LNumber& rhs);

    // *************************
    // **** Complex Numbers ****
    // *************************

    class LComplex {
    private:
        LNumber* re;
        LNumber* im;
    public:
        LComplex();
        LComplex(int r, int i, unsigned int prec);
        LComplex(long long int r, long long int i, unsigned int prec);
        LComplex(float r, float i, unsigned int prec);
        LComplex(double r, double i, unsigned int prec);
        LComplex(LNumber& r, LNumber& i);
        LComplex(LComplex &other);
        ~LComplex();
        LComplex& operator=(LNumber &other);
        LComplex& operator=(LComplex &other);
        LNumber& real();
        LNumber& imag();
        friend std::ostream& operator<<(std::ostream& os, LComplex& lc);
        unsigned int length();
        void set0();
        void setinf();
        void setnan();
        void negate();

        operator std::complex<float>();
        operator std::complex<double>();

        LComplex& operator+(LNumber &other);
        LComplex& operator+(LComplex &other);
        LComplex& operator+=(LNumber &other);
        LComplex& operator+=(LComplex &other);
        LComplex& operator-();
        LComplex& operator-(LNumber &other);
        LComplex& operator-(LComplex &other);
        LComplex& operator-=(LNumber &other);
        LComplex& operator-=(LComplex &other);
        LComplex& operator*(LNumber &other);
        LComplex& operator*(LComplex &other);
        LComplex& operator*=(LNumber &other);
        LComplex& operator*=(LComplex &other);
        LComplex& operator/(LNumber &other);
        LComplex& operator/(LComplex &other);
        LComplex& operator/=(LNumber &other);
        LComplex& operator/=(LComplex &other);
    };

    bool is0(LComplex& z);
    LComplex& operator/(LNumber& lnum, LComplex& cplx);
}

namespace std {

    int isinf(LMath::LNumber& number);
    bool isnan(LMath::LNumber& number);
    LMath::LNumber& abs(LMath::LNumber& number);

    bool isinf(LMath::LComplex& number);
    bool isnan(LMath::LComplex& number);
    LMath::LNumber& abs(LMath::LComplex& number);

}

#endif /* LNUMBER_LNUMBER_H_ */
