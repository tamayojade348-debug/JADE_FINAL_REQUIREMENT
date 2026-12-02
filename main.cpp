#include <iostream>

using namespace std;

const int F = 2, S = 6, L = 16;

int main() {

    int occ[2][6], vt[2][6], tin[2][6], served = 0, ch = 0, i = 0;
    char pl[2][6][16];
    double rev = 0.0;
    do {
        int j = 0;
        do {
            occ[i][j] = vt[i][j] = tin[i][j] = 0;
            pl[i][j][0] = '\0';
            j++;
        } while (j < S);
        i++;
    } while (i < F);
    do {
        cout << "\n =============================="
             << "\n|     PARKING GARAGE MENU      |"
             << "  \n ==============================\n"
             << "1. Check-In Vehicle\n"
             << "2. Check-Out Vehicle\n"
             << "3. View Parking Status\n"
             << "4. View Daily Revenue\n"
             << "5. Exit Program\n"
             << "------------------------------\n"
             << "Select option (1-5): ";
        cin >> ch;
        if (cin.fail()) {
            cin.clear();
            char bad = '\0';
            do {
                cin.get(bad);
            } while (cin.good() && bad != '\n');
            ch = 0;
            cout << "Invalid input. Please enter a number from 1 to 5.\n";
            continue;
        }
        switch (ch) {
            case 1: {
                char p[L];
                int t = 0, in_t = 0, k = 0, dup = 0, fi = 0, af = -1, as = -1;
                cout << "Enter Plate number: "; cin >> p;
                char extra = '\0';
                do { cin.get(extra); } while (cin.good() && extra != '\n');
                do {
                    if (p[k] >= 'a' && p[k] <= 'z') p[k] = p[k] - 'a' + 'A';
                    k++;
                } while (p[k] != '\0' && k < L - 1);
                p[k] = '\0';
                do {
                    int sj = 0;
                    do {
                        if (occ[fi][sj] == 1) {
                            int m = 0, eq = 1;
                            do {
                                if (p[m] != pl[fi][sj][m]) eq = 0;
                                if (p[m] == '\0' || pl[fi][sj][m] == '\0') break;
                                m++;
                            } while (m < L);
                            if (eq == 1 && p[m] == pl[fi][sj][m]) dup = 1;
                        }
                        sj++;
                    } while (sj < S);
                    fi++;
                } while (fi < F);
                if (dup == 1) { cout << "Already parked.\n"; break; }
                fi = 0;
                do {
                    int sj = 0;
                    do {
                        if (occ[fi][sj] == 0 && af == -1) {
                            af = fi;
                            as = sj;
                        }
                        sj++;
                    } while (sj < S);
                    fi++;
                } while (fi < F);
                if (af == -1) { cout << "Garage full.\n"; break; }
                int valid_t = 0;
                do {
                    cout << " 1. Motorcycle (PHP 20 for 1st 1h)\n 2. Car        (PHP 50 for 1st 1h)\n 3. Truck      (PHP 80 for 1st 1h)\n Enter Vehicle Type: ";
                    cin >> t;
                    if (cin.fail()) {
                        cin.clear();
                        char bad = '\0';
                        do { cin.get(bad); } while (cin.good() && bad != '\n');
                        cout << "Invalid input. Enter 1, 2, or 3.\n";
                    } else {
                        switch (t) {
                            case 1: case 2: case 3:
                                valid_t = 1;
                                break;
                            default:
                                cout << "Invalid choice. Enter 1, 2, or 3.\n";
                                break;
                        }
                    }
                } while (valid_t == 0);
                int valid_in = 0;
                do {
                    cout << "In HHMM (12:30 = 1230): ";
                    cin >> in_t;
                    if (cin.fail()) {
                        cin.clear();
                        char bad = '\0';
                        do { cin.get(bad); } while (cin.good() && bad != '\n');
                        cout << "Invalid input. Enter numbers only (e.g., 1230).\n";
                    } else if (in_t < 0 || (in_t / 100) > 23 || (in_t % 100) > 59) {
                        cout << "Invalid HHMM time (hours 0-23, minutes 0-59).\n";
                    } else {
                        valid_in = 1;
                    }
                } while (valid_in == 0);
                occ[af][as] = 1; vt[af][as] = t; tin[af][as] = in_t;
                int c = 0;
                do { pl[af][as][c] = p[c]; c++; } while (p[c - 1] != '\0' && c < L);
                pl[af][as][L - 1] = '\0';
                cout << "Auto-assigned [" << pl[af][as] << "] to F" << (af + 1) << " S" << (as + 1) << ".\n";
                break;
            }
            case 2: {
                char p[L];
                int out_t = 0, ff = -1, fs = -1, k = 0, fi = 0;
                cout << "Enter Plate number: "; cin >> p;
                char extra = '\0';
                do { cin.get(extra); } while (cin.good() && extra != '\n');
                do {
                    if (p[k] >= 'a' && p[k] <= 'z') p[k] = p[k] - 'a' + 'A';
                    k++;
                } while (p[k] != '\0' && k < L - 1);
                p[k] = '\0';
                do {
                    int sj = 0;
                    do {
                        if (occ[fi][sj] == 1) {
                            int m = 0, eq = 1;
                            do {
                                if (p[m] != pl[fi][sj][m]) eq = 0;
                                if (p[m] == '\0' || pl[fi][sj][m] == '\0') break;
                                m++;
                            } while (m < L);
                            if (eq == 1 && p[m] == pl[fi][sj][m]) { ff = fi; fs = sj; }
                        }
                        sj++;
                    } while (sj < S);
                    fi++;
                } while (fi < F);
                if (ff != -1) {
                    int valid_out = 0;
                    do {
                        cout << "Out HHMM (12:30 = 1230): ";
                        cin >> out_t;
                        if (cin.fail()) {
                            cin.clear();
                            char bad = '\0';
                            do { cin.get(bad); } while (cin.good() && bad != '\n');
                            cout << "Invalid input. Enter numbers only (e.g., 1230).\n";
                        } else if (out_t < 0 || (out_t / 100) > 23 || (out_t % 100) > 59) {
                            cout << "Invalid HHMM time (hours 0-23, minutes 0-59).\n";
                        } else {
                            valid_out = 1;
                        }
                    } while (valid_out == 0);
                    int diff = ((out_t / 100) * 60 + out_t % 100) - ((tin[ff][fs] / 100) * 60 + tin[ff][fs] % 100);
                    if (diff < 0) diff = 0;
                    int hr = (diff + 59) / 60;
                    if (hr < 1) hr = 1;
                    double br = (vt[ff][fs] == 1) ? 20.0 : ((vt[ff][fs] == 3) ? 80.0 : 50.0), fee = 0.0;
                    switch (hr) {
                        case 1: fee = br; break;
                        case 2: case 3: fee = br + (hr - 1) * (br * 0.75); break;
                        default: fee = br + 2 * (br * 0.75) + (hr - 3) * (br * 0.50); break;
                        }
                    served++; rev += fee;
                    cout << "Plate number: " << pl[ff][fs] << " | Hrs: " << hr << " | Fee: PHP " << fee << "\n";
                    occ[ff][fs] = vt[ff][fs] = tin[ff][fs] = 0; pl[ff][fs][0] = '\0';
                } else cout << "Not found.\n";
                break;
            }
            case 3: {
                int fi = 0;
                do {
                    int sj = 0;
                    do {
                        cout << "F" << (fi + 1) << "S" << (sj + 1) << ": ";
                        if (occ[fi][sj] == 1) cout << pl[fi][sj] << " T" << vt[fi][sj] << " In:" << tin[fi][sj] << "\n";
                        else cout << "FREE\n";
                        sj++;
                    } while (sj < S);
                    fi++;
                } while (fi < F);
                break;
            }
            case 4: cout << "Served: " << served << " | Revenue: PHP " << rev << "\n"; break;
            case 5: cout << "Bye.\n"; break;
            default: cout << "Invalid.\n"; break;
        }
    } while (ch != 5);
    return 0;
}
