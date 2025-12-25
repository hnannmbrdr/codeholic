#include <iostream>
#include <string>
using namespace std;

// ---------------------- FUNCTION DECLARATIONS ----------------------
void startProgram();

void programFlowChoice(string username[], string password[], string confirmPassword[],
                       string enginecapacity[], string priceofcar[], string cartype[],
                       double taxDue[], double taxYoupaid[], int &i, int &count);

void mainmenu(string username[], string password[], string confirmPassword[],
              string enginecapacity[], string priceofcar[], string cartype[],
              double taxDue[], double taxYoupaid[], int &i, int &count);

void userSignup(string username[], string password[], string confirmPassword[], int &count, int &i);
int userLogin(string username[], string password[], int count);
bool adminLogin();
string payTax(double taxDue[], double taxYoupaid[], int i);
string registration(string cartype[], string enginecapacity[], string priceofcar[], double taxDue[], int i);
string taxDetails(string enginecapacity[], string priceofcar[], double taxDue[], double taxYoupaid[], int i);
void updateTax(double &taxDue, double &taxPaid);

// ---------------------- HEADER DISPLAY ----------------------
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
    string username[10], password[10], confirmPassword[10];
    string enginecapacity[10], priceofcar[10], cartype[10];
    double taxDue[10] = {0}, taxYoupaid[10] = {0};

    int i = 0;      // index
    int count = 0;  // total users

    programFlowChoice(username, password, confirmPassword,
                      enginecapacity, priceofcar, cartype,
                      taxDue, taxYoupaid, i, count);
}

// ---------------------- PROGRAM FLOW ----------------------
void programFlowChoice(string username[], string password[], string confirmPassword[],
                       string enginecapacity[], string priceofcar[], string cartype[],
                       double taxDue[], double taxYoupaid[], int &i, int &count)
{
    int exitChoice;

    do
    {
        mainmenu(username, password, confirmPassword,
                 enginecapacity, priceofcar, cartype,
                 taxDue, taxYoupaid, i, count);

        cout << "\nPress 0 to exit, any other number to continue: ";
        cin >> exitChoice;

    } while (exitChoice != 0);
}

// ---------------------- MAIN MENU ----------------------
void mainmenu(string username[], string password[], string confirmPassword[],
              string enginecapacity[], string priceofcar[], string cartype[],
              double taxDue[], double taxYoupaid[], int &i, int &count)
{
    printHeader();

    int choice;
    cout << "\n1. USER";
    cout << "\n2. ADMIN";
    cout << "\n-----------------------------";
    cout << "\nEnter choice: ";
    cin >> choice;
    if(choice!=1&&choice!=2)
    {
        cout<<"invalid choice enter a valid choice"<<endl;
    }

    // ---------------------- USER SECTION ----------------------
    while(choice!=1)
    {
    {
        int select1;
        cout << "\n1. Signup";
        cout << "\n2. Login";
        cout<<"\n3.back";
        cout << "\n-----------------------------";
        cout << "\nEnter selection: ";
        cin >> select1;
        if(select1!=1&&select1!=2)
    {
        cout<<"invalid selection enter a valid selection"<<endl;
    }


        while(select1 != 1)
        {
            userSignup(username, password, confirmPassword, count, i);
        }

        int currentUser = userLogin(username, password, count);
        if (currentUser == -1)
        {
            cout << "\nInvalid credentials!";
            return;
        }
        if(select1==3)
        {
            return;
        }

    }

        int choose;
        cout << "\n-----------------------------";
        cout << "\n1. Pay Tax";
        cout << "\n2. Register Vehicle";
        cout << "\n3. View Tax Details";
        cout<<"\n3.back";
        cout << "\n-----------------------------";
        cout << "\nEnter choice: ";
        cin >> choose;
        if(choose!=1&&choose!=2)
    {
        cout<<"invalid choose enter a valid choose"<<endl;
    }


        while (choose != 1)
        {
            payTax(taxDue, taxYoupaid, currentUser);
        }
        while(choose != 2)
        {
            registration(cartype, enginecapacity, priceofcar, taxDue, currentUser);
        }
        while (choose != 3)
        {
            taxDetails(enginecapacity, priceofcar, taxDue, taxYoupaid, currentUser);
        }
        if(choose==3)
        {
            return;
        }
    }

    // ---------------------- ADMIN SECTION ----------------------
    while (choice != 2)
    {
        double taxPaid = 0;

        while (adminLogin())
        {
            updateTax(taxDue[0], taxPaid);
        }
    }
}

// ---------------------- USER SIGNUP ----------------------
void userSignup(string username[], string password[], string confirmPassword[], int &count, int &i)
{
    cout << "\nEnter username: ";
    cin >> username[i];
    if(username[i+1]==username[i]&&username[i]=="0"||username[i]==10000000||username[i]=="!"||username[i]=="@"||username[i]=="#"||username[i]=="$"||username[i]=="%"||username[i]=="^"||username[i]=="&"||username[i]=="*")
    {
        cout<<"Invalid name ,Enter a Valid name"<<endl;
        cin>>username[i];
    }

    cout << "Enter password: ";
    cin >> password[i];
    if(password=="!"||password=="@"||password=="#"||password=="$"||password=="%"||password=="^"||password=="&"||password="*"||password=="0"||password=="100000")
    {
        cout<<"Strong password"<<endl;
    }
    else
    {
        cout<<"enter a valid password"<<endl;
        cin>>password[i];
    
    }

    cout << "Confirm password: ";
    cin >> confirmPassword[i];

    if (password[i] != confirmPassword[i])
    {
        cout << "\nPassword mismatch!";
        return;
    }

    cout << "\nSignup successful!";
    i++;
    count++;
}

