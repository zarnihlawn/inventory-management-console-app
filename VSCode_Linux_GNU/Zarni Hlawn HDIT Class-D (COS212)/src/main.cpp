#include <iostream>
#include <fstream>
#include <string>
#include <cstring>


using namespace std;


class product{
public:
    char id[10];
    char type[20];

protected:
    char name [50];
    int quantity;
public:
    virtual void AddData() {
            cout << "\n\x1B[33mEnter id: \033[0m";
            cin >> id;
            cout << "\x1B[33mEnter name: \033[0m";
            cin >> name;
            cout << "\x1B[33mEnter type: \033[0m";
            cin >> type;
            cout << "\x1B[33mEnter quantity: \033[0m";
            cin >> quantity;
            cout << "\n";
        }
        virtual void DisplayData() {
            cout << name <<" "<< id << " " << type << " " <<quantity << endl;
        }
        virtual void ModifyData() {
            char tempName[50];
            char tempType[20];
            int tempQty;
            cout << "Enter new data for update\n";
            cout << "\x1B[31mEnter new name: \033[0m";
            cin >> tempName;
            cout << "\x1B[31mEnter new type(option = Electronics, Furniture, Household): \033[0m";
            cin >> tempType;
            cout << "\x1B[31mEnter new quantity: \033[0m";
            cin >> tempQty;
            strcpy(name, tempName);
            strcpy(type, tempType);
            quantity = tempQty;
        }

        virtual void LimitProductType() {
            cout << "Invalid Option";
        }
        virtual void LimitProductId() {
            cout << "Invalid Option";
        }

};
class limitProductType : public product {
public:
    void LimitProductType() {
        do {

            if (strcmp(type, "Electronics") != 0 && strcmp(type, "Furniture") != 0 && strcmp(type, "Household") != 0) {
                cout << "\n\x1B[31mThat is not an Option(Electronics, Furniture, Household) !!! \033[0m \n";
                cout << "\x1B[31mData is not written \033[0m\n\n";
                break;

            } else {
                break; 
            }
        } while (true);
    }
};



