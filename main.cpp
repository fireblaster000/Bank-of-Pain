#include <iostream>
#include <string>
#include <cctype>
#include <iomanip>
#include <fstream>
#include <stdlib.h>
#include <windows.h>
#include <cmath>

using namespace std;

//Declaration of functions used throughout the program done before the main body of the code for the sake of neatness.

void logInLoad(string array[][4], int count);
void userDataLoad(string array[][2][10], int count, int &transactioncount);
void userDataSave(string array[][2][10], int count, int &transactioncount);
void userCountLoad(int &count);
void userDataEnter(string array[][2][10], int count);
void logInSave(string array[][4], int count);
void userCountSave(int count);
bool logIn(string username, string pass, int count, string array[][4], string &accounttype, int &index);
void addMember(string array[][4], int &count, string array1[][2][10]);
void encryption(string &word, int key);
void decryption(string &word, int key);
void utilityBillPayment(string array[][4], int count, int index, string array1[][2][10]);
string accountNumber(int count, string array1[][2][10]);
void deleteModifyAccount(string array[][4], int count, string array1[][2][10], int &usercount, int &index_user, string &code);
void viewAccount(string array[][4], string array1[][2][10], int &count,string accountype, int index);
void cashTransfer(string array[][4], string array1[][2][10], int count, int index);
void loyaltyPointAddition(string array[][4], int count, int index, string array1[][2][10], double &money);
void loyaltyPointSubtraction(string array[][4], int count, int index, string array1[][2][10], double &money);
void cashDeposit(string array[][4], string array1[][2][10], int count, string array2[5][7]);
void cashWithdrawal(string array[][4], string array1[][2][10], int count, int index, string array2[5][7]);
void exchangeRate(string array2[5][7]);
void interestRate(string array[][4], string array1[][2][10], int count, string accounttype, int pos);
void removeElement(string array[][4], string array1[][2][10], int index, int &transactioncount);

int main()
{
    system("Color 75");
    string start = "\n\n\t\t\t\t\t** Welcome to the Bank of Pain **\n\n";
    int x = 0;
    while ( start[x] != '\0')
    {
	    cout << start[x];
	    Sleep(20);
	    x++;
    };
    system("pause");
    //Initialization of variable and arrays that are going to be used throughout the program by various functions.
    string exchange[5][7] = {
                            {"Dollar","176","178","175","183","180","179"}, 
                            {"Pound","233","230","232","234","235","231"}, 
                            {"Euro","199","200","201","198","195","202"}, 
                            {"Dirham","48","50","47","49","51","46"}, 
                            {"Riyal","47","48","45","46","49","50"}
                            };
    int usercount = 1; //To keep track of number of users
    int choice; //to store user's choice
    int transactioncount = 0; //to keep track of the number of transactions
    int index = 0; //To keep track of the index of the user in the array
    string logindetails[100][4]; //array of users' login details
    string userdata[100][2][10]; //array of users' data
    //Loading of login details, user data and the usercount from their respective files.
    //The working of these functions is explained with their code.
    userCountLoad(usercount);
    logInLoad(logindetails, usercount);
    userDataLoad(userdata, usercount, transactioncount);
    do
    {
        system("CLS");
        cout << "Please enter your login details or enter \"END\" to end the progran: " << endl;
        //Taking input from the user.
        string username;
        string password;
        cout << "Please enter your username: ";
        cin >> username;
        if (username == "end" || username == "END")
        {
            break;
        }
        cout << "Please enter your password: ";
        cin >> password;
        if (password == "end" || password == "END")
        {
            break;
        }
        system("CLS");
        bool flag = false;
        string accounttype; //to store the type of user account (admin/user)
        //Calling the logIn function to go through the saved data to ensure the user's and admin's details are found. 
        //If they are, their position in the array is passed into the index variable which is used going forward in the case of both users and admins.
        flag = logIn(username, password, usercount, logindetails, accounttype, index);
        if (flag)
        {
            if(accounttype == "admin")//All the functions admin can perform are below.
            {
                do
                {
                    system("CLS");
                    cout << "\nPlease choose one of the following options: \n";
                    cout << "1. Add User\n2. Delete/Modify Account\n3. User Cash Deposit\n4. Update User Savings Account Balance\nEnter 0 to go back to login\n" << endl;
                    cout << "Your choice: ";
                    cin >> choice;
                    if (choice == 1)
                    {
                        //Adding a new user account
                        system("CLS");
                        addMember(logindetails, usercount, userdata);
                    }
                    if(choice == 2)
                    {
                        //Viewing the account. This option is availabe to both user and admin.
                        //Only Admin can delete or modify that specific user account they wish to view.
                        system("CLS");
                        viewAccount(logindetails, userdata, usercount, accounttype, index);
                    }
                    if (choice == 3)
                    {
                        //User asks the admin to deposit cash to their account.
                        //User can deposit cash in different curruncies.
                        //it's deposited to their account after being converted to Pak Rs.
                        system("CLS");
                        cashDeposit(logindetails, userdata, usercount, exchange);
                    }
                    if (choice == 4)
                    {
                        //The admin is allowed to manually apply compound interest to the user's savings account.
                        //Details of the working of this function are given within the function body below.
                        system("CLS");
                        interestRate(logindetails, userdata, usercount, accounttype, index);
                    }
                    if (choice == 0)
                    {
                        break;
                    }
                } while (true);
            }
            else if(accounttype == "user")//All the functions user can perform are given below.
            {
                do
                {
                    system("CLS");
                    //Every time the user makes a transaction or performs any action, simple interest is applied to their savings account.
                    interestRate(logindetails, userdata, usercount, accounttype, index);
                    cout << "\nPlease choose one of the following options: \n";
                    cout << "1. Withdraw Money\n2. View Account Details\n3. Money Transfer\n4. Utility Bill Payment\n5.Money Conversion\nEnter 0 to go back to login.\n" << endl;
                    cout << "Your choice: ";
                    cin >> choice;
                    if (choice == 1)
                    {
                        //User can withdraw money from his account.
                        //He can also convert it to the any five curruncies available in our bank depending on the exchange rate.
                        system("CLS");
                        cashWithdrawal(logindetails, userdata, usercount, index, exchange);
                    }
                    if(choice == 2)
                    {
                        //User can only view their account.
                        //Their username, password, transactions etc.
                        //To change, go to the admin.
                        system("CLS");
                        viewAccount(logindetails, userdata, usercount, accounttype, index);
                    }
                    if (choice == 3)
                    {
                        //Tranferring cash from one user account to another.
                        system("CLS");
                        cashTransfer(logindetails, userdata, usercount, index);
                    }
                    if (choice == 4)
                    {
                        //Paying different bills: Electricity, Internet, Gas etc.
                        system("CLS");
                        utilityBillPayment(logindetails, usercount, index, userdata);
                    }
                    if (choice == 5)
                    {
                        //Exchange program available at every bank.
                        //You can convert money from Rs. to any of the five other curruncies available or vice versa.
                        //An exchange rate will be displayed to you at the start.
                        system("CLS");
                        exchangeRate(exchange);
                    }
                    if (choice == 0)
                    {
                        break;
                    }
                } while (true);
            }
        }
        else if(!flag)
        {
            cout << "\nUsername or password is incorrect. Please try again.\n";
            continue;
        }
    } while (true);
    userDataSave(userdata, usercount, transactioncount);//saving user data to the file every time the program is used.
    logInSave(logindetails, usercount);//saving changes made to the login data or if new member added.
    userCountSave(usercount);//saving the old usercount or saving it's increment or decrement depending on the function the user performs.
    system("pause");
}


