#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// ---------------------- FUNCTION DECLARATIONS ----------------------
void startProgram();
void programFlowChoice(string username[], string password[], string confirmPassword[], string email[],
                       string enginecapacity[], string priceofcar[], string cartype[],
                       double taxDue[], double taxYoupaid[], int &i, int &count);
void mainmenu(string username[], string password[], string confirmPassword[], string email[],
              string enginecapacity[], string priceofcar[], string cartype[],
              double taxDue[], double taxYoupaid[], int &i, int &count);
void userSignup(string username[], string password[], string confirmPassword[], string email[], int &count, int &i);
int userLogin(string username[], string password[], int count);
bool adminLogin();
string payTax(double taxDue[], double taxYoupaid[], int i);
string registration(string cartype[], string enginecapacity[], string priceofcar[], double taxDue[], int i);
string taxDetails(string enginecapacity[], string priceofcar[], double taxDue[], double taxYoupaid[], int i);
void updateTax(double &taxDue, double &taxPaid);
void viewUserHistory(string username[], string email[], string enginecapacity[], string priceofcar[],
                     string cartype[], double taxDue[], double taxYoupaid[], int count);
void deleteUser(string username[], string password[], string confirmPassword[], string email[],
                string enginecapacity[], string priceofcar[], string cartype[],
                double taxDue[], double taxYoupaid[], int &count);

// ---------------------- HEADER ----------------------
void printHeader()
{
    cout << "\n============================================\n";
    cout << "        VEHICLE TAXATION SYSTEM              \n";
    cout << "============================================\n";
}

// ---------------------- MAIN FUNCTION ----------------------
int main()
{
    startProgram();
    return 0;
}

// ---------------------- START PROGRAM ----------------------
void startProgram()
{
    string username[10], password[10], confirmPassword[10], email[10];
    string enginecapacity[10], priceofcar[10], cartype[10];
    double taxDue[10] = {0}, taxYoupaid[10] = {0};

    int i = 0;      // current index
    int count = 0;  // total users

    programFlowChoice(username, password, confirmPassword, email,
                      enginecapacity, priceofcar, cartype,
                      taxDue, taxYoupaid, i, count);
}

// ---------------------- PROGRAM FLOW ----------------------
void programFlowChoice(string username[], string password[], string confirmPassword[], string email[],
                       string enginecapacity[], string priceofcar[], string cartype[],
                       double taxDue[], double taxYoupaid[], int &i, int &count)
{
    int exitChoice;

    do
    {
        mainmenu(username, password, confirmPassword, email,
                 enginecapacity, priceofcar, cartype,
                 taxDue, taxYoupaid, i, count);

        cout << "\nPress 0 to exit, any other number to continue: ";
        cin >> exitChoice;

    } while (exitChoice != 0);
}

// ---------------------- MAIN MENU ----------------------
void mainmenu(string username[], string password[], string confirmPassword[], string email[],
              string enginecapacity[], string priceofcar[], string cartype[],
              double taxDue[], double taxYoupaid[], int &i, int &count)
{
    system("cls");
    printHeader();

    int choice;
    cout << "\n1. USER";
    cout << "\n2. ADMIN";
    cout << "\n-----------------------------";
    cout << "\nEnter choice: ";
    cin >> choice;

    if (choice == 1)
    {
        system("cls");
        int select1;
        cout << "\n1. Signup";
        cout << "\n2. Login";
        cout << "\n3. Back";
        cout << "\nEnter selection: ";
        cin >> select1;

        if (select1 == 1)
        {
            userSignup(username, password, confirmPassword, email, count, i);
            return;
        }
        else if (select1 == 2)
        {
            int currentUser = userLogin(username, password, count);
            if (currentUser == -1) return;

            int choose;
            cout << "\n1. Pay Tax\n2. Register Vehicle\n3. View Tax Details\n4. Back";
            cout << "\nEnter choice: ";
            cin >> choose;

            if (choose == 1) payTax(taxDue, taxYoupaid, currentUser);
            else if (choose == 2) registration(cartype, enginecapacity, priceofcar, taxDue, currentUser);
            else if (choose == 3) taxDetails(enginecapacity, priceofcar, taxDue, taxYoupaid, currentUser);
            else return;
        }
        else return; // back
    }
    else if (choice == 2)
    {
        if(adminLogin())
        {
            int adminChoice;
            cout << "\n1. Update Tax\n2. View User History\n3. Delete User\n4. Back";
            cout << "\nEnter choice: ";
            cin >> adminChoice;

            if (adminChoice == 1)
            {
                double taxPaid = 0;
                updateTax(taxDue[0], taxPaid);
            }
            else if (adminChoice == 2)
                viewUserHistory(username, email, enginecapacity, priceofcar, cartype, taxDue, taxYoupaid, count);
            else if (adminChoice == 3)
                deleteUser(username, password, confirmPassword, email,
                           enginecapacity, priceofcar, cartype,
                           taxDue, taxYoupaid, count);
            else return;
        }
    }
}

