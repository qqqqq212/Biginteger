#include <iostream>
#include <cmath>
#include <cstring>
#include <compare>

class Bigint {
    private:
        size_t size = 0;
        bool sign = true;
        size_t capacity = 0;
        char *digits = nullptr;
        size_t nodigits = 0;
        const int cbase = 10;

        void allocate(size_t newcapacity){
            capacity = newcapacity;
            char* newdigits = new char[newcapacity + 1];
            delete[] digits;
            digits = newdigits;
        }
        int comparemodul(const Bigint& other) const{
            if (nodigits > other.nodigits){
                return 1;
            }
            if (nodigits < other.nodigits){
                return -1;
            }
            for (size_t i = nodigits; i > 0; --i){
                if (digits[i - 1] > other.digits[i - 1]){
                    return 1;
                }
                if (digits[i - 1] < other.digits[i - 1]){
                    return -1;
                }
            }
            return 0;
        }
        void tobigint(const char *str){
            if (str == nullptr || str[0] == '\0'){
                nodigits = 0;
                sign = true;
                allocate(nodigits);
            }
            size_t len = strlen(str);
            nodigits = len;
            sign = true;
            if (str[0] == '-'){
                sign = false;
                --nodigits;
            }
            allocate(nodigits);

            for (size_t i = 0; i < nodigits; ++i) {
                char c = str[len - 1 - i];
                if (c >= '0' && c <= '9'){
                    digits[i] = c - '0';
                }
                else{
                    nodigits = 0;
                    sign = true;
                }
            }
            while (nodigits > 0 && digits[nodigits - 1] == 0){
                nodigits--;
            }
            if (nodigits == 0){
                sign = true;
            }
        }
    public:
        Bigint(const char *str = nullptr) {
            tobigint(str);
        }

        ~Bigint() {
            delete[] digits;
        }
        Bigint(const Bigint& other) {
            sign = other.sign;
            nodigits = other.nodigits;
            allocate(nodigits);
            for (size_t i = 0; i < nodigits; ++i){
                digits[i] = other.digits[i];
            }
        }
        Bigint& operator=(const Bigint& other) {
            if (this == &other){
                return *this;
            }
            sign = other.sign;
            nodigits = other.nodigits;
            allocate(nodigits);
            for (size_t i = 0; i < nodigits; ++i){
                digits[i] = other.digits[i];
            }
            return *this;
        }
        Bigint allocatebigint(size_t capacity){
            Bigint ret;
            ret.allocate(capacity);
            for (size_t i = 0; i < capacity; ++i){
                ret.digits[i] = 0;
            }
            ret.nodigits = capacity;
            ret.sign = true;
            return ret;
        }
        Bigint strbigint(const char *str){
            if (str == nullptr || str[0] == '\0'){
                return allocatebigint(0);
            }
            size_t len = strlen(str);
            bool sign = true;
            size_t start = 0;
            if (str[0] == '-'){
                sign = false;
                start = 1;
            }
            size_t n = len - start;
            if (n == 0){
                return allocatebigint(0);
            }
            Bigint ret = allocatebigint(n);
            for (size_t i = 0; i < n; ++i){
                char c = str[len - 1 - i];
                if (c < '0' || c > '9'){
                    return allocatebigint(0);
                }
                ret.digits[i] = c - '0';
            }
            while (ret.nodigits > 0 && ret.digits[ret.nodigits - 1] == 0){
                ret.nodigits--;
            }
            ret.sign = sign;
            if (ret.nodigits == 0){
                ret.sign = true;
            }
            return ret;
        }
        Bigint newbigint(int i){
            bool sign = true;
            long long n = i;
            if (n < 0){
                sign = false;
                n = -n;
            }

            Bigint ret = newpositivebigint(static_cast<size_t>(n));
            ret.sign = sign;
            return ret;
        }
        Bigint newpositivebigint(size_t i) {
            size_t copy = i;
            size_t count = 0;
            while (copy > 0){
                count++;
                copy /= 10;
            }
            Bigint ret = allocatebigint(count);
            size_t iq = 0;
            while (iq < count)
            {
                ret.digits[iq] = static_cast<char>(i % 10);
                i /= 10;
                iq++;
            }
            return ret;
        }