void logInLoad(string array[][4], int count)//Loading all the data in the loginfile and copying that to an array.
{
    fstream file;
    file.open("logindetails.txt");
    string temp;
    for (int i = 0; i < count; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            file >> temp;
            decryption(temp, 5);
            array[i][j] = temp;
        }
    }
    file.close();
}
void userCountLoad(int &count)//Loading the cuurent user count(includes both user and admin)
{
    fstream file;
    file.open("usercount.txt");
    file >> count;
    file.close();
}
void logInSave(string array[][4], int count)//Saving any changes made to the login data and copying data from array back to file.
{
    ofstream file;
    file.open("logindetails.txt");
    for (int i = 0; i < count; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            string temp = array[i][j];
            encryption(temp, 21);
            file << temp << " ";
        }
        file << endl;
    }
    file.close();
}
void userCountSave(int count)//saving any changes made to the usercount(saving the same or it's increment or decrement depending on functions used)
{
    ofstream file;
    file.open("usercount.txt");
    file << count;
    file.close();
}
//Login function.
//Checking username, pass with data stored in array.
//If found, storing its accounttype and storing their index so the program can load admin or user menu depending on account type.
bool logIn(string username, string pass, int count, string array[][4], string &accounttype, int &index)
{
    bool flag = false;
    for(int i = 0; i < count; i++)
    {
        if(array[i][0] == username && array[i][1] == pass)
        {
            accounttype = array[i][2];
            flag = true;
            index = i;
            return flag;
        }
    }
    return flag;
}
void encryption(string &word, int key) //Function to encrypt the data passed to it based on caesar's cypher as well as some replacment.
{
    for(int k = 0; k < word.length(); k++)
    {
        if (islower(word[k]))
        {
            word[k] = (((word[k] + key) - 97) % 26) + 97;
        }
        else if (isupper(word[k]))
        {
            word[k] = (((word[k] + key) - 65) % 26) + 65;
        }
        else if(word[k] == '1')
        {
            word[k] = '/';
        }
        else if(word[k] == '3')
        {
            word[k] = '?';
        }
        else if(word[k] == '5')
        {
            word[k] = '>';
        }
        else if(word[k] == '8')
        {
            word[k] = '<';
        }
        else if(word[k] == '0')
        {
            word[k] = '$';
        }
        else if(word[k] == '2')
        {
            word[k] = '#';
        }
        else
        {
            word[k] = word[k];
        }
    }
}

void decryption(string &word, int key) //Function to decrypt the data passed to it based on caesar cipher and some text replacement.
{
    for(int k = 0; k < word.length(); k++)
    {
        if (islower(word[k]))
        {
            word[k] = (((word[k] + key) - 97) % 26) + 97;
        }
        else if (isupper(word[k]))
        {
            word[k] = (((word[k] + key) - 65) % 26) + 65;
        }
        else if(word[k] == '/')
        {
            word[k] = '1';
        }
        else if(word[k] == '?')
        {
            word[k] = '3';
        }
        else if(word[k] == '>')
        {
            word[k] = '5';
        }
        else if(word[k] == '<')
        {
            word[k] = '8';
        }
        else if(word[k] == '$')
        {
            word[k] = '0';
        }
        else if(word[k] == '#')
        {
            word[k] = '2';
        }
        else
        {
            word[k] = word[k];
        }
        
    }
}

bool characterCheck(string text) //Function to check whether the string passed to it contains any of the forbidden characters, returning true or false respectively.
{
    bool flag = true;
    for(int i = 0; i < text.length(); i++)
    {
        if (text[i] == '/' || text[i] == '?' || text[i] == '<' || text[i] == '>' || text[i] == '$' || text[i] == '#')
        {
            flag = false;
        }
    }
    return flag;
}