// ---------------------- USER SIGNUP ----------------------
void userSignup(string username[], string password[], string confirmPassword[], string email[], int &count, int &i)
{
    system("cls");
    string input;
    bool valid = false;

    // USERNAME
    while(!valid)
    {
        cout << "\nEnter username (letters only, 'back' to return): ";
        cin >> input;
        if(input == "back") return;

        valid = true;
        for(int k=0; k<input.length(); k++)
        {
            if(!isalpha(input[k]))
            {
                valid = false;
                cout << "Invalid username!\n";
                break;
            }
        }
    }
    username[i] = input;

    // PASSWORD
    valid = false;
    while(!valid)
    {
        cout << "Enter password (1 number + 1 special, 'back' to return): ";
        cin >> input;
        if(input == "back") return;

        bool hasNum = false, hasSpecial = false;
        for(int k=0; k<input.length(); k++)
        {
            if(isdigit(input[k])) hasNum = true;
            if(!isalnum(input[k])) hasSpecial = true;
        }

        if(hasNum && hasSpecial) valid = true;
        else cout << "Invalid password!\n";
    }
    password[i] = input;

    // EMAIL
    valid = false;
    while(!valid)
    {
        cout << "Enter email ('back' to return): ";
        cin >> input;
        if(input == "back") return;

        size_t atPos = input.find('@');
        size_t dotPos = input.find('.', atPos);
        if(atPos < 1 || dotPos < atPos + 2 || dotPos == input.length()-1)
            cout << "Invalid email format!\n";
        else valid = true;
    }
    email[i] = input;

    // CONFIRM PASSWORD
    cout << "Confirm password: ";
    string confPass;
    cin >> confPass;
    if(confPass == "back") return;

    if(confPass != password[i])
    {
        cout << "Password mismatch!\n";
        return;
    }

    cout << "Signup successful!\n";
    i++;
    count++;
}

// ---------------------- USER LOGIN ----------------------
int userLogin(string username[], string password[], int count)
{
    system("cls");
    string uname, pass;
    cout << "Enter username ('back' to return): ";
    cin >> uname;
    if(uname=="back") return -1;

    cout << "Enter password: ";
    cin >> pass;
    if(pass=="back") return -1;

    for(int j=0; j<count; j++)
    {
        if(uname==username[j] && pass==password[j])
        {
            cout << "Login successful!\n";
            return j;
        }
    }

    cout << "Invalid credentials!\n";
    return -1;
}

// ---------------------- ADMIN LOGIN ----------------------
bool adminLogin()
{
    system("cls");
    string uname, pass;
    cout << "Admin username: ";
    cin >> uname;
    cout << "Admin password: ";
    cin >> pass;

    if(uname=="hannan" && pass=="123")
    {
        cout << "Admin login successful!\n";
        return true;
    }
    cout << "Invalid admin credentials!\n";
    return false;
}

// ---------------------- PAY TAX ----------------------
string payTax(double taxDue[], double taxYoupaid[], int i)
{
    system("cls");
    double paid;
    cout << "Tax due: " << taxDue[i] << "\nEnter amount paid: ";
    cin >> paid;
    taxYoupaid[i] = paid;

    if(paid==taxDue[i]) { taxDue[i]=0; cout<<"Tax fully paid!\n"; return "PAID";}
    else if(paid<taxDue[i]) { taxDue[i]-=paid; cout<<"Remaining tax: "<<taxDue[i]<<"\n"; return "PARTIAL";}
    else { cout<<"Overpaid: "<<paid-taxDue[i]<<"\n"; taxDue[i]=0; return "OVERPAID";}
}

