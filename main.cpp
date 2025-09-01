#include <bits/stdc++.h>
#include "json.hpp"

using json = nlohmann::json;
using namespace std;

long long convert_to_decimal(const string &value, int base)
{
    long long result = 0;
    for (char c : value)
    {
        if (!isalnum(static_cast<unsigned char>(c)))
            throw runtime_error("Invalid character in value: " + value);

        int digit;
        if (isdigit(static_cast<unsigned char>(c)))
            digit = c - '0';
        else if (isalpha(static_cast<unsigned char>(c)))
            digit = toupper(c) - 'A' + 10;
        else
            throw runtime_error("Invalid digit in value: " + value);

        if (digit >= base)
        {
            throw runtime_error("Digit out of range for base " + to_string(base));
        }

        result = result * base + digit;
    }
    return result;
}

vector<double> polynomial_from_roots(const vector<long long> &roots)
{
    vector<double> coeffs = {1.0};

    for (long long r : roots)
    {
        vector<double> new_coeffs(coeffs.size() + 1, 0.0);
        for (size_t i = 0; i < coeffs.size(); i++)
        {
            new_coeffs[i] += coeffs[i];
            new_coeffs[i + 1] -= coeffs[i] * r;
        }
        coeffs = new_coeffs;
    }

    for (double &c : coeffs)
    {
        if (fabs(c - round(c)) < 1e-9)
        {
            c = round(c);
        }
    }
    return coeffs;
}

vector<long long> process_json_input(const string &json_str)
{
    try
    {
        json data = json::parse(json_str);
        vector<long long> roots;

        for (json::iterator it = data.begin(); it != data.end(); ++it)
        {
            const string key = it.key();
            const json &val = it.value();

            if (key == "keys")
                continue;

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

            long long decimal_value = convert_to_decimal(value, base);
            roots.push_back(decimal_value);
        }

        if (roots.empty())
        {
            throw runtime_error("No roots found in JSON.");
        }

        return roots;
    }
    catch (json::parse_error &e)
    {
        throw runtime_error("Invalid JSON format.");
    }
    catch (exception &e)
    {
        throw;
    }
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
            stringstream buffer;
            buffer << file.rdbuf();
            json_str = buffer.str();
        }
        else
        {
            cout << "Enter JSON input:" << endl;
            string line;
            while (getline(cin, line))
            {
                json_str += line;
            }
        }

        vector<long long> roots = process_json_input(json_str);
        vector<double> coeffs = polynomial_from_roots(roots);

        cout << "Roots: ";
        for (long long r : roots)
            cout << r << " ";
        cout << endl;

        cout << "Polynomial Coefficients: ";
        for (double c : coeffs)
            cout << c << " ";
        cout << endl;
    }
    catch (exception &e)
    {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    return 0;
}