//Adding new member to the banks system.
void addMember(string array[][4], int &count, string array1[][2][10])
{
    if(count <= 100)
    {
        string input;
        cout << "\nPlease enter the new member's relevant data: " << endl;
        cout << "Username: ";
        cin >> input;
        bool is_valid = characterCheck(input);
        while (!is_valid)
        {
            cout << "Username cannot contain  (/, ?, <, >, $, #). Please try again: ";
            cin >> input;
            is_valid = characterCheck(input);
        }
        array[count][0] = input;//storing username to array.
        cout << "\nEnter your password: ";
        cin >> input;
        is_valid = characterCheck(input);
        while (!is_valid)
        {
            cout << "Username cannot contain  (/, ?, <, >, $). Please try again: ";
            cin >> input;
            is_valid = characterCheck(input);
        }
        array[count][1] = input;//storing pass to login data array.
        array[count][2] = "user";
        string acctype;
        cout << "Please enter the user's Current Account balance: ";
        cin >> array1[count][0][0];//taking input and storing current balance to user account data array 
        cout << "Please enter the user's Savings Account balance: ";
        cin >> array1[count][0][1];//storing saving account balance to users account data array.
        string code = accountNumber(count, array1);//generating an account number based on their user data account preference. Explained in detail below. Specific for each user.
        array[count][3] = code;//storing user code to user data array.
        array1[count][0][4] = "0";//setting new user's transaction count to 0.
        for(int i = 0; i < 10; i++)
        {
            array1[count][1][i] = "NULL";//setting their transaction history to null.
        }
        cout << "\nUser account successfully created!!!!" << endl;
        count++;//incrementing user count after every new addition.
    }
    else
    {
        cout << "Sorry. Maximum number of users has been reached." << endl;
    }
}
void utilityBillPayment(string array[][4], int count, int index, string array1[][2][10])//For paying different utility bills. Used by the user.
{
    string database[5] = {"LESCO", "Sui Northern Gas", "Water & Sewage", "Internet", "Phone Bill"};//Defining an array containing all the different utility bills user can pay.
    int choice;
    double money;
    cout << "\nPlease choose which bill you would like to pay:\n";
    for(int i = 0; i < 5; i++)
    {
        cout << i + 1 << ". " << database[i] << endl;//displaying all the choices.
    }
    cout << "\nPlease choose: ";
    cin >> choice;
    cout << "Please enter the amount you want to pay: ";
    cin >> money;
    loyaltyPointSubtraction(array, count, index, array1, money);//User can use his loyalty points to get a discount on the amount he has to pay.
    int current_balance = stoi(array1[index][0][0]);
    double new_balance = round(current_balance - money);
    array1[index][0][0] = to_string(new_balance);//Storing new balance back to the account.
    int transaction_count = stoi(array1[index][0][4]);//loading transaction count.
    array1[index][1][transaction_count] = "-" + to_string(money);//storing users payment to transaction history.(- sign because user paid from his account and money was subtracted from his account.)
    array1[index][0][4] = to_string(++transaction_count);//Incrementing and storing the new count to the array.
    
    cout << "Your payment has been received. Would you like a reciept?(y/n) ";//Generation of receipt.
    string cho;
    cin >> cho;
    if (cho == "n")
    {
        cout << "Hope to see you again!!" << endl;
    }
    else if (cho == "y")
    {
        cout << "You have paid " << money << " to " << database[choice - 1] << "." << endl;
        cout << "Your new balance is: Rs." << array1[index][0][0] << endl;
        cout << "Hope to see you again!!" << endl;
    }
    loyaltyPointAddition(array, count, index, array1, money);//adding loyalty points(LP) to user current LP after every withdrawal/transaction.

}
string accountNumber(int count,string array1[][2][10])//Account code generation.
{
    srand(time(NULL)); //Generating new lat 4 digits every time a new user acc made.
    //So this is how our code generator works:
    //the code is 12 digits long. first 4 digits are same for every user and unique for our bank. (1111)
    //The next 4 digits are dependant on user's account type preference (gold, silver bronze).
    //if gold, the 4 digits are 0001. if silver, the 4 digits are 0002. if bronze, the 4 digits are 0003.
    //the last 4 digits are randomised and unique for each user.  
    cout << "Select the type of membership you want a code generated for:" << endl;
    cout << "1. Gold" << endl;
    cout << "2. Silver" << endl;
    cout << "3. Bronze" << endl;
    int choice;
    cout << "\nEnter your membership choice: ";
    cin >> choice;
    if(choice==1)
    {
        int number = (((rand() % 9000) + 1000));//Generating lat 4 random digits,.
        auto s = to_string(number);//converting the number to string.
        string number1 = "1111";
        string number2 = "0001";//for gold users.
        string membership_code = number1 + number2 + s ;//concatenating all three strings together and generating membership code.
        cout << "Your membership code is: " << membership_code << endl;
        array1[count][0][2]= "3";//Storing interest rate for gold users which is 3%.
        array1[count][0][3]= "500";//Every gold user given 500 LP after they register.
        return membership_code;//returing the user account number.
    }
    else if(choice==2)
    {
        int number = (((rand() % 9000) + 1000));
        auto s = to_string(number);
        string number1 = "1111";
        string number2 = "0002";//for silver users.
        string membership_code = number1 + number2 + s;
        cout << "Your membership code is: " << membership_code << endl;
        array1[count][0][2]= "2";//Storing interest rate for silver users which is 2%.
        array1[count][0][3]= "250";//Every silver user given 250 LP after they register.
        return membership_code;
    }
    else if(choice==3)
    {
        int number = (((rand() % 9000) + 1000));
        auto s = to_string(number);
        string number1 = "1111";
        string number2 = "0003";//for bronze users.
        string membership_code = number1 + number2 + s ;
        cout << "Your membership code is: " << membership_code << endl;
        array1[count][0][2]= "1";//Storing interest rate for bronze users which is 1%.
        array1[count][0][3]= "100";//Every bronze user given 100 LP after they register.
        return membership_code;
    }
}   
void userDataLoad(string array[][2][10], int count, int &transactioncount)//Loading userdata from userdata file and copying it into userdata array.
{
    fstream file;
    file.open("userdata.txt");
    string temp;
    string counter;
    for (int i = 0; i < count; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            if (j == 0)
            {
                //Going through 5 useful entries in this j'th subdivision.
                for(int k = 0; k < 5; k++)
                {
                    file >> temp;
                    decryption(temp, 5); //Passing each word to function to get back the decrypted word.
                    array[i][j][k] = temp;
                }
            }
            if (j == 1)
            {
                //Going through all 10 entires in the j'th subdivision.
                for(int k = 0; k < 10; k++)
                {
                    file >> temp;
                    decryption(temp, 5);
                    array[i][j][k] = temp;
                }
            }
        }
    }
    file.close();
}
void userDataSave(string array[][2][10], int count, int &transactioncount)//saving userdata into userdata array every time program is ran and copying it back to the file.
{
    ofstream file;
    file.open("userdata.txt");
    for (int i = 0; i < count; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            for (int k = 0; k < 10; k++)
            {
                string temp = array[i][j][k];
                encryption(temp, 21); //Passing each word to the encryption function along with the encryption key
                file << temp << " ";
            }
        }
        file << endl;
    }
    file.close();
}
void deleteModifyAccount(string array[][4], int count, string array1[][2][10], int &usercount, int &index_user, string &code)//deleting and modyfying account(Only admin can do this.)
{
    cout << "What do you wish to do with this account?\n1.Delete Account\n2.Modify Account" << endl;
    int choice;
    int option;
    int selection;
    cout << "Your choice: ";
    cin >> choice;
    if (choice == 1)//Delete from login data first, the user data.
    {
        //Deleting the user's login details.
        for(int i = index_user; i < usercount - 1; i++)
        {
            for(int j = 0; j < 4; j++)
            {
                array[i][j] = array[i + 1][j];
            }
        }
        //Deleting the user's data.
        for(int i = index_user; i < usercount - 1; i++)
        {
            for(int j = 0; j < 2; j++)
            {
                if(j == 0)
                {
                    for(int k = 0; k < 5; k++)
                    {
                        array1[i][j][k] = array1[i + 1][j][k];
                    }
                }
                if(j == 1)
                {
                    for(int k = 0; k < 10; k++)
                    {
                        array1[i][j][k] = array1[i + 1][j][k];
                    }
                }
            }
        }
        usercount--;//decrementing count each time user is deleted.
        cout << "\nUser data has been successfully deleted.\n";
    }
    else if(choice == 2)//Modification
    {
        cout << "What part of user's data you wish to modify?\n1.Account Type\n2.Defaulting Transaction history.\n3.Go back" << endl;
        cout << "Your choice: ";
        cin >> selection;
        if(selection == 1)//changing account type.
        {
            if(code.substr(4,4) == "0001")//Check if user account is gold and loads the following menu. for gold users to silver or bronze. 
            {
                cout << "Current Account Type: Gold." << endl;
                cout << "Which type do you want to change it to?\nEnter S for Silver.\nEnter B for Bronze. " << endl;
                cout << "Your choice: ";
                string choice;
                cin >> choice;
                if(choice == "b" || choice == "B")//Gold to Bronze
                {
                    //Dividing code into three parts as defined above. Changing second part depending on user account type preference.
                    string part1 = code.substr(0,4);
                    string part2 = code.substr(4,4);
                    string part3 = code.substr(8,4);
                    part2 = "0003";
                    code = part1 + part2 + part3;
                    //Storing everything and changing rate, LP etc.
                    array[index_user][3] = code;
                    array1[index_user][0][2] = "1";
                    int LP = stoi(array1[index_user][0][3]); //Loyalty points
                    if(LP < 100)
                    {
                        array1[index_user][0][3] = to_string(LP);
                    }
                    else
                    {
                        LP = LP - 100;
                        array1[index_user][0][3] = to_string(LP);
                    }
                    cout << "Account type has been changed to Bronze." << endl;
                    cout << "New account number is: " << array[index_user][3] << endl;
                    cout << "New Interest rate is: " << array1[index_user][0][2] << endl;
                    cout << "New Loyalty Points are: " << array1[index_user][0][3] << endl;
                    cout << "See you again!!!" << endl;
                }
                else if(choice == "S" || choice == "s")//Gold to silver
                {
                    //Dividing code into three parts as defined above. Changing second part depending on user account type preference.
                    string part1 = code.substr(0,4);
                    string part2 = code.substr(4,4);
                    string part3 = code.substr(8,4);
                    part2 = "0002";
                    code = part1 + part2 + part3;
                    //storing everything and changing IR, LP etc.
                    array[index_user][3] = code;
                    array1[index_user][0][2] = "2";
                    int LP = stoi(array1[index_user][0][3]); //Loyalty points
                    if(LP < 250)
                    {
                        array1[index_user][0][3] = to_string(LP);
                    }
                    else
                    {
                        LP = LP - 50;
                        array1[index_user][0][3] = to_string(LP);
                    }
                    cout << "Account type has been changed to Silver." << endl;
                    cout << "New account number is: " << array[index_user][3] << endl;
                    cout << "New Interest rate is: " << array1[index_user][0][2] << endl;
                    cout << "New Loyalty Points are: " << array1[index_user][0][3] << endl;
                    cout << "See you again!!!" << endl;
                }
            }
            else if(code.substr(4,4) == "0002")//Check if user account is silver and loads the following menu. for silver users from silver to Gold or bronze.
            {
                cout << "Current Account Type: Silver." << endl;
                cout << "Which type do you want to change it to?\nEnter G for Gold.\nEnter B for Bronze. " << endl;
                cout << "Your choice: ";
                string choice;
                cin >> choice;
                if(choice == "B" || choice == "b")//silver to bronze
                {
                    //Dividing code into three parts as defined above. Changing second part depending on user account type preference.
                    string part1 = code.substr(0,4);
                    string part2 = code.substr(4,4);
                    string part3 = code.substr(8,4);
                    part2 = "0003";
                    code = part1 + part2 + part3;
                    array[index_user][3] = code;
                    array1[index_user][0][2] = "1";
                    int LP = stoi(array1[index_user][0][3]); //Loyalty points
                    if(LP < 50)
                    {
                        array1[index_user][0][3] = to_string(LP);
                    }
                    else
                    {
                        LP = LP - 50;
                        array1[index_user][0][3] = to_string(LP);
                    }
                    cout << "Account type has been changed to Bronze." << endl;
                    cout << "New account number is: " << array[index_user][3] << endl;
                    cout << "New Interest rate is: " << array1[index_user][0][2] << endl;
                    cout << "New Loyalty Points are: " << array1[index_user][0][3] << endl;
                    cout << "See you again!!!" << endl;
                }
                else if(choice == "G" || choice == "g")//silver to gold.
                {
                    //Dividing code into three parts as defined above. Changing second part depending on user account type preference.
                    string part1 = code.substr(0,4);
                    string part2 = code.substr(4,4);
                    string part3 = code.substr(8,4);
                    part2 = "0001";
                    code = part1 + part2 + part3;
                    array[index_user][3] = code;
                    array1[index_user][0][2] = "3";
                    int LP = stoi(array1[index_user][0][3]); //Loyalty points
                    LP = LP + 50;
                    array1[index_user][0][3] = to_string(LP);
                    cout << "Account type has been changed to Gold." << endl;
                    cout << "New account number is: " << array[index_user][3] << endl;
                    cout << "New Interest rate is: " << array1[index_user][0][2] << endl;
                    cout << "New Loyalty Points are: " << array1[index_user][0][3] << endl;
                    cout << "See you again!!!" << endl;
                }
            }
            else if(code.substr(4,4) == "0003")//Check if user account is bronze and loads the following menu. Bronze to silver or gold.
            {
                cout << "Current Account Type: Bronze." << endl;
                cout << "Which type do you want to change it to?\nEnter G for Gold.\nEnter S for Silver. " << endl;
                cout << "Your choice: ";
                string choice;
                cin >> choice;
                if(choice == "s" || choice == "S")//Bronze to silver.
                {
                    //Dividing code into three parts as defined above. Changing second part depending on user account type preference.
                    string part1 = code.substr(0,4);
                    string part2 = code.substr(4,4);
                    string part3 = code.substr(8,4);
                    part2 = "0002";
                    code = part1 + part2 + part3;
                    array[index_user][3] = code;
                    array1[index_user][0][2] = "2";
                    int LP = stoi(array1[index_user][0][3]); //Loyalty points
                    LP = LP + 50;
                    array1[index_user][0][3] = to_string(LP);
                    cout << "Account type has been changed to Silver." << endl;
                    cout << "New account number is: " << array[index_user][3] << endl;
                    cout << "New Interest rate is: " << array1[index_user][0][2] << endl;
                    cout << "New Loyalty Points are: " << array1[index_user][0][3] << endl;
                    cout << "See you again!!!" << endl;
                }
                else if(choice == "G" || choice == "g")//bronze to gold.
                {
                    //Dividing code into three parts as defined above. Changing second part depending on user account type preference.
                    string part1 = code.substr(0,4);
                    string part2 = code.substr(4,4);
                    string part3 = code.substr(8,4);
                    part2 = "0001";
                    code = part1 + part2 + part3;
                    array[index_user][3] = code;
                    array1[index_user][0][2] = "3";
                    int LP = stoi(array1[index_user][0][3]); //Loyalty points
                    LP = LP + 100;
                    array1[index_user][0][3] = to_string(LP);
                    cout << "Account type has been changed to Gold." << endl;
                    cout << "New account number is: " << array[index_user][3] << endl;
                    cout << "New Interest rate is: " << array1[index_user][0][2] << endl;
                    cout << "New Loyalty Points are: " << array1[index_user][0][3] << endl;
                    cout << "See you again!!!" << endl;
                }
            }
            system("pause");
        }
        else if(selection == 2)//Setting user transaction history to null and count to zero.
        {
            for(int k = 0; k < 10 ; k++)
            {
                array1[index_user][1][k] = "NULL";
            }
            array1[index_user][0][4] = "0";
            cout << "Transaction history has been deleted and defaulted." << endl;
            system("pause");
        }
        else if(selection == 3)
        {
            return;
        } 
    }            
}
void viewAccount(string array[][4], string array1[][2][10], int &count, string accounttype, int index )//View every detail about your account if your an user/any account if you are admin.
{
    if(accounttype=="user")//for users only
    {
        cout << "Username: " << array[index][0] << endl;
        cout << "Password: " << array[index][1] << endl;
        string temp = array[index][3];
        if (temp.substr(7) == "1")
        {
            cout << "Account Type: Gold" << endl;
        }
        else if (temp.substr(7) == "2")
        {
            cout << "Account Type: Silver" << endl;
        }
        else if (temp.substr(7) == "3")
        {
            cout << "Account Type: Bronze" << endl;
        }
        cout << "Account Number: " << array[index][3] << endl;
        cout << "Current Account Balance: " << array1[index][0][0] << endl;
        cout << "Savings Account Balance: " << array1[index][0][1] << endl;
        cout << "Interest Rate: " << array1[index][0][2] << endl;
        cout << "Loyalty Points: " << array1[index][0][3] << endl;
        cout << "Current Number of transactions: " << array1[index][0][4] << endl;
        int counter = stoi(array1[index][0][4]);
        cout << "Your transaction history is as follows: " << endl;
        for (int i = 0; i < counter; i++)
        {
            cout << "\t" << i + 1 << ": Rs." << array1[index][1][i] << endl;
        }
        system("pause");
    }
    else if (accounttype == "admin")//for admin. They can view, modify and delete.
    {
        cout << "Which user's account do you want to view? " << endl;
        for( int i = 3; i < count ; i++)
        {
            for(int j = 0; j < 4; j++)
            {
                if(j == 1 || j == 2)
                {
                    continue;
                }
                else
                {
                    cout << array[i][j] << " ";
                }
            }
            cout << endl;
        }
        int option;
        string code;
        cout << "\nEnter membership code of the user's account you wish to view: ";
        cin >> code;
        bool user_found = false;
        for(int i=0; i<count; i++)
        {
            if(code==array[i][3])//checking user code with the data in array. If found:-
            {
                user_found = true;
                int index_user = i;//storing that specific index to be used in viewing acc, and when deleting, modifying.
                cout << "Username: " << array[index_user][0] << endl;
                cout << "Password: " << array[index_user][1] << endl;
                string temp = array[index_user][3];//code of that user
                //checking the code 7th index(8th digit) to check account type
                if (temp.substr(7) == "1")
                {
                    cout << "Account Type: Gold" << endl;
                }
                else if (temp.substr(7) == "2")
                {
                    cout << "Account Type: Silver" << endl;
                }
                else if (temp.substr(7) == "3")
                {
                    cout << "Account Type: Bronze" << endl;
                }
                cout << "Account Number: " << array[index_user][3] << endl;
                cout << "Current Account Balance: " << array1[index_user][0][0] << endl;
                cout << "Savings Account Balance: " << array1[index_user][0][1] << endl;
                cout << "Interest Rate: " << array1[index_user][0][2] << endl;
                cout << "Loyalty Points: " << array1[index_user][0][3] << endl;
                cout << "Current Number of transactions: " << array1[index_user][0][4] << endl;
                int counter = stoi(array1[index_user][0][4]);
                cout << "The user's transaction history is as follows: " << endl;
                for (int i = 0; i < counter; i++)
                {
                    cout << "\t" << i + 1 << ": Rs." << array1[index_user][1][i] << endl;//printing out transaction history
                }
                deleteModifyAccount(array, count, array1, count, index_user, code);//calling the delete modify function so that admin can do whatever he wishes.
            }
        }
        if(!user_found)
        {
            cout << "\nCode not matched with any user in the database." << endl; 
        }
        system("pause");       
    }
}
void cashTransfer(string array[][4], string array1[][2][10], int count, int index)//Transferring cash from one user to another. User function.
{
    cout << "Welcome dear user to our cash deposit service!!! Hope you are having a wonderful day!!!" << endl;
    cout << "\nEnter the account number of the user you would like to send cash: ";//Entering code of the second user where first user wants to send cash
    string code;
    cin >> code;
    bool user_found = false;
    for(int i=0; i<count ;i++)
    {
        if(code==array[i][3])//checking code against data stored in array
        {
            user_found = true;
            int index_user = i;
            cout << "Enter the amount you would like to transfer: ";
            double amount;
            cin >> amount;
            cout << "Are you sure you would like to transfer this amount?\n1.Enter Yes to continue\n2.Enter No to go back" << endl;//asking user if he's sure he wants to transfer
            string choice;
            cout << "Your choice: ";
            cin >> choice;
            while(choice != "No" || choice != "no")
            {
                if(choice == "yes" || choice == "Yes")
                {
                    double temp_sender = stod(array1[index][0][0]);
                    double sender_balance = temp_sender - amount;
                    double temp_receiver = stod(array1[index_user][0][0]);
                    double receiver_balance = temp_receiver + amount;
                    array1[index][0][0] = to_string(sender_balance);
                    int tc_sender = stoi(array1[index][0][4]);//extracting sender transaction count(TC) in integer format
                    if (tc_sender == 10)//checking if senders TC is 10
                    {
                        removeElement(array, array1, index, tc_sender);//if it's 10, the remove last transaction in history and replacing with latest one
                    }
                    array1[index][1][tc_sender] = "-" + to_string(amount);//storing the amount sent to other user in senders transaction history(- because amount subtracted from money)
                    array1[index][0][4] = to_string(++tc_sender);//Incrementing TC and storing it
                    array1[index_user][0][0] = to_string(receiver_balance);
                    int tc_receiver = stoi(array1[index_user][0][4]);//extracting receiver transaction count(TC) in integer format
                    if (tc_receiver == 10)
                    {
                        removeElement(array, array1, index, tc_receiver);
                    }
                    array1[index_user][1][tc_receiver] = "+" + to_string(amount);//storing the amount received from other user in receiver's transaction history(+ because amount adds to money)
                    array1[index_user][0][4] = to_string(++tc_receiver);
                    loyaltyPointAddition(array, count, index, array1, amount);
                    cout << "Would you like a receipt or not?\nYes\nNo" << endl;
                    string option;
                    cout << "Your choice: ";
                    cin >> option;
                    if(option=="yes" || option=="YES" || option=="Yes")
                    {
                        cout << "Your sent an amount of Rs." << amount << " to " << array[index_user][0] << endl;
                        cout << "Your current balance is Rs." << array1[index][0][0] << endl;
                        cout << "We hope to see you again!!!" << endl;
                        break;
                    }
                    else if(option=="NO" || option=="no" || option == "No")
                    {
                        cout << "We hope to see you again!!!" << endl;
                        break;
                    }
                }
            }
        }
    }
    if (!user_found)
    {
        cout << "\nCode not matched with any user in the database." << endl;
    }
}