// ---------------------- VEHICLE REGISTRATION ----------------------
string registration(string cartype[], string enginecapacity[], string priceofcar[], double taxDue[], int i)
{
    system("cls");
    string type;
    double engine=0, price=0;

    cout << "Enter vehicle type (Sedan/Truck/Bike/Pickup Truck/Suvs, 'back' to return): ";
    cin >> type;
    if(type=="back") return "BACK";

    cout << "Enter engine capacity (cc): ";
    cin >> enginecapacity[i];
    engine = stod(enginecapacity[i]);
    if(engine <=0) { cout << "Invalid engine size!\n"; return "BACK"; }

    cout << "Enter price: ";
    cin >> priceofcar[i];
    price = stod(priceofcar[i]);
    if(price<=0) { cout << "Invalid price!\n"; return "BACK"; }

    cartype[i] = type;

    // Tax calculation
    if(type=="Sedan" || type=="Pickup Truck" || type=="Suvs")
    {
        if(engine<=1000) taxDue[i]=20000;
        else if(engine<=2000) taxDue[i]=(price*0.2)/100;
        else taxDue[i]=(price*0.3)/100;
    }
    else if(type=="Bike")
    {
        if(engine<=70) taxDue[i]=1000;
        else if(engine<=100) taxDue[i]=1500;
        else if(engine<=125) taxDue[i]=2000;
        else taxDue[i]=3000;
    }
    else if(type=="Truck") taxDue[i]=(price*0.3)/100;

    cout << "Total Tax Due: " << taxDue[i] << "\n";
    return "REGISTERED";
}

// ---------------------- TAX DETAILS ----------------------
string taxDetails(string enginecapacity[], string priceofcar[], double taxDue[], double taxYoupaid[], int i)
{
    system("cls");
    cout << "Engine Capacity: " << enginecapacity[i];
    cout << "\nCar Price: " << priceofcar[i];
    cout << "\nTax Due: " << taxDue[i];
    cout << "\nTax Paid: " << taxYoupaid[i] << "\n";

    if(taxYoupaid[i]>=taxDue[i]) return "PAID";
    else return "DUE";
}

// ---------------------- UPDATE TAX ----------------------
void updateTax(double &taxDue, double &taxPaid)
{
    system("cls");
    cout << "Enter new tax due: ";
    cin >> taxDue;
    cout << "Enter new tax paid: ";
    cin >> taxPaid;
    cout << "Tax updated successfully!\n";
}

// ---------------------- VIEW USER HISTORY ----------------------
void viewUserHistory(string username[], string email[], string enginecapacity[], string priceofcar[],
                     string cartype[], double taxDue[], double taxYoupaid[], int count)
{
    system("cls");
    cout << "\nUSER HISTORY:\n";
    for(int i=0;i<count;i++)
    {
        cout << i+1 << ". " << username[i] << " | " << email[i] << " | " << cartype[i]
             << " | " << enginecapacity[i] << " cc | " << priceofcar[i]
             << " | Tax Due: " << taxDue[i] << " | Paid: " << taxYoupaid[i] << "\n";
    }
}

// ---------------------- DELETE USER ----------------------
void deleteUser(string username[], string password[], string confirmPassword[], string email[],
                string enginecapacity[], string priceofcar[], string cartype[],
                double taxDue[], double taxYoupaid[], int &count)
{
    system("cls");
    string delUser;
    cout << "Enter username to delete ('back' to return): ";
    cin >> delUser;
    if(delUser=="back") return;

    bool found=false;
    for(int k=0;k<count;k++)
    {
        if(username[k]==delUser)
        {
            // Shift arrays left
            for(int j=k;j<count-1;j++)
            {
                username[j]=username[j+1];
                password[j]=password[j+1];
                confirmPassword[j]=confirmPassword[j+1];
                email[j]=email[j+1];
                enginecapacity[j]=enginecapacity[j+1];
                priceofcar[j]=priceofcar[j+1];
                cartype[j]=cartype[j+1];
                taxDue[j]=taxDue[j+1];
                taxYoupaid[j]=taxYoupaid[j+1];
            }
            count--;
            found=true;
            cout << "User deleted successfully!\n";
            break;
        }
    }
    if(!found) cout << "User not found!\n";
}