        std::string ToString() const {
            if (nodigits == 0) {
                return "0";
            }
            std::string end;
            if (!sign) {
                end += '-';
            }
            for (size_t i = nodigits; i > 0; --i) {
                end += static_cast<char>('0' + digits[i - 1]);
            }
            return end;
        }
        bool operator==(const Bigint& other) const {
            if (sign != other.sign){
                return false;
            }
            return comparemodul(other) == 0;
        }
        std::strong_ordering operator<=>(const Bigint& other) const {
            std::strong_ordering ans = std::strong_ordering::equal;
            if (sign != other.sign){
                if (sign){
                    ans = std::strong_ordering::greater;
                }
                else{
                    ans = std::strong_ordering::less;
                }
            }
            else{
                int quv = 0;
                if (nodigits > other.nodigits){
                    quv = 1;
                }
                else if (nodigits < other.nodigits){
                    quv = -1;
                }
                else{
                    for (size_t i = nodigits; i > 0; --i){
                        if (digits[i - 1] > other.digits[i - 1]){
                            quv = 1;
                            break;
                        }
                        if (digits[i - 1] < other.digits[i - 1]){
                            quv = -1;
                            break;
                        }
                    }
                }
                if (!sign){
                    quv = -quv;
                }
                if (quv > 0){
                    ans = std::strong_ordering::greater;
                }
                else if (quv < 0){
                    ans = std::strong_ordering::less;
                }
            }
            return ans;
        }
        Bigint operator/(const Bigint& other) const {
            Bigint a(*this);
            a.sign = true;
            Bigint b(other);
            b.sign = true;
            Bigint q;
            Bigint r;
            for (size_t i = a.nodigits; i > 0; --i) {
                r = r * Bigint(cbase) + Bigint(static_cast<int>(a.digits[i - 1]));
                int left = 0;
                int right = cbase - 1;
                while (left < right) {
                    int md = (left + right + 1) / 2;
                    if (b * Bigint(md) <= r) {
                        left = md;
                    } else {
                        right = md - 1;
                    }
                }
                r = r - b * Bigint(left);
                q = q * Bigint(cbase) + Bigint(left);
            }
            q.sign = true;
            if (sign != other.sign && q.nodigits != 0) {
                q.sign = false;
            }
            return q;
        }
        }
        Bigint operator+(const Bigint& other) const {
            if (sign != other.sign){
                Bigint wex = other;
                wex.sign = sign;
                return *this - wex;
            }
            Bigint ret;
            size_t mxdigits = nodigits;
            if (other.nodigits > mxdigits){
                mxdigits = other.nodigits;
            }
            ret.allocate(mxdigits + 1);
            int piv = 0;
            for (size_t i = 0; i < mxdigits; ++i){
                int sum = piv;
                if (i < nodigits){
                    sum += digits[i];
                }
                if (i < other.nodigits){
                    sum += other.digits[i];
                }
                ret.digits[i] = sum % cbase;
                piv = sum / cbase;
            }
            ret.nodigits = mxdigits;
            if (piv > 0){
                ret.digits[mxdigits] = piv;
                ret.nodigits++;
            }
            ret.sign = sign;
            if (ret.nodigits == 0){
                ret.sign = true;
            }
            return ret;
        }
        Bigint operator-(const Bigint& other) const {
            if (sign != other.sign){
                Bigint wex = other;
                wex.sign = sign;
                return *this + wex;
            }
            int quv = 0;
            if (nodigits > other.nodigits){
                quv = 1;
            }
            else if (nodigits < other.nodigits){
                quv = -1;
            }
            else{
                for (size_t i = nodigits; i > 0; --i){
                    if (digits[i - 1] > other.digits[i - 1]){
                        quv = 1;
                        break;
                    }
                    if (digits[i - 1] < other.digits[i - 1]){
                        quv = -1;
                        break;
                    }
                }
            }
            if (quv == 0){
                return Bigint();
            }
            if (quv < 0){
                Bigint res = other - *this;
                res.sign = !res.sign;
                return res;
            }

            Bigint ret;
            ret.allocate(nodigits);
            int piv = 0;
            for (size_t i = 0; i < nodigits; ++i){
                int a = digits[i] - piv;
                int b = 0;
                if (i < other.nodigits){
                    b = other.digits[i];
                }
                if (a < b){
                    a += cbase;
                    piv = 1;
                }
                else{
                    piv = 0;
                }
                ret.digits[i] = a - b;
            }
            ret.nodigits = nodigits;
            while (ret.nodigits > 0 && ret.digits[ret.nodigits - 1] == 0){
                ret.nodigits--;
            }
            ret.sign = sign;
            if (ret.nodigits == 0){
                ret.sign = true;
            }
            return ret;
        }
        Bigint operator%(const Bigint& other) const {
            Bigint q = *this / other;
            return *this - q * other;
        }
        Bigint operator*(const Bigint& other) const {
            Bigint ret;
            size_t mxdigits = nodigits + other.nodigits;
            ret.allocate(mxdigits);
            for (size_t i = 0; i < mxdigits; ++i){
                ret.digits[i] = 0;
            }
            for (size_t i = 0; i < nodigits; ++i){
                int piv = 0;
                for (size_t j = 0; j < other.nodigits; ++j){
                    int war = ret.digits[i + j] + digits[i] * other.digits[j] + piv;
                    ret.digits[i + j] = war % cbase;
                    piv = war / cbase;
                }
                ret.digits[i + other.nodigits] = piv;
            }
            ret.nodigits = mxdigits;
            while (ret.nodigits > 0 && ret.digits[ret.nodigits - 1] == 0){
                ret.nodigits--;
            }
            ret.sign = (sign == other.sign);
            if (ret.nodigits == 0){
                ret.sign = true;
            }
            return ret;
        }
                Bigint operator+() const {
            return *this;
        }

        Bigint operator-() const {
            Bigint ret(*this);
            if (ret.nodigits != 0){
                ret.sign = !ret.sign;
            }
            return ret;
        }

        Bigint& operator++() {
            *this = *this + newbigint(1);
            return *this;
        }

        Bigint operator++(int) {
            Bigint before(*this);
            ++(*this);
            return before;
        }

        Bigint& operator--() {
            *this = *this - newbigint(1);
            return *this;
        }

        Bigint operator--(int) {
            Bigint before(*this);
            --(*this);
            return before;
        }
        explicit operator bool() const {
            return nodigits != 0;
        }
        Bigint operator"" _bi(const char* digits) {
            return Bigint(digits);
        }

        Bigint operator"" _bi(const char* str, std::size_t) {
            return Bigint(str);
        }

        Bigint(int64_t i) {
            uint64_t n;
            if (i < 0) {
                n = 0 - static_cast<uint64_t>(i);
            } else {
                n = static_cast<uint64_t>(i);
            }
            *this = newpositivebigint(n);
            if (i < 0 && nodigits != 0) {
                sign = false;
            }
        }

        Bigint(uint64_t u) {
            *this = newpositivebigint(u);
        }
        std::istream& operator>>(std::istream& goto, Bigint& vl) {
            std::string s;
            goto >> s;

            bool k = true;
            for (size_t i = 0; i < s.size(); ++i) {
                if (i == 0 && s[i] == '-') {
                    continue;
                }
                if (s[i] < '0' || s[i] > '9') {
                    k = false;
                }
            }

            if (k && s != "" && s != "-") {
                vl = Bigint(s);
            }
            return goto;
        }
        std::ostream& operator<<(std::ostream& qw, const Bigint& vl) {
            qw << vl.ToString();
            return qw;
}


};