void loyaltyPointAddition(string array[][4], int count, int index, string array1[][2][10], double &money)//adding loyalty points after every transaction, withdrawal, payment.
{
    if (money<1000)
    {
        cout << "Since the total amount paid/deposited/withdrew is less than 1000, no loyalty points added." << endl;
    }
    if (money>=1000 && money<10000)
    {
        cout << "Since the total amount paid/deposited/withdrew is more than 1000 but less than 10000, 10 loyalty points added." << endl;
        int temp = stoi(array1[index][0][3]);//Loading loyalty points and storing into temp variable.
        array1[index][0][3] = to_string(temp + 10);//adding loyalty points depending on the amount withdrawn//paid//deposited.
    }
    if (money>=10000 && money<20000)
    {
        cout << "Since the total amount paid/deposited/withdrew is greater than 10000 but less than 20000, 25 loyalty points added." << endl;
        int temp = stoi(array1[index][0][3]);
        array1[index][0][3] = to_string(temp + 25);
    }
    if (money>=20000)
    {
        cout << "Since the total amount paid/deposited/withdrew is more than 20000, 50 loyalty points added." << endl;
        int temp = stoi(array1[index][0][3]);
        array1[index][0][3] = to_string(temp + 50);
    }
}

void loyaltyPointSubtraction(string array[][4], int count, int index, string array1[][2][10], double &money)//subtracting loyalty points if user wishes to use them upon utility payment.
{
    string choice;
    cout << "Would you like to use your loyalty point?(y/n) ";
    cin >> choice;
    if (choice == "y")
    {
        cout << "Your current loyalty points are: " << array1[index][0][3] << endl;
        cout << "\nYou can choose to use your loyalty points as follow: \n1. 25 points for 5 percent discount\n2. 50 points for 10 percent discount\n3. 75 points for 20 percent discount\n" << endl;
        cout << "Your choice: ";
        cin >> choice;
        if (choice == "1")
        {
            money = 0.95*money;
            int temp = stoi(array1[index][0][3]);//Loading loyalty points and storing into temp variable.
            array1[index][0][3] = to_string(temp - 25);//subtracting loyalty points depending on the amount /paid.
        }
        else if (choice == "2")
        {
            money = 0.90*money;
            int temp = stoi(array1[index][0][3]);
            array1[index][0][3] = to_string(temp - 50);
        }
        if (choice == "3")
        {
            money = 0.80*money;
            int temp = stoi(array1[index][0][3]);
            array1[index][0][3] = to_string(temp - 75);
        }
    }
    else if (choice == "n")
    {
        return;
    }
}

