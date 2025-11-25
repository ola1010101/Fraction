#include <iostream>
#include <cmath>

class Integer {
public:
    Integer() :Integer(false, 0u) {}
    Integer(bool sign, unsigned units) :sign_(sign), units_(units) {}
    Integer(int number) {
        if (number < 0) {
            sign_ = true;
            units_ = ::abs(number);
        }
        else {
            sign_ = false;
            units_ = number;
        }
    }

    bool GetSign()const { return sign_; }
    unsigned GetUnits() const { return units_; }

    void SetSign(bool sign) {
        this->sign_ = sign;
    }

    void SetUnits(unsigned units) {
        units_ = units;
    }

    bool isOdd()const {
        return bool(units_ % 2 == 1);
    }

    bool IsEven()const {
        return !isOdd();
    }

    bool IsPositive()const {
        return !sign_;
    }

    bool IsNegative()const {
        return sign_;
    }

    bool IsPrime()const {
        if (sign_) return false;
        if (units_ <= 1) return false;
        if (units_ == 2) return true;
        if (units_ % 2 == 0) return false;

        for (size_t i = 3; i <= sqrt(units_); i += 2) {
            if (units_ % i == 0) {
                return false;
            }
        }
        return true;
    }

    Integer Summ(Integer obj)const {
        Integer result;
        if (obj.sign_ == sign_) {
            result.sign_ = sign_;
            result.SetUnits(this->GetUnits() + obj.GetUnits());
        }
        else if (obj.units_ > units_) {
            result.units_ = obj.units_ - units_;
            result.sign_ = obj.sign_;
        }
        else {
            result.units_ = units_ - obj.units_;
            result.sign_ = sign_;
        }
        return result;
    }

    Integer Subtract(Integer obj) const {
        Integer temp(obj);
        temp.sign_ = !temp.sign_; 
        return this->Summ(temp);
    }

    Integer Multiply(Integer obj) const {
        Integer result;
        result.units_ = this->units_ * obj.units_;
        result.sign_ = (this->sign_ != obj.sign_); 
        return result;
    }

    Integer Divide(Integer obj) const {
        if (obj.units_ == 0) {
            throw std::invalid_argument("Division by zero");
        }

        Integer result;
        result.units_ = this->units_ / obj.units_;
        result.sign_ = (this->sign_ != obj.sign_);
        return result;
    }


    int ToInt() const {
        int result = units_;
        return sign_ ? -result : result;
    }

   
    bool IsDivisibleBy(Integer obj) const {
        if (obj.units_ == 0) return false;
        return (units_ % obj.units_ == 0);
    }

   
    Integer GCD(Integer obj) const {
        unsigned a = this->units_;
        unsigned b = obj.units_;

        while (b != 0) {
            unsigned temp = b;
            b = a % b;
            a = temp;
        }

        return Integer(false, a);
    }

    
    Integer LCM(Integer obj) const {
        if (units_ == 0 || obj.units_ == 0) {
            return Integer(0);
        }

        unsigned gcd = this->GCD(obj).GetUnits();
        unsigned lcm = (units_ * obj.units_) / gcd;

        return Integer(false, lcm);
    }

   
    Integer operator+(const Integer& other) const { return Summ(other); }
    Integer operator-(const Integer& other) const { return Subtract(other); }
    Integer operator*(const Integer& other) const { return Multiply(other); }
    Integer operator/(const Integer& other) const { return Divide(other); }

private:
    bool sign_;
    unsigned units_;
};

class Fraction {
public:
    Fraction() : numerator_(0), denominator_(1) {}
    Fraction(Integer num, Integer den) : numerator_(num), denominator_(den) {
        if (denominator_.GetUnits() == 0) {
            throw std::invalid_argument("Denominator cannot be zero");
        }
        Simplify();
    }
    Fraction(int num, int den) : numerator_(num), denominator_(den) {
        if (denominator_.GetUnits() == 0) {
            throw std::invalid_argument("Denominator cannot be zero");
        }
        Simplify();
    }

