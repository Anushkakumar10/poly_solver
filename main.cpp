#include <bits/stdc++.h>
#include "json.hpp"

using json = nlohmann::json;
using namespace std;

const long long MOD = 1000000007LL;

static inline long long mul_mod(long long a, long long b, long long m = MOD)
{
    unsigned long long ua = (unsigned long long)((a % m + m) % m);
    unsigned long long ub = (unsigned long long)((b % m + m) % m);
    return (long long)((ua * ub) % (unsigned long long)m);
}

long long modPow(long long a, long long b, long long m = MOD)
{
    long long res = 1;
    a %= m;
    if (a < 0)
        a += m;
    while (b > 0)
    {
        if (b & 1)
            res = mul_mod(res, a, m);
        a = mul_mod(a, a, m);
        b >>= 1;
    }
    return res;
}

long long modInverse(long long a, long long m = MOD)
{
    a %= m;
    if (a < 0)
        a += m;
    return modPow(a, m - 2, m);
}

long long convert_to_decimal(const string &value, int base)
{
    long long res = 0;
    long long base_mod = ((base % MOD) + MOD) % MOD;
    for (char ch : value)
    {
        int digit;
        if (isdigit(static_cast<unsigned char>(ch)))
            digit = ch - '0';
        else if (isalpha(static_cast<unsigned char>(ch)))
            digit = tolower(ch) - 'a' + 10;
        else
            throw runtime_error("Invalid character in value: " + value);

        if (digit >= base)
            throw runtime_error("Digit out of range for base " + to_string(base));
        res = (mul_mod(res, base_mod, MOD) + digit) % MOD;
    }
    return res;
}

vector<long long> lagrange_interpolation(const vector<pair<long long, long long>> &points)
{
    int k = (int)points.size();
    if (k == 0)
        return {};
    vector<long long> coeffs(k, 0);

    for (int i = 0; i < k; ++i)
    {
        vector<long long> basis = {1};
        long long denom = 1;
        long long xi = (points[i].first % MOD + MOD) % MOD;

        for (int j = 0; j < k; ++j)
        {
            if (i == j)
                continue;
            long long xj = (points[j].first % MOD + MOD) % MOD;

            vector<long long> nb(basis.size() + 1, 0);
            for (size_t m = 0; m < basis.size(); ++m)
            {
                long long term0 = mul_mod(basis[m], (MOD - xj) % MOD, MOD);
                nb[m] = (nb[m] + term0) % MOD;
                nb[m + 1] = (nb[m + 1] + basis[m]) % MOD;
            }
            basis.swap(nb);

            denom = mul_mod(denom, (xi - xj + MOD) % MOD, MOD);
        }

        long long inv = modInverse(denom);
        long long yi = (points[i].second % MOD + MOD) % MOD;
        long long scale = mul_mod(yi, inv, MOD);

        for (size_t m = 0; m < basis.size(); ++m)
        {
            coeffs[m] = (coeffs[m] + mul_mod(basis[m], scale, MOD)) % MOD;
        }
    }

    for (long long &c : coeffs)
        if (c < 0)
            c += MOD;
    return coeffs;
}

int main(int argc, char *argv[])
{
    try
    {
        string json_str;
        if (argc > 1)
        {
            ifstream file(argv[1]);
            if (!file)
            {
                cerr << "Error: Cannot open file " << argv[1] << endl;
                return 1;
            }
            stringstream ss;
            ss << file.rdbuf();
            json_str = ss.str();
        }
        else
        {
            string line;
            while (getline(cin, line))
                json_str += line;
        }

        json data = json::parse(json_str);

        if (!data.contains("keys") || !data["keys"].contains("n") || !data["keys"].contains("k"))
        {
            throw runtime_error("JSON must contain keys.n and keys.k");
        }
        int n = data["keys"]["n"].get<int>();
        int k = data["keys"]["k"].get<int>();
        if (k <= 0)
            throw runtime_error("k must be positive");

        vector<pair<long long, long long>> points;
        points.reserve(k);

        for (json::iterator it = data.begin(); it != data.end() && (int)points.size() < k; ++it)
        {
            string key = it.key();
            if (key == "keys")
                continue;
            const json &val = it.value();

            if (!val.contains("base") || !val.contains("value"))
            {
                throw runtime_error("Each root must contain 'base' and 'value'");
            }

            int base = 10;
            if (val["base"].is_string())
            {
                base = stoi(val["base"].get<string>());
            }
            else if (val["base"].is_number_integer())
            {
                base = val["base"].get<int>();
            }
            else
            {
                throw runtime_error("Invalid 'base' type; must be string or integer");
            }

            string value = val["value"].get<string>();
            long long y = convert_to_decimal(value, base);

            long long x = 0;
            try
            {
                x = stoll(key);
            }
            catch (...)
            {
                x = (long long)points.size();
            }

            points.emplace_back(x, y);
        }

        if ((int)points.size() < k)
        {
            throw runtime_error("Not enough points to perform interpolation (need k points).");
        }

        vector<long long> coeffs = lagrange_interpolation(points);

        cout << "Polynomial Coefficients (mod " << MOD << "):" << endl;
        for (size_t i = 0; i < coeffs.size(); ++i)
        {
            if (i)
                cout << ' ';
            cout << coeffs[i];
        }
        cout << endl;
    }
    catch (const json::parse_error &e)
    {
        cerr << "Error: Invalid JSON format." << endl;
        return 1;
    }
    catch (const exception &e)
    {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    return 0;
}