void cashDeposit(string array[][4], string array1[][2][10], int count, string array2[5][7])//User can go to admin to deposit money into his account.
{
    //The list of users and their data has not been added here as it is presumed that the user would be telling the admin their acc no. themselves as they deposit.
    cout << "Welcome dear user to our cash deposit service!!! Hope you are having a wonderful day!!!" << endl;
    cout << "Enter the account number of the user wishing to deposit his cash: " << endl;
    string code;
    cin >> code;
    for (int i = 0; i < count; i++)
    {
        if(code == array[i][3])
        {
            int index_user = i;
            //User can deposit cash in different curruncies.
            //If anything other than Pkr, its converted to pkr and deposited into user account.
            cout << "In which currency would you like to deposit your money?\nEnter 1 for Dollars.\nEnter 2 for Pounds.\nEnter 3 for Euros.\nEnter 4 for Dirhams.\nEnter 5 for Riyal.\nEnter 6 for Pkr.\nEnter 7 to go back." << endl;
   
            srand(time(NULL)); 
            int column_index = 1 + ( rand () % 6 );
    
            cout << "The exchange Rate for today is as follows: " << endl;//displaying exchange rate for that day generated by a random column number from exchange rate array.
            for(int i = 0; i < 5; i++ )
            {
                cout << endl;
                cout << array2[i][0] << ": " << array2[i][column_index] << endl;
            }
    
            cout << "\nYour choice: ";
            int option;
            cin >> option;

            double rate_dollars = stod(array2[0][column_index]);
            double rate_pounds = stod(array2[1][column_index]);
            double rate_euro = stod(array2[2][column_index]);
            double rate_dirham = stod(array2[3][column_index]);
            double rate_riyal = stod(array2[4][column_index]);

            if(option == 1)//Dollar to pkr.
            {
                cout << "\nEnter the amount in dollars you would like to deposit to your account: $ ";
                double amount_dollars;
                cin >> amount_dollars;
                double pkr = amount_dollars * rate_dollars;
                double old_balance = stod(array1[index_user][0][0]);
                double new_balance = old_balance + pkr;
                array1[index_user][0][0] = to_string(new_balance);
                int temp = stoi(array1[index_user][0][4]);//transaction count(string to integer)
                if (temp == 10)
                {
                    removeElement(array, array1, index_user, temp);//if transaction count is 10, remove last transaction in history and replace it with current one.
                }
                array1[index_user][1][temp] = "+" + to_string(pkr);//adding the deposited amount to transaction history
                array1[index_user][0][4] = to_string(++temp);//storing transaction count in array and incrementing it
                loyaltyPointAddition(array, count, index_user, array1, pkr);
                cout << "\nYour old balance was Rs." << old_balance << endl;
                cout << "You deposited an amount of $" << amount_dollars << " converted to Rs." << pkr << endl;
                cout << "Your new balance is Rs." << new_balance << endl;
                cout << "Pleasure doing business with you!!!" << endl;

            }
            else if(option == 2)//Pound to pkr
            {
                cout << "\nEnter the amount in pounds you would like to deposit to your account: ";
                double amount_pounds;
                cin >> amount_pounds;
                double pkr = amount_pounds * rate_pounds;
                double old_balance = stod(array1[index_user][0][0]);
                double new_balance = old_balance + pkr;
                array1[index_user][0][0] = to_string(new_balance);
                int temp = stoi(array1[index_user][0][4]);
                if (temp == 10)
                {
                    removeElement(array, array1, index_user, temp);
                }
                array1[index_user][1][temp] = "+" + to_string(pkr);
                array1[index_user][0][4] = to_string(++temp);
                loyaltyPointAddition(array, count, index_user, array1, pkr);
                cout << "\nYour old balance was Rs." << old_balance << endl;
                cout << "You deposited an amount of pounds " << amount_pounds << " converted to Rs." << pkr << endl;
                cout << "Your new balance is Rs." << new_balance << endl;
                cout << "Pleasure doing business with you!!!" << endl;

            }
            else if(option == 3)//Euro to pkr
            {
                cout << "\nEnter the amount in euros you would like to deposit to your account: ";
                double amount_euros;
                cin >> amount_euros;
                double pkr = amount_euros * rate_euro;
                double old_balance = stod(array1[index_user][0][0]);
                double new_balance = old_balance + pkr;
                array1[index_user][0][0] = to_string(new_balance);
                int temp = stoi(array1[index_user][0][4]);
                if (temp == 10)
                {
                    removeElement(array, array1, index_user, temp);
                }
                array1[index_user][1][temp] = "+" + to_string(pkr);
                array1[index_user][0][4] = to_string(++temp);
                loyaltyPointAddition(array, count, index_user, array1, pkr);
                cout << "\nYour old balance was Rs." << old_balance << endl;
                cout << "You deposited an amount of euros " << amount_euros << " converted to Rs." << pkr << endl;
                cout << "Your new balance is Rs." << new_balance << endl;
                cout << "Pleasure doing business with you!!!" << endl;

            }
            else if(option == 4)//Dirham to pkr
            {
                cout << "\nEnter the amount in dirhams you would like to deposit to your account: AED ";
                double amount_dirhams;
                cin >> amount_dirhams;
                double pkr = amount_dirhams * rate_dirham;
                double old_balance = stod(array1[index_user][0][0]);
                double new_balance = old_balance + pkr;
                array1[index_user][0][0] = to_string(new_balance);
                int temp = stoi(array1[index_user][0][4]);
                if (temp == 10)
                {
                    removeElement(array, array1, index_user, temp);
                }
                array1[index_user][1][temp] = "+" + to_string(pkr);
                array1[index_user][0][4] = to_string(++temp);
                loyaltyPointAddition(array, count, index_user, array1, pkr);
                cout << "\nYour old balance was Rs." << old_balance << endl;
                cout << "You deposited an amount of AED " << amount_dirhams << " converted to Rs." << pkr << endl;
                cout << "Your new balance is Rs." << new_balance << endl;
                cout << "Pleasure doing business with you!!!" << endl;

            }
            else if(option == 5)//Riyal to pkr
            {
                cout << "\nEnter the amount in riyal you would like to deposit to your account: SAR ";
                double amount_riyal;
                cin >> amount_riyal;
                double pkr = amount_riyal * rate_riyal;
                double old_balance = stod(array1[index_user][0][0]);
                double new_balance = old_balance + pkr;
                array1[index_user][0][0] = to_string(new_balance);
                int temp = stoi(array1[index_user][0][4]);
                if (temp == 10)
                {
                    removeElement(array, array1, index_user, temp);
                }
                array1[index_user][1][temp] = "+" + to_string(pkr);
                array1[index_user][0][4] = to_string(++temp);
                loyaltyPointAddition(array, count, index_user, array1, pkr);
                cout << "\nYour old balance was Rs." << old_balance << endl;
                cout << "You deposited an amount of SAR " << amount_riyal << " converted to Rs." << pkr << endl;
                cout << "Your new balance is Rs." << new_balance << endl;
                cout << "Pleasure doing business with you!!!" << endl;

            }
            else if(option == 6)//Only Pkr.
            {
                cout << "\nEnter the amount you would like to deposit to your account: ";
                double amount;
                cin >> amount;
                double old_balance = stod(array1[index_user][0][0]);
                double new_balance = old_balance + amount;
                array1[index_user][0][0] = to_string(new_balance);
                int temp = stoi(array1[index_user][0][4]);
                if (temp == 10)
                {
                    removeElement(array, array1, index_user, temp);
                }
                array1[index_user][1][temp] = "+" + to_string(amount);
                array1[index_user][0][4] = to_string(++temp);
                loyaltyPointAddition(array, count, index_user, array1, amount);
                cout << "Your old balance was Rs." << old_balance << endl;
                cout << "You deposited an amount of Rs." << amount << endl;
                cout << "Your new balance is Rs." << new_balance << endl;
                cout << "Pleasure doing business with you!!!" << endl;

            }
            else if(option == 7)
            {
                return;
            }
        }
    }
    cout << "\nCode not matched with any user in database." << endl;
}

