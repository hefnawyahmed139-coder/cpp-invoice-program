#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include <vector>
using namespace std;

int main()
{
    int x;
    char ch;
    do {
        cout << "Enter the number of items: ";
        cin >> x;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        vector<string> name(x);
        vector<double> qty(x), price(x);

        for (int i = 0; i < x; i++)
        {
            cout << "Enter the name of the " << i + 1 << " item: ";
            getline(cin, name[i]);
            cout << "Enter the quantity of the " << i + 1 << " item: ";
            cin >> qty[i];
            cout << "Enter the price of the " << i + 1 << " item: ";
            cin >> price[i];
            cout << endl;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cout << endl;

        cout << left << setw(12) << "item";
        cout << setw(7) << "Qty";
        cout << setw(7) << "Price";
        cout << setw(7) << "Total" << endl;

        cout << "--------------------------------------" << endl;

        for (int i = 0; i < x; i++)
        {
            cout << left << setw(12) << name[i];
            cout << setw(7) << fixed << setprecision(2) << qty[i];
            cout << setw(7) << fixed << setprecision(2) << price[i];
            cout << setw(7) << fixed << setprecision(2) << (qty[i] * price[i]) << endl;
        }

        cout << "--------------------------------------------------------" << endl;
        double sum = 0;
        for (int i = 0; i < x; i++) {
            sum += qty[i] * price[i];
        }
        cout << setw(26) << "Sum: " << fixed << setprecision(2) << sum << endl << endl;

        cout << "--------------------------------------------------------" << endl;

        cout << right << setw(56) << "THANK YOU FOR USING MY PROGRAM" << endl;
        cout << right << setw(35) << "MADE BY:  " << "Abo_nasser1938" << endl;

        cout << "Do you want to run the program again? (y/n): ";
        cin >> ch;

    } while (ch == 'y' || ch == 'Y');

    cout << "\nPress Enter to close...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
    return 0;
}
