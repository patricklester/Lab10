#include <iostream>
#include <fstream>
#include <string>

struct Number {
	bool negative;
	std::string intPart;
	std::string fracPart;
};

bool isDigitChar(char c) {
	return c >= '0' && c <= '9';
}
void trimLeadingZeros(std::string &s) {
	if (s.empty()) {
	s = "0";
	return;
}
std::size_t i = 0;
while (i + 1 < s.size() && s[i] == '0') {
	++i;
}
if (i > 0) {
	s.erase(0,i);
}
if (s.empty()) {
	s = "0";
}
}
void trimTrailingZeros(std::string &s) {
	while (!s.empty() && s[s.size() - 1] == '0') {
	s.erase(s.size() - 1, 1);
}
}
bool parseDoubleString(const std::string &s, Number &out) {
	if (s.empty()) return false;
std::size_t i = 0;
bool negative = false;
if (s[i] == '+' || s[i] == '-') {
	negative = (s[i] == '-');
	i++;
	if (i == s.size()) return false;
}
bool hasDot = false;
bool hasDigitsBeforeDot = false;
bool hasDigitsAfterDot = false;

std::string intPart;
std::string fracPart;

for (; i < s.size(); ++i) {
	char c = s[i];
	if (c == '.') {
		if (hasDot) {
		return false;
	}
	hasDot =  true;
if (!hasDigitsBeforeDot) return false;
} else if (isDigitChar(c)) {
	if (!hasDot) {
		hasDigitsBeforeDot = true;
		intPart.push_back(c);
	} else {
		hasDigitsAfterDot = true;
		fracPart.push_back(c);
	}
	} else {
		return false;
	}
}

if (!hasDigitsBeforeDot) return false;
if (hasDot && !hasDigitsAfterDot) return false;
if (intPart.empty()) intPart = "0";

trimLeadingZeros(intPart);
trimTrailingZeros(fracPart);

if (intPart == "0" && fracPart.empty()) {
	negative = false;
}

out.negative = negative;
out.intPart = intPart;
out.fracPart = fracPart;
return true;
}
int compareMagnitude(const Number &a, const Number &b) {
    //compare int part length
    if (a.intPart.size() < b.intPart.size()) return -1;
    if (a.intPart.size() > b.intPart.size()) return 1;

    //same length
    if (a.intPart < b.intPart) return -1;
    if (a.intPart > b.intPart) return 1;

    //Int's equal
    std::string f1 = a.fracPart;
    std::string f2 = b.fracPart;

    std::size_t maxFrac = f1.size() > f2.size() ? f1.size() : f2.size();
    while (f1.size() < maxFrac) f1.push_back('0');
    while (f2.size() < maxFrac) f2.push_back('0');

    if (f1 < f2) return -1;
    if (f1 > f2) return 1;
    return 0;
}

//add magnitudes assuming both non negative
Number addMagnitude(const Number &a, const Number &b) {
    Number res;
    res.negative = false;

    //Frac Part
    std::string f1 = a.fracPart;
    std::string f2 = b.fracPart;
    std::size_t maxFrac = f1.size() > f2.size() ? f1.size() : f2.size();
    while (f1.size() < maxFrac) f1.push_back('0');
    while (f2.size() < maxFrac) f2.push_back('0');

    int carry = 0;
    std::string fracRes;
    if (maxFrac > 0) {
        fracRes.assign(maxFrac, '0');
        int k = static_cast<int>(maxFrac) - 1;
        for (int idx = static_cast<int>(maxFrac) - 1; idx >= 0; --idx, --k) {
            int d1 = f1[idx] - '0';
            int d2 = f2[idx] - '0';
            int sum = d1 + d2 + carry;
            carry = sum / 10;
            int digit = sum % 10;
            fracRes[k] = static_cast<char>('0' + digit);
        }
    }

    //int part
    std::string i1 = a.intPart;
    std::string i2 = b.intPart;
    std::size_t len1 = i1.size();
    std::size_t len2 = i2.size();
    std::size_t maxInt = (len1 > len2 ? len1 : len2);

    std::string intRes;
    intRes.assign(maxInt + 1, '0');
    int k = static_cast<int>(maxInt);

    int i = static_cast<int>(len1) - 1;
    int j = static_cast<int>(len2) - 1;

    while (k >= 0) {
        int d1 = (i >= 0) ? (i1[i] - '0') : 0;
        int d2 = (j >= 0) ? (i2[j] - '0') : 0;
        int sum = d1 + d2 + carry;
        carry = sum / 10;
        int digit = sum % 10;
        intRes[k] = static_cast<char>('0' + digit);
        --i;
        --j;
        --k;
    }

    //normalize
    trimLeadingZeros(intRes);
    trimTrailingZeros(fracRes);

    if (intRes.empty()) intRes = "0";
    if (intRes == "0" && fracRes.empty()) {
        res.negative = false;
    }

    res.intPart = intRes;
    res.fracPart = fracRes;
    return res;
}

