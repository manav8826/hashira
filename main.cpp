#include <bits/stdc++.h>
#include "json.hpp"
#include <boost/multiprecision/cpp_int.hpp>

using json = nlohmann::json;
using boost::multiprecision::cpp_int;

struct Rational {
    cpp_int num; // numerator
    cpp_int den; 

    Rational(): num(0), den(1) {}
    Rational(const cpp_int& n): num(n), den(1) {}
    Rational(const cpp_int& n, const cpp_int& d) { set(n, d); }

    static cpp_int absInt(const cpp_int& x){ return x >= 0 ? x : -x; }

    static cpp_int gcdInt(cpp_int a, cpp_int b){
        if (a < 0) a = -a;
        if (b < 0) b = -b;
        while(b != 0){
            cpp_int r = a % b;
            a = b;
            b = r;
        }
        return a;
    }

    void normalize(){
        if (den == 0) throw std::runtime_error("Zero denominator");
        if (den < 0){ num = -num; den = -den; }
        if (num == 0){ den = 1; return; }
        cpp_int g = gcdInt(num, den);
        num /= g; den /= g;
    }

    void set(const cpp_int& n, const cpp_int& d){
        num = n; den = d;
        normalize();
    }

    static Rational add(const Rational& a, const Rational& b){
        Rational r(a.num * b.den + b.num * a.den, a.den * b.den);
        r.normalize();
        return r;
    }

    static Rational sub(const Rational& a, const Rational& b){
        Rational r(a.num * b.den - b.num * a.den, a.den * b.den);
        r.normalize();
        return r;
    }

    static Rational mul(const Rational& a, const Rational& b){
        Rational r(a.num * b.num, a.den * b.den);
        r.normalize();
        return r;
    }

    static Rational div(const Rational& a, const Rational& b){
        if (b.num == 0) throw std::runtime_error("Division by zero");
        Rational r(a.num * b.den, a.den * b.num);
        r.normalize();
        return r;
    }
};

// decode a single digit character to its numeric value (supports 0-9, a-z, A-Z)
int charToVal(char c){
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'z') return 10 + (c - 'a');
    if (c >= 'A' && c <= 'Z') return 10 + (c - 'A');
    throw std::runtime_error("Invalid digit character in value");
}

// parse string s in base 'base' to cpp_int
cpp_int parseInBase(const std::string& s, int base){
    if (base < 2 || base > 36) throw std::runtime_error("Base out of supported range [2..36]");
    cpp_int result = 0;
    for(char c: s){
        if (c == '_' || c == ' ') continue; // ignore separators if any
        int v = charToVal(c);
        if (v >= base) throw std::runtime_error("Digit out of range for base");
        result *= base;
        result += v;
    }
    return result;
}

int main(int argc, char** argv){
    try{
        // 1) Read input filename from args, default to input1.json
        std::string filename = "input1.json";
        if (argc >= 2) filename = argv[1];

        std::ifstream in(filename);
        if (!in) {
            std::cerr << "Failed to open " << filename << std::endl;
            return 1;
        }
        json J; in >> J;

        // 2) Extract n, k
        if (!J.contains("keys") || !J["keys"].contains("n") || !J["keys"].contains("k")){
            std::cerr << "Invalid JSON: missing keys.n or keys.k" << std::endl;
            return 1;
        }
        int n = J["keys"]["n"].get<int>();
        int k = J["keys"]["k"].get<int>();
        if (k < 1) {
            std::cerr << "Invalid k" << std::endl;
            return 1;
        }

        // 3) Collect (x, y) points: x is the object's key (as integer), y is decoded from base/value
        // We will store as vectors of cpp_int for arithmetic
        std::vector<cpp_int> xs, ys;
        xs.reserve(n); ys.reserve(n);

        // Iterate over all items in JSON, skipping "keys"
        for (auto it = J.begin(); it != J.end(); ++it){
            if (it.key() == "keys") continue;
            // key like "1","2","6",...
            int x = std::stoi(it.key());
            if (!it.value().contains("base") || !it.value().contains("value")){
                std::cerr << "Invalid point at key " << it.key() << std::endl;
                return 1;
            }
            std::string baseStr = it.value()["base"].get<std::string>();
            std::string valStr  = it.value()["value"].get<std::string>();

            int base = std::stoi(baseStr);
            cpp_int y = parseInBase(valStr, base);

            xs.push_back(cpp_int(x));
            ys.push_back(y);
        }

        if ((int)xs.size() < k){
            std::cerr << "Not enough points to interpolate. Have " 
                      << xs.size() << ", need " << k << std::endl;
            return 1;
        }

    )
        std::vector<cpp_int> X(xs.begin(), xs.begin()+k);
        std::vector<cpp_int> Y(ys.begin(), ys.begin()+k);

        
        for (int i = 0; i < k; ++i){
            Rational Li( cpp_int(1), cpp_int(1) ); // 1
            for (int j = 0; j < k; ++j){
                if (i == j) continue;
                cpp_int num = -X[j];
                cpp_int den =  X[i] - X[j];
                Rational term(num, den);
                Li = Rational::mul(Li, term);
            }
            Rational contrib = Rational::mul( Rational(Y[i]), Li );
            f0 = Rational::add(f0, contrib);
        }

        // After exact rational arithmetic, f0 should be an integer if the inputs are consistent
        if (f0.den != 1){
            // Try to detect if it is very close to integer (shouldn't happen in exact integer math)
            // But we will enforce exactness: if not integer, report error or print floor?
            // For this assignment, we expect an integer. Throw if not.
            std::cerr << "Result is not an integer. Got " << f0.num << "/" << f0.den << std::endl;
            return 1;
        }

        // 6) Print only c
        std::cout << f0.num << std::endl;

        return 0;
    } catch (const std::exception& ex){
        std::cerr << "Error: " << ex.what() << std::endl;
        return 1;
    }
}
