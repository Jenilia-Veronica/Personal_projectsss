#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>
using namespace std;

int main(){
    double pv, confidence, volatility, meanReturn;
    int t;

    cout << "Enter the portfolio value: ";
    cin >> pv;
    cout << "Enter the confidence level (0.90, 0.95 or 0.99): ";
    cin >> confidence;
    double z;
    if (abs(confidence - 0.90) < 1e-9)      z = 1.282;
    else if (abs(confidence - 0.95) < 1e-9) z = 1.645;
    else if (abs(confidence - 0.99) < 1e-9) z = 2.326;
    else {
        cout << "Unsupported confidence level." << endl;
        return 1;
    }
    cout << "Enter the time horizon (in days): ";
    cin >> t;
    cout << "Enter the daily volatility (as a decimal): ";
    cin >> volatility;
    cout << "Enter the daily mean return (as a decimal): ";
    cin >> meanReturn;

    if (!cin || pv <= 0 || t < 1 || t > 365 || volatility < 0) {
        cout << "Invalid input. Time horizon must be 1 to 365 days." << endl;
        return 1;
    }

    

    double varFraction = z * volatility * sqrt(t) - meanReturn * t;
    double varAmount = pv * varFraction;

    cout << fixed << setprecision(2);
    cout << "VaR (percentage): " << varFraction * 100 << "%" << endl;
    cout << "VaR (amount): Rs " << varAmount << endl;

    string dayWord = (t == 1) ? "day" : "days";
    double chance = (1 - confidence) * 100;

    cout << "There is a " << setprecision(0) << chance
         << "% chance of losing more than Rs " << setprecision(2) << varAmount
         << " over " << t << " " << dayWord << "." << endl;

    return 0;
}