void cashWithdrawal(string array[][4], string array1[][2][10], int count, int index, string array2[5][7])//Withdrawing cash from users account. User function.
{
    cout << "Welcome dear user to our cash deposit service!!! Hope you are having a wonderful day!!!" << endl;
    cout << "\nEnter the amount you would like to withdraw from your account: ";
    double amount;
    cin >> amount;
    double old_balance = stod(array1[index][0][0]);
    double new_balance = old_balance - amount;
    array1[index][0][0] = to_string(new_balance);
    int temp = stoi(array1[index][0][4]);
    if (temp == 10)
    {
        removeElement(array, array1, index, temp);
    }
    array1[index][1][temp] = "-" + to_string(amount);
    array1[index][0][4] = to_string(++temp);
    loyaltyPointAddition(array, count, index, array1, amount);
    //converting the amount withdrawn to different currencies available.
    cout << "Would you like to convert this amount to Dollars/Pounds/Euors/Dirham/Riyal?\nEnter Yes to proceed.\nEnter No to go back." << endl;
    srand(time(NULL)); 
    int column_index = 1 + ( rand () % 6 );
    cout << "The exchange Rate for today is as follows: " << endl;
    for(int i = 0; i < 5; i++ )
    {
        cout << endl;
        cout << array2[i][0] << ": " << array2[i][column_index] << endl;
    }
    string choice;
    cout << "\nYour choice: ";
    cin >> choice;
    if(choice == "YES" || choice == "yes" || choice == "Yes")
    {
        cout << "Enter 1 for Dollars.\nEnter 2 for Pounds.\nEnter 3 for Euros.\nEnter 4 for Dirhams.\nEnter 5 for Riyal.\nEnter 6 for Pkr." << endl;
        int option;
        cout << "Your choice: ";
        cin >> option;

        double rate_dollars = stod(array2[0][column_index]);
        double rate_pounds = stod(array2[1][column_index]);
        double rate_euro = stod(array2[2][column_index]);
        double rate_dirham = stod(array2[3][column_index]);
        double rate_riyal = stod(array2[4][column_index]);

        if(option == 1)
        {
            double dollars = amount/rate_dollars;
            cout << "Your old balance was Rs." << old_balance << endl;
            cout << "You withdrew an amount of Rs." << amount << " converted to $" << dollars << endl;
            cout << "Your new balance is Rs." << new_balance << endl;
            cout << "Pleasure doing business with you!!!" << endl;
        }
        else if(option == 2)
        {
            double pounds = amount/rate_pounds;
            cout << "Your old balance was Rs." << old_balance << endl;
            cout << "You withdrew an amount of Rs." << amount << " converted to " << pounds << " pounds." << endl;
            cout << "Your new balance is Rs." << new_balance << endl;
            cout << "Pleasure doing business with you!!!" << endl;
        }
        else if(option == 3)
        {
            double euros = amount/rate_euro;
            cout << "Your old balance was Rs." << old_balance << endl;
            cout << "You withdrew an amount of Rs." << amount << " converted to " << euros << " euros." << endl;
            cout << "Your new balance is Rs." << new_balance << endl;
            cout << "Pleasure doing business with you!!!" << endl;
        }
        else if(option == 4)
        {
            double dirhams = amount/rate_dirham;
            cout << "Your old balance was Rs." << old_balance << endl;
            cout << "You withdrew an amount of Rs." << amount << " converted to AED " << dirhams << endl;
            cout << "Your new balance is Rs." << new_balance << endl;
            cout << "Pleasure doing business with you!!!" << endl;
        }
        else if(option == 5)
        {
            double riyal = amount/rate_riyal;
            cout << "Your old balance was Rs." << old_balance << endl;
            cout << "You withdrew an amount of Rs." << amount <<  " converted to SAR " << riyal << endl;
            cout << "Your new balance is Rs." << new_balance << endl;
            cout << "Pleasure doing business with you!!!" << endl;
        }
        system("pause");
    }
    else if(choice == "NO" || choice == "no" || choice == "No")
    {
        cout << "Your old balance was Rs." << old_balance << endl;
        cout << "You withdrew an amount of Rs." << amount << endl;
        cout << "Your new balance is Rs." << new_balance << endl;
        cout << "Pleasure doing business with you!!!" << endl;
        system("pause");
    }    
}

