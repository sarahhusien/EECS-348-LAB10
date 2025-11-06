#include "cal.hpp"
#include <cctype>
#include <string>

static void trmInt(std::string& s) {
    size_t i = 0;
    while (i + 1 < s.size() && s[i] == '0') ++i;
    if (i > 0) s.erase(0, i);
    if (s.empty()) s = "0";
}

static void trmFr(std::string& s) {
    while (!s.empty() && s.back() == '0') s.pop_back();
}

struct Num {
    bool neg;
    std::string I;
    std::string F;
};

bool chkDbl(const std::string& s) {
    if (s.empty()) return false;
    size_t i = 0;
    if (s[i] == '+' || s[i] == '-') {
        ++i;
        if (i == s.size()) return false;
    }
    if (i >= s.size() || !std::isdigit(static_cast<unsigned char>(s[i]))) return false;
    size_t st = i;
    while (i < s.size() && std::isdigit(static_cast<unsigned char>(s[i]))) ++i;
    size_t len = i - st;
    if (len == 0) return false;
    if (i == s.size()) return true;
    if (s[i] == '.') {
        ++i;
        size_t fs = i;
        while (i < s.size() && std::isdigit(static_cast<unsigned char>(s[i]))) ++i;
        size_t fl = i - fs;
        if (fl == 0) return false;
        if (i != s.size()) return false;
        return true;
    }
    return false;
}

static Num prsNum(const std::string& s) {
    Num n;
    n.neg = false;
    n.I = "0";
    n.F = "";
    size_t i = 0;
    if (s[i] == '+' || s[i] == '-') {
        n.neg = (s[i] == '-');
        ++i;
    }
    size_t j = i;
    while (j < s.size() && std::isdigit(static_cast<unsigned char>(s[j]))) ++j;
    n.I = s.substr(i, j - i);
    if (j < s.size() && s[j] == '.') {
        size_t k = j + 1;
        while (k < s.size() && std::isdigit(static_cast<unsigned char>(s[k]))) ++k;
        n.F = s.substr(j + 1, k - (j + 1));
    }
    trmInt(n.I);
    return n;
}

static int cmpAbs(const Num& a, const Num& b) {
    if (a.I.size() != b.I.size()) return (a.I.size() < b.I.size()) ? -1 : 1;
    if (a.I != b.I) return (a.I < b.I) ? -1 : 1;
    size_t L = (a.F.size() > b.F.size()) ? a.F.size() : b.F.size();
    for (size_t t = 0; t < L; ++t) {
        char ca = (t < a.F.size()) ? a.F[t] : '0';
        char cb = (t < b.F.size()) ? b.F[t] : '0';
        if (ca != cb) return (ca < cb) ? -1 : 1;
    }
    return 0;
}

static Num addAbs(const Num& a, const Num& b) {
    Num r;
    r.neg = false;
    std::string Af = a.F, Bf = b.F;
    size_t fL = (Af.size() > Bf.size()) ? Af.size() : Bf.size();
    while (Af.size() < fL) Af.push_back('0');
    while (Bf.size() < fL) Bf.push_back('0');
    int c = 0;
    r.F = std::string(fL, '0');
    for (int x = (int)fL - 1; x >= 0; --x) {
        int d = (Af[x] - '0') + (Bf[x] - '0') + c;
        r.F[x] = char('0' + (d % 10));
        c = d / 10;
    }
    std::string Ai = a.I, Bi = b.I;
    size_t iL = (Ai.size() > Bi.size()) ? Ai.size() : Bi.size();
    while (Ai.size() < iL) Ai.insert(Ai.begin(), '0');
    while (Bi.size() < iL) Bi.insert(Bi.begin(), '0');
    r.I = std::string(iL, '0');
    for (int x = (int)iL - 1; x >= 0; --x) {
        int d = (Ai[x] - '0') + (Bi[x] - '0') + c;
        r.I[x] = char('0' + (d % 10));
        c = d / 10;
    }
    if (c > 0) r.I.insert(r.I.begin(), char('0' + c));
    return r;
}

static Num subAbs(const Num& A, const Num& B) {
    Num r;
    r.neg = false;
    std::string Af = A.F, Bf = B.F;
    size_t fL = (Af.size() > Bf.size()) ? Af.size() : Bf.size();
    while (Af.size() < fL) Af.push_back('0');
    while (Bf.size() < fL) Bf.push_back('0');
    int br = 0;
    r.F = std::string(fL, '0');
    for (int x = (int)fL - 1; x >= 0; --x) {
        int da = (Af[x] - '0') - br;
        int db = (Bf[x] - '0');
        if (da < db) {
            da += 10;
            br = 1;
        } else br = 0;
        int d = da - db;
        r.F[x] = char('0' + d);
    }
    std::string Ai = A.I, Bi = B.I;
    size_t iL = (Ai.size() > Bi.size()) ? Ai.size() : Bi.size();
    while (Ai.size() < iL) Ai.insert(Ai.begin(), '0');
    while (Bi.size() < iL) Bi.insert(Bi.begin(), '0');
    r.I = std::string(iL, '0');
    for (int x = (int)iL - 1; x >= 0; --x) {
        int da = (Ai[x] - '0') - br;
        int db = (Bi[x] - '0');
        if (da < db) {
            da += 10;
            br = 1;
        } else br = 0;
        int d = da - db;
        r.I[x] = char('0' + d);
    }
    trmInt(r.I);
    return r;
}

static std::string fmtOut(Num n) {
    trmInt(n.I);
    trmFr(n.F);
    bool z = (n.I == "0" && n.F.empty());
    if (z) return "0";
    std::string out;
    if (n.neg) out.push_back('-');
    out += n.I;
    if (!n.F.empty()) {
        out.push_back('.');
        out += n.F;
    }
    return out;
}

std::string addDbl(const std::string& a, const std::string& b) {
    Num A = prsNum(a);
    Num B = prsNum(b);
    if (A.neg == B.neg) {
        Num R = addAbs(A, B);
        R.neg = A.neg;
        return fmtOut(R);
    }
    int cmp = cmpAbs(A, B);
    if (cmp == 0) return "0";
    else if (cmp > 0) {
        Num R = subAbs(A, B);
        R.neg = A.neg;
        return fmtOut(R);
    } else {
        Num R = subAbs(B, A);
        R.neg = B.neg;
        return fmtOut(R);
    }
}