int main()
{
// Object Created
    product p1;

    char answer;
    int choice;
    bool tempBool = true; 

    cout << "\x1B[96m===== Main Menu ===== \033[0m\n\n \x1B[92m1.\033[0m Add a new product to the file.\n \x1B[92m2.\033[0m Modifies the details of an existing product.\n \x1B[92m3.\033[0m Displays the product details from the file.\n \x1B[92m4.\033[0m Exit\n\n";
    cout << "\x1B[96mMenu(1 or 2 or 3 or 4): \033[0m";
    cin >> choice;

    do
    {

// ======== 1. Add Operation ========

        if (choice == 1)
        {
            ofstream outfile("PRODUCT.dat", ios::binary | ios::app);
            do
            {
                p1.AddData();
                    if (strcmp(p1.type, "Electronics") != 0 &&
                        strcmp(p1.type, "Furniture") != 0 &&
                        strcmp(p1.type, "Household") != 0) {
                        limitProductType* lpt1 = new limitProductType();
                        lpt1->LimitProductType();
                        delete lpt1;
                    } else {
                        outfile.write((char*)&p1, sizeof(p1));
                        p1.DisplayData();
                        cout << "\x1B[92mData is written in file\033[0m\n";
                    } 
                
                
                cout << "\x1B[96mDo you want to continue?\033[0m(\x1B[32mY\033[0m/\x1B[91mn\033[0m): ";
                cin >> answer;
            } while (answer == 'y' || answer == 'Y');
            outfile.close();

        }


// ======= 2. Modify Operation ========

        else if (choice == 2)
        {
            int tempAns;
            cout << "\n\x1B[96mChoose an Option \033[0m \n \x1B[92m1.\033[0m Edit(one line) \n \x1B[92m2.\033[0m Delete(one line) \n\x1B[96mEnter: \033[0m";
            cin >> tempAns;
        
        do{

// ======= 2.1 Edit Operation ========

            if (tempAns == 1) {
                char subId[10];
                bool found = false;
                cout << "\x1B[96mEnter Product ID you want to update: \033[0m";
                cin >> subId;
                fstream in_out("PRODUCT.dat", ios::binary | ios::in | ios::out);
                if (in_out.is_open())
                {
                    while (in_out.read((char*)&p1, sizeof(p1)))
                    {
                        if (strcmp(p1.id, subId) == 0)
                        {
                            p1.DisplayData();
                            p1.ModifyData();
                            if (strcmp(p1.type, "Electronics") != 0 &&
                                strcmp(p1.type, "Furniture") != 0 &&
                                strcmp(p1.type, "Household") != 0) {
                                limitProductType* lpt1 = new limitProductType();
                                lpt1->LimitProductType();
                                delete lpt1;
                                
                            } else {
                                in_out.seekp(in_out.tellg() - std::streamoff(sizeof(p1)), ios::beg);
                                in_out.write((char*)&p1, sizeof(p1));
                                found = true;
                                cout << "\x1B[92mSuccessfully Updated\033[0m\n";
                                break;
                            }
                            break;
                        }
                    }
                    if (found == false)
                    {
                        cout << "\x1B[31mProduct is not found in the file \033[0m\n";
                    }break;
                } 
                else
                {
                    cout << "\x1B[31mFile can't open in operation\033[0m \n ";
                }
                in_out.close();
                break;
            }

// ======= 2.2 Delete Operation ========


    else if (tempAns == 2) {
    char subId[10];
    bool found = false;
    cout << "\x1B[96mEnter Product ID you want to delete: \033[0m";
    cin >> subId;
    fstream in_out("PRODUCT.dat", ios::binary | ios::in | ios::out);

    if (in_out.is_open()) {
        fstream tempFile("TEMP.dat", ios::binary | ios::out);

        while (in_out.read((char*)&p1, sizeof(p1))) {
            if (strcmp(p1.id, subId) != 0) {
                tempFile.write((char*)&p1, sizeof(p1));
            } else {
                found = true;
            }
        }

        in_out.close();
        tempFile.close();

        if (found) {
            remove("PRODUCT.dat");
            rename("TEMP.dat", "PRODUCT.dat");
            cout << "\x1B[92mProduct Successfully Deleted\033[0m\n";
        } else {
            remove("TEMP.dat");
            cout << "\x1B[31mProduct not found\033[0m\n";
        }
    } else {
        cout << "\x1B[31mFile operation error\033[0m\n";
    }
    break;

}


// ======= 2.3 Invalid =======

            else {
                cout << "\x1B[31mThat is not an Option(1 - Edit, 2 - Delete)\033[0m \n ";
                cout << "\x1B[96mPlease Re-enter: \033[0m";
                cin >> tempAns;
            }
            
        } while(tempAns!= 1 || tempAns != 2);
            
        }





// ======== 3. Display Operation ========

        else if(choice == 3)
        {
            ifstream infile("PRODUCT.dat", ios::binary);
            if (infile.is_open())
            {
                while (infile.read((char*)&p1, sizeof(p1)))
                {
                    p1.DisplayData();
                }
                infile.close();
            }
            else
            {
                cout << "\x1B[31mFile is not open at reading operation\033[0m";
            }
        }





// ======= 4. Exit Operation ========

        else if (choice == 4) {
            cout << "\x1B[92mExiting the program. Goodbye!\033[0m" << endl;
            break;
        }






// ======== Error Operation ========

        else {
            cout << "\x1B[91mInvalid choice. Please select a valid option. \033[0m \n" << endl;
        }



        cout << "\x1B[96mMenu(1 or 2 or 3 or 4): \033[0m";
        cin >> choice;




    } while (choice == 1 || choice == 2|| choice == 3 || choice == 4);

    return 0;
}