void exchangeRate(string array2[5][7])//Exchange rate program//pretty self explanatory
{
    
    srand(time(NULL)); 
    int column_index = 1 + ( rand () % 6 );
    
    cout << "Welcome dear user!!! The exchange Rate for today is as follows: " << endl;
    for(int i = 0; i < 5; i++ )
    {
        cout << endl;
        cout << array2[i][0] << ": " << array2[i][column_index] << endl;
    }

    double rate_dollars = stod(array2[0][column_index]);
    double rate_pounds = stod(array2[1][column_index]);
    double rate_euro = stod(array2[2][column_index]);
    double rate_dirham = stod(array2[3][column_index]);
    double rate_riyal = stod(array2[4][column_index]);

    cout << "\nWhat do you want to do?" << endl;
    int option;
    int amount;
    
    cout << "\n1.Enter 1 for Dollar to Pkr or Pkr to Dollar.\n2.Enter 2 for Pound to Pkr or Pkr to Pound.\n3.Enter 3 for Euro to Pkr or Pkr to Euro.\n4.Enter 4 for Dirham to Pkr or Pkr to Dirham.\n5.Enter 5 for Riyal to Pkr or Pkr to Riyal." << endl;
    cout << "\nYour choice: ";
    cin >> option;
    if(option == 1)
    {
            cout << "A. Dollar to Pkr.\nB. Pkr to Dollar." << endl;
            cout << "A or B: ";
            string choice;
            cin >> choice;
            if (choice == "A" || choice == "a")//Dollar to PKR
            {
                cout << "Enter the amount of dollars you want converted to Pkr: $";
                cin >> amount;
                double Pkr = amount * rate_dollars;
                cout << "\nThe amount you receive in Pkr is Rs." << Pkr << endl;
                cout << "\nPleasure doing Buisness with you!!!" << endl;
            }
            else if(choice == "B" || choice == "b")//PKR to dollar
            {
                cout << "Enter the amount of Pkr you want to converted to Dollars: Rs.";
                cin >> amount;
                double dollars = amount/rate_dollars;
                cout << "\nThe amount you receive in dollars is $" << dollars << endl;
                cout << "\nPleasure doing buisness with you!!!" << endl;

            }
    }
    else if(option == 2)
    {
            cout << "A. Pound to Pkr.\nB. Pkr to Pound." << endl;
            cout << "A or B: ";
            string choice;
            cin >> choice;
            if (choice == "A" || choice == "a")//pounds to pkr
            {
                cout << "Enter the amount of pounds you want converted to Pkr: ";
                cin >> amount;
                double Pkr = amount * rate_pounds;
                cout << "\nThe amount you receive in Pkr is Rs." << Pkr << endl;
                cout << "\nPleasure doing Buisness with you!!!" << endl;
            }
            else if(choice == "B" || choice == "b")//pkr to pounds
            {
                cout << "Enter the amount of Pkr you want to converted to Pounds: Rs.";
                cin >> amount;
                double pounds = amount/rate_pounds;
                cout << "\nThe amount you receive in pounds is " << pounds << endl;
                cout << "\nPleasure doing buisness with you!!!" << endl;

            }
    }
    else if(option == 3)
    {
            cout << "A. Euro to Pkr.\nB. Pkr to Euro." << endl;
            cout << "A or B: ";
            string choice;
            cin >> choice;
            if (choice == "A" || choice == "a")//euros to pkr
            {
                cout << "Enter the amount of euros you want converted to Pkr: ";
                cin >> amount;
                double Pkr = amount * rate_euro;
                cout << "\nThe amount you receive in Pkr is Rs." << Pkr << endl;
                cout << "\nPleasure doing Buisness with you!!!" << endl;
            }
            else if(choice == "B" || choice == "b")//pkr to euros
            {
                cout << "Enter the amount of Pkr you want to converted to euros: Rs.";
                cin >> amount;
                double euros = amount/rate_euro;
                cout << "\nThe amount you receive in euros is " << euros << endl;
                cout << "\nPleasure doing buisness with you!!!" << endl;

            }
    }
    else if(option == 4)
    {
            cout << "A. Dirham to Pkr.\nB. Pkr to Dirham." << endl;
            cout << "A or B: ";
            string choice;
            cin >> choice;
            if (choice == "A" || choice == "a")//Dirham to pkr
            {
                cout << "Enter the amount of dirhams you want converted to Pkr: AED ";
                cin >> amount;
                double Pkr = amount * rate_dirham;
                cout << "\nThe amount you receive in Pkr is Rs." << Pkr << endl;
                cout << "\nPleasure doing Buisness with you!!!" << endl;
            }
            else if(choice == "B" || choice == "b")//Pkr to dirham
            {
                cout << "Enter the amount of Pkr you want to converted to dirhams: Rs.";
                cin >> amount;
                double dirhams = amount/rate_dirham;
                cout << "\nThe amount you receive in dirhams is AED" << dirhams << endl;
                cout << "\nPleasure doing buisness with you!!!" << endl;

            }
    }
    else if(option == 5)
    {
            cout << "A. Riyal to Pkr.\nB. Pkr to Riyal." << endl;
            cout << "A or B: ";
            string choice;
            cin >> choice;
            if (choice == "A" || choice == "a")//Riyal to pkr
            {
                cout << "Enter the amount of riyal you want converted to Pkr: SAR ";
                cin >> amount;
                double Pkr = amount * rate_riyal;
                cout << "\nThe amount you receive in Pkr is Rs." << Pkr << endl;
                cout << "\nPleasure doing Buisness with you!!!" << endl;
            }
            else if(choice == "B" || choice == "b")//pkr to riyal
            {
                cout << "Enter the amount of Pkr you want to converted to riyal: Rs.";
                cin >> amount;
                double riyal = amount/rate_riyal;
                cout << "\nThe amount you receive in riyal is SAR" << riyal << endl;
                cout << "\nPleasure doing buisness with you!!!" << endl;

            }
    }
    cout << "\nThankyou for stopping by at the Bank of Pain!!!" << endl;
    system("pause");
}
//Function to apply interest rates onto savings accounts.
//There is a separate process for when the login is from a user and when it is from an admin.
void interestRate(string array[][4], string array1[][2][10], int count, string accounttype, int pos)
{
    if (accounttype == "user") //Simply applies simple interest on the savings account based on the stored interest rate for the user.
    {
        double rate = stod(array1[pos][0][2]);
        double balance = stod(array1[pos][0][1]);
        double interest = balance * rate;
        balance += interest;
        array1[pos][0][1] = to_string(balance);
    }
    else if (accounttype == "admin") //Allows for the admin to apply compound interest onto the savings account of a user for a number of months as entered by the admin.
    {
        string input;
        int index; //User index
        int months; //Number of months for which to apply
        double rate; //Rate of interest
        double balance; //Savings account balance.
        cout << "Please enter the customer's account number: ";
        cin >> input;
        bool flag = false;
        for(int i = 0; i < count; i++) //Checking if the user has been found and saving their index position if true.
        {
            if (array[i][3] == input)
            {
                index = i;
                flag = true;
            }
        }
        if(!flag)
        {
            cout << "User not found. Please try again." << endl;
        }
        else if(flag)
        {
            cout << "Please enter the time duration for which you want to apply interest to the user's account(months): ";
            cin >> months;
            rate = stod(array1[index][0][2]) * 10;
            balance = stod(array1[index][0][1]);
            balance = balance * pow((1 + rate), (months/12)) - balance;
            array1[index][0][1] = to_string(balance);
            cout << "Savings account balance for user " << array[index][0] << " account number " << array[index][3] << " has been updated.\n";
        }
    }
    
}
//Function to remove the oldest transaction in the history of the user.
void removeElement(string array[][4], string array1[][2][10], int index, int &transactioncount)
{
    for(int i = 0; i < 9; i++)
    {
        array1[index][1][i] = array1[index][1][i + 1];
    }
    transactioncount--;
}