//subtract magnitudes, computes |a| - |b|
Number subtractMagnitude(const Number &a, const Number &b) {
    Number res;
    res.negative = false;

    std::string f1 = a.fracPart;
    std::string f2 = b.fracPart;
    std::size_t maxFrac = f1.size() > f2.size() ? f1.size() : f2.size();
    while (f1.size() < maxFrac) f1.push_back('0');
    while (f2.size() < maxFrac) f2.push_back('0');

    int borrow = 0;
    std::string fracRes;
    if (maxFrac > 0) {
        fracRes.assign(maxFrac, '0');
        int k = static_cast<int>(maxFrac) - 1;
        for (int idx = static_cast<int>(maxFrac) - 1; idx >= 0; --idx, --k) {
            int d1 = f1[idx] - '0';
            int d2 = f2[idx] - '0';
            d1 -= borrow;
            if (d1 < d2) {
                d1 += 10;
                borrow = 1;
            } else {
                borrow = 0;
            }
            int diff = d1 - d2;
            fracRes[k] = static_cast<char>('0' + diff);
        }
    }

    std::string i1 = a.intPart;
    std::string i2 = b.intPart;
    std::size_t len1 = i1.size();
    std::size_t len2 = i2.size();
    std::size_t maxInt = (len1 > len2 ? len1 : len2);

    std::string intRes;
    intRes.assign(maxInt, '0');
    int k = static_cast<int>(maxInt) - 1;

    int i = static_cast<int>(len1) - 1;
    int j = static_cast<int>(len2) - 1;

    while (k >= 0) {
        int d1 = (i >= 0) ? (i1[i] - '0') : 0;
        int d2 = (j >= 0) ? (i2[j] - '0') : 0;
        d1 -= borrow;
        if (d1 < d2) {
            d1 += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        int diff = d1 - d2;
        intRes[k] = static_cast<char>('0' + diff);
        --i;
        --j;
        --k;
    }

    //normalize
    trimLeadingZeros(intRes);
    if (intRes.empty()) intRes = "0";
    trimTrailingZeros(fracRes);

    if (intRes == "0" && fracRes.empty()) {
        res.negative = false;
    }

    res.intPart = intRes;
    res.fracPart = fracRes;
    return res;
}

std::string numberToString(const Number &n) {
    std::string result;
    bool isZero = (n.intPart == "0" && n.fracPart.empty());
    if (n.negative && !isZero) {
        result.push_back('-');
    }
    result += n.intPart;
    if (!n.fracPart.empty()) {
        result.push_back('.');
        result += n.fracPart;
    }
    return result;
}


std::string addNumbers(const Number &a, const Number &b) {
    
    if (a.negative == b.negative) {
        Number magSum = addMagnitude(a, b);
        bool isZero = (magSum.intPart == "0" && magSum.fracPart.empty());
        magSum.negative = a.negative && !isZero;
        return numberToString(magSum);
    }

    
    int cmp = compareMagnitude(a, b);
    if (cmp == 0) {
        Number zero;
        zero.negative = false;
        zero.intPart = "0";
        zero.fracPart.clear();
        return numberToString(zero);
    }

    const Number *bigger = &a;
    const Number *smaller = &b;

    if (cmp < 0) { 
        bigger = &b;
        smaller = &a;
    }

    Number magDiff = subtractMagnitude(*bigger, *smaller);
    bool isZero = (magDiff.intPart == "0" && magDiff.fracPart.empty());
    magDiff.negative = bigger->negative && !isZero;
    return numberToString(magDiff);
}

int main() {
    std::string filename;
    std::cout << "Enter input file name: ";
    std::cin >> filename;

    std::ifstream fin(filename.c_str());
    if (!fin) {
        std::cerr << "Failed to open file: " << filename << "\n";
        return 1;
    }

    std::string s1, s2;
    while (fin >> s1 >> s2) {
        Number n1, n2;
        bool ok1 = parseDoubleString(s1, n1);
        bool ok2 = parseDoubleString(s2, n2);

        if (!ok1 || !ok2) {
            std::cout << "Invalid number(s) on line: \"" << s1
                      << "\" \"" << s2 << "\"\n";
            continue;
        }

        std::string sum = addNumbers(n1, n2);
        std::cout << s1 << " + " << s2 << " = " << sum << "\n";
    }

    return 0;
}