    Integer GetNumerator() const { return numerator_; }
    Integer GetDenominator() const { return denominator_; }

 
    Fraction Summ(Fraction other) const {
        Integer common_denominator = denominator_.LCM(other.denominator_);

        Integer num1 = numerator_.Multiply(common_denominator.Divide(denominator_));
        Integer num2 = other.numerator_.Multiply(common_denominator.Divide(other.denominator_));

        Integer result_numerator = num1.Summ(num2);

        return Fraction(result_numerator, common_denominator);
    }

   
    Fraction Subtract(Fraction other) const {
        Integer common_denominator = denominator_.LCM(other.denominator_);

        Integer num1 = numerator_.Multiply(common_denominator.Divide(denominator_));
        Integer num2 = other.numerator_.Multiply(common_denominator.Divide(other.denominator_));

        Integer result_numerator = num1.Subtract(num2);

        return Fraction(result_numerator, common_denominator);
    }

    
    Fraction Multiply(Fraction other) const {
        Integer result_numerator = numerator_.Multiply(other.numerator_);
        Integer result_denominator = denominator_.Multiply(other.denominator_);

        return Fraction(result_numerator, result_denominator);
    }

   
    Fraction Divide(Fraction other) const {
        Integer result_numerator = numerator_.Multiply(other.denominator_);
        Integer result_denominator = denominator_.Multiply(other.numerator_);

        return Fraction(result_numerator, result_denominator);
    }

   
    void Simplify() {
        if (numerator_.GetUnits() == 0) {
            denominator_ = Integer(1);
            return;
        }

        Integer gcd = numerator_.GCD(denominator_);

        numerator_ = numerator_.Divide(gcd);
        denominator_ = denominator_.Divide(gcd);

       
        if (denominator_.IsNegative()) {
            denominator_.SetSign(false);
            numerator_.SetSign(!numerator_.GetSign());
        }
    }

    double ToDouble() const {
        double num = numerator_.ToInt();
        double den = denominator_.ToInt();
        return num / den;
    }

    Fraction operator+(const Fraction& other) const { return Summ(other); }
    Fraction operator-(const Fraction& other) const { return Subtract(other); }
    Fraction operator*(const Fraction& other) const { return Multiply(other); }
    Fraction operator/(const Fraction& other) const { return Divide(other); }

   
    void Print() const {
        std::cout << (numerator_.GetSign() ? "-" : "") << numerator_.GetUnits();
        if (denominator_.GetUnits() != 1) {
            std::cout << "/" << denominator_.GetUnits();
        }
    }

private:
    Integer numerator_;
    Integer denominator_;
};

int main() {
    Integer var{ -15 };
    Integer val{ 12 };

    Integer res = val.Summ(var);
    std::cout << "Result of summ: ";
    std::cout << (res.GetSign() ? '-' : '+') << res.GetUnits() << "\n";

    Integer diff = val.Subtract(var);
    std::cout << "Result of subtraction: ";
    std::cout << (diff.GetSign() ? '-' : '+') << diff.GetUnits() << "\n";

    Integer prod = val.Multiply(var);
    std::cout << "Result of multiplication: ";
    std::cout << (prod.GetSign() ? '-' : '+') << prod.GetUnits() << "\n";

    Integer quot = Integer(20).Divide(Integer(5));
    std::cout << "Result of division: ";
    std::cout << (quot.GetSign() ? '-' : '+') << quot.GetUnits() << "\n";

    std::cout << "Is 15 divisible by 5? " << Integer(15).IsDivisibleBy(Integer(5)) << "\n";
    std::cout << "GCD of 15 and 12: " << Integer(15).GCD(Integer(12)).GetUnits() << "\n";
    std::cout << "LCM of 15 and 12: " << Integer(15).LCM(Integer(12)).GetUnits() << "\n";

    std::cout << "\nTesting Fraction class:\n";

    Fraction f1(1, 2);
    Fraction f2(1, 3);

    Fraction sum = f1.Summ(f2);
    std::cout << "1/2 + 1/3 = ";
    sum.Print();
    std::cout << " = " << sum.ToDouble() << "\n";

    Fraction diff_frac = f1.Subtract(f2);
    std::cout << "1/2 - 1/3 = ";
    diff_frac.Print();
    std::cout << " = " << diff_frac.ToDouble() << "\n";

    Fraction prod_frac = f1.Multiply(f2);
    std::cout << "1/2 * 1/3 = ";
    prod_frac.Print();
    std::cout << " = " << prod_frac.ToDouble() << "\n";

    Fraction quot_frac = f1.Divide(f2);
    std::cout << "1/2 / 1/3 = ";
    quot_frac.Print();
    std::cout << " = " << quot_frac.ToDouble() << "\n";

    return 0;
}