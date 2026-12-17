#include<iostream>
#include<string>
#include<fstream>
#include<iomanip>
#include<cstdio>
#include<limits>
using namespace std;

struct BOOKING
{
	string staff_id, staff_name, lab_code, lab_name, booking_date, start_time, end_time;
	int booking_id;
};

BOOKING bookings[100];
int booking_count = 0;

void load_history();
void display_menu();
void list_of_lab();
void lab_booking();
void booking_history();
void save_booking(const BOOKING& b);
void cancel_booking();
bool available_lab(const string& lab, const string& date, const string& start, const string& end);
int booking_ID();


int main()
{
	int menu = 0;
	load_history();

	do
	{
		display_menu();
		cout << "Enter your choice: ";
		cin >> menu;

		switch (menu)
		{
		case 1:
			list_of_lab();
			break;
		case 2:
			booking_history();
			break;
		case 3:
			lab_booking();
			break;
		case 4:
			cancel_booking();
			break;
		case 5:
			break;
		default:
			cout << "Invalid choice. Please choose again.";
			break;
		}
	} while (menu != 5);

	cout << "Thanks for using LAB BOOKING SYSTEM.\n";

	return 0;
}

void display_menu()
{
	cout << "\n\n==============================\n";
	cout << " WELCOME TO LAB BOOKING SYSTEM\n";
	cout << "==============================\n";
	cout << "1. Laboratory List\n";
	cout << "2. Booking History\n";
	cout << "3. Book A Laboratory\n";
	cout << "4. Cancel Booking\n";
	cout << "5. Exit\n";
	cout << "==============================\n";
}

void list_of_lab()
{
	cout << "\n============== LABORATORY LIST ============== \n";
	cout << "1. COMPUTER LAB A | Capacity:30 | Code:L001\n";
	cout << "2. COMPUTER LAB B | Capacity:30 | Code:L002\n";
	cout << "3. COMPUTER LAB C | Capacity:60 | Code:L003\n";
	cout << "4. COMPUTER LAB D | Capacity:70 | Code:L004\n";
	cout << "============================================= \n\n";
}

bool available_lab(const string& lab, const string& date, const string& start, const string& end)
{
	if (start >= end)
	{
		return false;
	}

	for (int i = 0;i < booking_count;i++)
	{
		if (bookings[i].lab_name == lab && bookings[i].booking_date == date)
		{
			if (end > bookings[i].start_time && start < bookings[i].end_time)
			{
				return false;
			}
		}

	}

	return true;
}

int booking_ID()
{
	int next_id = 1000;
	for (int i = 0;i < booking_count;i++)
	{
		if (bookings[i].booking_id >= next_id)
		{
			next_id = bookings[i].booking_id + 1;
		}
	}
	return next_id;
}

void lab_booking()
{
	BOOKING new_booking;

	cout << "\n\n============== LAB BOOKING ===============";
	cout << "\n============== LABORATORY LIST ============== \n";
	cout << "1. COMPUTER LAB A | Capacity:30 | Code:L001\n";
	cout << "2. COMPUTER LAB B | Capacity:30 | Code:L002\n";
	cout << "3. COMPUTER LAB C | Capacity:60 | Code:L003\n";
	cout << "4. COMPUTER LAB D | Capacity:70 | Code:L004\n";
	cout << "============================================= \n";
	cout << "Enter Staff ID: ";
	cin >> new_booking.staff_id;

	cout << "Enter Staff Name: ";
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	getline(cin, new_booking.staff_name);

	cout << "Enter Lab Code: ";
	cin >> new_booking.lab_code;
	cin.ignore(numeric_limits<streamsize>::max(), '\n');

	if (new_booking.lab_code == "L001" || new_booking.lab_code == "l001")
	{
		new_booking.lab_name = "COMPUTER LAB A";
	}

	else if (new_booking.lab_code == "L002" || new_booking.lab_code == "l002")
	{
		new_booking.lab_name = "COMPUTER LAB B";
	}

	else if (new_booking.lab_code == "L003" || new_booking.lab_code == "l003")
	{
		new_booking.lab_name = "COMPUTER LAB C";
	}

	else if (new_booking.lab_code == "L004" || new_booking.lab_code == "l004")
	{
		new_booking.lab_name = "COMPUTER LAB D";
	}

	else
	{
		cout << "Invalid Lab Code. Try again.";
		return;
	}

	cout << "Enter booking date (DD/MM/YY): ";
	getline(cin, new_booking.booking_date);
	cout << "Enter starting time (HHMM): ";
	getline(cin, new_booking.start_time);
	cout << "Enter ending time (HHMM): ";
	getline(cin, new_booking.end_time);


	if (!available_lab(new_booking.lab_name, new_booking.booking_date, new_booking.start_time, new_booking.end_time))
	{
		cout << "Error : Lab is alredy booked suring that time slot.\n";
		return;
	}
	else
	{
		new_booking.booking_id = booking_ID();
		cout << "Your booking ID is " << new_booking.booking_id;
		save_booking(new_booking);
		bookings[booking_count] = new_booking;
		booking_count++;
	}
}


void save_booking(const BOOKING& b)
{
	ofstream file("booking.txt", ios::app);

	if (!file.is_open())
	{
		cout << "Error : Unable to save booking record.\n";
		return;
	}
	else
	{
		file << b.booking_id << "|"
			<< b.staff_id << "|"
			<< b.staff_name << "|"
			<< b.lab_code << "|"
			<< b.lab_name << "|"
			<< b.booking_date << "|"
			<< b.start_time << "|"
			<< b.end_time << endl;

		file.close();

		cout << "\nBooking record saved successfully\n\n";
	}
}

void booking_history()
{
	ifstream file("booking.txt");
	string line;

	if (!file.is_open())
	{
		cout << "No previous booking history found.\n" << endl;
		return;
	}

	cout << "\n========== BOOKING HISTORY ==========\n";
	while (getline(file, line))
	{
		cout << line << endl;
	}

	file.close();

}

void cancel_booking()
{

	ifstream file("booking.txt");
	ofstream tempfile("temp.txt");

	string cancel_id;
	string line;
	bool found = false;

	cout << "Enter Booking ID: ";
	cin >> cancel_id;

	while (getline(file, line))
	{
		if (line.rfind(cancel_id, 0) == 0)
		{
			found = true;
		}
		else
		{
			tempfile << line << endl;
		}
	}

	file.close();
	tempfile.close();

	remove("booking.txt");
	rename("temp.txt", "booking.txt");


	if (found)
	{
		cout << "Booking cancelled successfully!\n\n";
	}
	else
	{
		cout << "Booking ID not found.\n\n";
	}
}

void load_history()
{
	ifstream file("booking.txt");

	if (!file)
	{
		return;
	}


	while (booking_count < 100 && file >> bookings[booking_count].booking_id)
	{
		file.ignore();
		getline(file, bookings[booking_count].staff_id, '|');
		getline(file, bookings[booking_count].staff_name, '|');
		getline(file, bookings[booking_count].lab_code, '|');
		getline(file, bookings[booking_count].lab_name, '|');
		getline(file, bookings[booking_count].booking_date, '|');
		getline(file, bookings[booking_count].start_time, '|');
		getline(file, bookings[booking_count].end_time);
		booking_count++;
	}

	file.close();
}