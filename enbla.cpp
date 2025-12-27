#include <iostream>
#include <memory>

using namespace std;
struct Order {
    int queueID;
    string launchName;
    string foodName;
    int quantity;
    int serviceType;
    int status;
    int estPrepTime;
};

int main() {
    string menuItems[10] = {"Pasta_be_Sigo", "Key_Wet", "Pasta_be_Atklt", "Ful", "Empty", "Empty", "Empty", "Empty", "Empty", "Empty"};
    double prices[10] = {80.0, 100.0, 80.0, 60.0, 0, 0, 0, 0, 0, 0};
    unique_ptr<Order[]> queue(new Order[100]);
    int orderCount = 0;
    int nextID = 101;

    char role;
    bool running = true;

    while (running) {
        cout << "      ENBLA - AASTU FOOD SYSTEM" << endl;
        cout << "A. Student (Order/Status)\nB. Owner (Launch Management)\nX. Exit\nChoice: ";
        cin >> role;

        if (role == 'A' || role == 'a') {
            int studentAction;
            cout << "\n1. Place Order\n2. Track My Order\n3. Cancel Order\nChoice: ";
            cin >> studentAction;

            if (studentAction == 1) {
                int lChoice, fChoice, sChoice, qty;
                string selectedLaunch;
                cout << "\nSelect Launch: \n1. Kibnesh \n2. Workers \n3. KK_Green \n4. KK_Yellow: ";
                cin >> lChoice;
                switch(lChoice) {
                    case 1: selectedLaunch = "Kibnesh"; break;
                    case 2: selectedLaunch = "Workers"; break;
                    case 3: selectedLaunch = "KK_Green"; break;
                    case 4: selectedLaunch = "KK_Yellow"; break;
                    default: selectedLaunch = "General";
                }

                cout << "\nMenu" << endl;
                for(int i = 0; i < 10; i++) if(menuItems[i] != "Empty") cout << i+1 << ". " << menuItems[i] << " (" << prices[i] << " ETB)" << endl;

                cout << "Pick food #: "; cin >> fChoice;
                cout << "Quantity: "; cin >> qty;
                cout << "Type: \n1. Takeaway \n2. Dine-in: "; cin >> sChoice;

                queue[orderCount].queueID = nextID;
                queue[orderCount].launchName = selectedLaunch;
                queue[orderCount].foodName = menuItems[fChoice-1];
                queue[orderCount].quantity = qty;
                queue[orderCount].serviceType = sChoice;
                queue[orderCount].status = 0;
                queue[orderCount].estPrepTime = 20 + (qty * 2);

                cout << "\n[SUCCESS]: Order placed at " << selectedLaunch << "!" << endl;
                cout << "Queue ID: #" << nextID << " | Total: " << prices[fChoice-1] * qty << " ETB" << endl;
                cout << "Est. Prep Time: " << queue[orderCount].estPrepTime << " minutes." << endl;
                orderCount++; nextID++;

            } else if (studentAction == 2) {
                int searchID; cout << "Enter Queue ID: "; cin >> searchID;
                for(int i=0; i<orderCount; i++) {
                    if(queue[i].queueID == searchID) {
                        string sText = (queue[i].status == 0) ? "Pending" : (queue[i].status == 1 ? "Cooking" : "Ready");
                        cout << "Order Status: " << sText << " Est. Time Remaining: " << queue[i].estPrepTime << "m" << endl;
                    }
                }
            } else if (studentAction == 3) {
                int cancelID; cout << "Enter ID to Cancel: "; cin >> cancelID;
                for(int i=0; i<orderCount; i++) if(queue[i].queueID == cancelID) { queue[i].foodName = "CANCELLED"; cout << "Order Cancelled." << endl; }
            }

        } else if (role == 'B' || role == 'b') {
            string passwords[4] = {"Kibnesh123", "Workers123", "KK_Green123", "KK_Yellow123"};
            string launches[4] = {"Kibnesh", "Workers", "KK_Green", "KK_Yellow"};
            int lSel; string inPass;
            cout << "Select Launch: \n1. Kibnesh \n2. Workers \n3. KK_Green \n4. KK_Yellow: "; cin >> lSel;
            cout << "Password: "; cin >> inPass;

            if (inPass == passwords[lSel-1]) {
                int ownerChoice;
                cout << "\n1. Manage Live Orders\n2. Manage Menu Items\nChoice: "; cin >> ownerChoice;

                if (ownerChoice == 1) {
                    cout << "ID\tItem\tQty\tStatus" << endl;
                    for(int i = 0; i < orderCount; i++) {
                        if(queue[i].launchName == launches[lSel-1] && queue[i].foodName != "CANCELLED") {
                             cout << queue[i].queueID << "\t" << queue[i].foodName << "\t" << queue[i].quantity << "\t" << queue[i].status << endl;
                        }
                    }
                    cout << "Update Status (ID): "; int idUp; cin >> idUp;
                    if(idUp != 0) {
                        cout << "New Status (1:Cooking, 2:Ready): "; int nStat; cin >> nStat;
                        for(int i = 0; i < orderCount; i++) if(queue[i].queueID == idUp) queue[i].status = nStat;
                    }
                } else if (ownerChoice == 2) {
                    cout << "\n1. Edit \n2. Add \n3. Delete: "; int mOp; cin >> mOp;
                    if(mOp == 1) {
                        int idx; cout << "Item Index: "; cin >> idx;
                        cout << "New Name: "; cin >> menuItems[idx-1];
                        cout << "New Price: "; cin >> prices[idx-1];
                    } else if(mOp == 2) {
                        for(int i=0; i<10; i++) if(menuItems[i]=="Empty") {
                            cout << "Name: "; cin >> menuItems[i];
                            cout << "Price: "; cin >> prices[i]; break;
                        }
                    } else if(mOp == 3) {
                        int idx; cout << "Delete Index: "; cin >> idx;
                        menuItems[idx-1] = "Empty";
                    }
                }
            } else { cout << "Access Denied!" << endl; }
            cin.clear(); fflush(stdin);
        } else if (role == 'x' || role == 'X') {
            running = false;
        }
    }
    return 0;
}
