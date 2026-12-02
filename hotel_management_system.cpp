
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Customer
{
    string name;
    string phone;
    int roomNo;
    int days;
};

int main()
{
    Customer c;
    int choice;
    bool booked = false;

    int rooms[4] = {101, 102, 103, 104};
    string types[4] = {"Single", "Double", "Deluxe", "Suite"};
    int prices[4] = {1000, 1500, 2500, 4000};

    do
    {
        cout << "\n===== HOTEL MANAGEMENT SYSTEM =====" << endl;
        cout << "1. Book Room" << endl;
        cout << "2. View Available Rooms" << endl;
        cout << "3. Customer Details" << endl;
        cout << "4. Generate Bill" << endl;
        cout << "5. Exit" << endl;

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
            {
                if (booked)
                {
                    cout << "A room is already booked!" << endl;
                    break;
                }

                cout << "\nEnter Customer Name: ";
                cin >> ws;
                getline(cin, c.name);

                cout << "Enter Phone Number: ";
                cin >> c.phone;

                cout << "\nAvailable Rooms:" << endl;

                for (int i = 0; i < 4; i++)
                {
                    cout << rooms[i] << " - "
                         << types[i] << " - Rs."
                         << prices[i] << " per day" << endl;
                }

                cout << "\nEnter Room Number: ";
                cin >> c.roomNo;

                int index = -1;

                for (int i = 0; i < 4; i++)
                {
                    if (rooms[i] == c.roomNo)
                        index = i;
                }

                if (index == -1)
                {
                    cout << "Invalid Room Number!" << endl;
                    break;
                }

                cout << "Enter Number of Days: ";
                cin >> c.days;

                if (c.days <= 0)
                {
                    cout << "Invalid number of days!" << endl;
                    break;
                }

                booked = true;

                ofstream file("hotel_data.txt");
                file << c.name << endl;
                file << c.phone << endl;
                file << c.roomNo << endl;
                file << c.days << endl;
                file.close();

                cout << "\nRoom Booked Successfully!" << endl;
                break;
            }

            case 2:
                cout << "\nAvailable Rooms:" << endl;

                for (int i = 0; i < 4; i++)
                {
                    cout << rooms[i] << " - "
                         << types[i] << " - Rs."
                         << prices[i] << " per day" << endl;
                }
                break;

            case 3:
                if (booked)
                {
                    ifstream file("hotel_data.txt");

                    if (file)
                    {
                        getline(file, c.name);
                        getline(file, c.phone);
                        file >> c.roomNo >> c.days;
                        file.close();
                    }

                    cout << "\nCustomer Name: " << c.name << endl;
                    cout << "Phone: " << c.phone << endl;
                    cout << "Room Number: " << c.roomNo << endl;
                    cout << "Days: " << c.days << endl;
                }
                else
                {
                    cout << "No customer booking found!" << endl;
                }
                break;

            case 4:
                if (booked)
                {
                    int index = c.roomNo - 101;
                    int total = prices[index] * c.days;

                    cout << "\n===== HOTEL BILL =====" << endl;
                    cout << "Customer: " << c.name << endl;
                    cout << "Room Number: " << c.roomNo << endl;
                    cout << "Days: " << c.days << endl;
                    cout << "Price Per Day: Rs."
                         << prices[index] << endl;
                    cout << "Total Amount: Rs."
                         << total << endl;

                    ofstream bill("hotel_bill.txt");
                    bill << "Hotel Bill\n";
                    bill << "Customer: " << c.name << endl;
                    bill << "Room: " << c.roomNo << endl;
                    bill << "Days: " << c.days << endl;
                    bill << "Total: Rs." << total << endl;
                    bill.close();

                    cout << "Bill saved successfully!" << endl;
                }
                else
                {
                    cout << "Please book a room first!" << endl;
                }
                break;

            case 5:
                cout << "Thank you for visiting!" << endl;
                break;

            default:
                cout << "Invalid choice!" << endl;
        }

    } while (choice != 5);

    return 0;
}