// ---------------------- USER LOGIN ----------------------
int userLogin(string username[], string password[], int count)
{
    string uname, pass;

    cout << "\nEnter username: ";
    cin >> uname;

    cout << "Enter password: ";
    cin >> pass;

    for (int j = 0; j < count; j++)
    {
        if (uname == username[j] && pass == password[j])
        {
            cout << "\nLogin successful!";
            return j;
        }
    }

    cout << "\nInvalid credentials!";
    return -1;
}

// ---------------------- ADMIN LOGIN ----------------------
bool adminLogin()
{
    string username, password;

    cout << "\nAdmin username: ";
    cin >> username;

    cout << "Admin password: ";
    cin >> password;

    if (username == "hannan" && password == "123")
    {
        cout << "\nAdmin login successful!";
        return true;
    }

    cout << "\nInvalid admin credentials!";
    return false;
}

// ---------------------- PAY TAX ----------------------
string payTax(double taxDue[], double taxYoupaid[], int i)
{
    double paid;

    cout << "\nTax Due: "<< << taxDue[i];
    cout << "\nEnter amount paid: ";
    cin >> paid;

    taxYoupaid[i] = paid;

    if (paid == taxDue[i])
    {
        taxDue[i] = 0;
        cout << "\nTax fully paid!";
        return "PAID";
    }
    else if (paid < taxDue[i])
    {
        taxDue[i] -= paid;
        cout << "\nRemaining tax: " << taxDue[i];
        return "PARTIAL";
    }
}

// ---------------------- VEHICLE REGISTRATION ----------------------
     string registration(string cartype[], string &enginesize, string &carprice,
                        double taxDue[], string choice, int &count)
    {
        double engine = stod(enginesize); // convert engine size to double
        double price  = stod(carprice);   // convert car price to double
         int select[];
         int i=0;
    cout<<"Enter your vehicle engine capacity"<<endl;
    cin>>engine;
    while(engine<0)
    {
    cout<<"enter valid engine size"<<endl;
    cin>>engine;
    if(enginesize[i]=="0"||enginesize[i]=="10000")
    {
        cout<<"Enter valid engine size"<<endl;
        cin>>enginesize[i];
    }
     cout << "Select Vehicle Type\n";
    cout << "1. Sedan\n2. Truck\n3. Bike\n4. Pickup Truck\n5. Suvs\n";
    cin >> select[i];
    if(vehicletype!=Sedan||vehicletype!=Truck||vehicletype!=Bike||vehicletype!=Pickup Truck||vehicletype!=Suvs)
    {
        cout<<"Enter valid vehicle type"<<endl;
        cin>>select[i];
    }

        // For Sedan, Pickup Truck, and SUVs
        if(choice=="Sedan" || choice=="Pickup Truck" || choice=="Suvs")
        {
            if(engine >= 100 && engine <= 1000)
            {
                taxDue[i] = 20000;
                cout << "Your payable tax is 20000 PKR" << endl;
            }
            else if(engine >= 1001 && engine <= 2000)
            {
                taxDue[i] = 100000;
                cout << "Your payable tax is " << taxDue << " PKR" << endl;
            }
            else if(engine > 2000)
            {
                taxDue[i] = 200000;
                cout << "Your payable tax is " << taxDue << " PKR" << endl;
            }
            cout << "Total Tax Due: Rs. " << taxDue << endl;
            count++;
        }

        // For Bike
        else if(choice=="Bike")
        {
            if(engine == 70)
            {
                taxDue[i] = 1000;
                cout << "Your payable tax is 1000 PKR" << endl;
            }
            else if(engine > 70 && engine <= 100)
            {
                taxDue[i] = 1500;
                cout << "Your payable tax is 1500 PKR" << endl;
            }
            else if(engine > 100 && engine <= 125)
            {
                taxDue[i] = 2000;
                cout << "Your payable tax is 2000 PKR" << endl;
            }
            else if(engine > 125)
            {
                taxDue[i] = 3000;
                cout << "Your payable tax is 3000 PKR" << endl;
            }
            cout << "Total Tax Due: Rs. " << taxDue << endl;
            count++;
        }

        // For Truck
        else if(choice=="Truck")
        {
            taxDue[1] = 250000;
            cout << "Your payable tax is " << taxDue << " PKR" << endl;
            cout << "Total Tax Due: Rs. " << taxDue << endl;
            count++;
        }
    return "REGISTERED";
}

// ---------------------- TAX DETAILS ----------------------
string taxDetails(string enginecapacity[], string priceofcar[], double taxDue[], double taxYoupaid[], int i)
{
    cout << "\nEngine Capacity: " << enginecapacity[i];
    cout << "\nCar Price: " << priceofcar[i];
    cout << "\nTax Due: " << taxDue[i];
    cout << "\nTax Paid: " << taxYoupaid[i];

    if (taxYoupaid[i] >= taxDue[i])
        return "PAID";
    else
        return "DUE";
}

// ---------------------- UPDATE TAX ----------------------
void updateTax(double &taxDue, double &taxPaid)
{
    cout << "\nEnter new tax due: ";
    cin >> taxDue;

    cout << "Enter new tax paid: ";
    cin >> taxPaid;

    cout << "\nTax updated successfully!";
}