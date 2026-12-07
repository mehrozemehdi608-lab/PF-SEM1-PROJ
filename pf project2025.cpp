#include<iostream>
#include<string>
#include<fstream>                               // Libraries used in this C++ code 
#include<iomanip>
using namespace std;

// Declaring constants

const int Max_product = 100;
const int max_sales = 200;


// Formation of struct product

struct Product
{
	int id;
	string name;
	float pkr;
	int qty;
	int soldCount;
};

// Formation of struct sale

struct Sale
{
	int productID;
	int quantitySold;
	float totalPrice;
};

// Initialization 

Product products[Max_product];
Sale sales[max_sales];
float totrev = 0;
int salecount = 0;
int productcount = 0;


// Function to save the data


void saveData()
{
	ofstream productFile("products.txt");
	ofstream salesFile("sales.txt");

	for (int i = 0; i < productcount; i++)
	{
		productFile << products[i].id << " " << products[i].name << " " << products[i].pkr << " " << products[i].qty << " " << products[i].soldCount << endl;
	}

	for (int i = 0; i < salecount; i++)
	{
		salesFile << sales[i].productID << " " << sales[i].quantitySold << " " << sales[i].totalPrice << endl;
	}

	productFile.close();
	salesFile.close();
}


// Function to view the Inventory

void viewprod()
{
	Product p;

	if (productcount == 0)
	{
		cout << "\nReminder!! No Products are in your Inventory. " << endl;
	}
	else
	{
		cout << setw(80) << setfill('-') << endl;
		cout << setw(6) << setfill(' ') << "ID" << setw(12) << setfill(' ') << "NAME" << setw(10) << setfill(' ') << "PKR" << setw(6) << setfill(' ') << "QTY" << endl;
		cout << setw(55) << setfill('-') << endl;
		for (int i = 0; i < productcount; i++)
		{
			cout << setw(6) << setfill(' ') << products[i].id << setw(12) << setfill(' ') << products[i].name << setw(10) << setfill(' ') << products[i].pkr << setw(6) << setfill(' ') << products[i].qty << endl;
		}
		cout << setw(80) << setfill('-');

	}

	saveData();
	return;
}


// Function to find the product by " ID "

int findProductByID(int id)
{
	for (int i = 0; i < productcount; i++)
	{
		if (products[i].id == id)
		{
			return i;
		}
	}
	return -1;
}


// Function to find the product by " NAME  "

int findProductByName(const string name)
{
	for (int i = 0; i < productcount; i++)
	{
		if (products[i].name == name)
			return i;
	}

	return -1;
}


// Function to add a new product


void addproduct()
{
	viewprod();

	if (productcount >= Max_product) {
		cout << "\n!! Inventory is Full (No Further Products can be Added) !!" << endl;
		return;
	}

	Product p;
	int id;
	while (true)
	{
		cout << "\nEnter the ID of the product: " << endl;

		while (!(cin >> id) || (id < 0))
		{
			cout << "Invalid Input. Please Enter a number." << endl;
			cin.clear();
			cin.ignore(1000, '\n');
		}
		cin.ignore();
		if (findProductByID(id) == -1)
		{
			p.id = id;
			break;
		}
		else
		{
			cout << "Product with this ID already exists. Try with some different ID." << endl;
		}
	}


	while (true)
	{
		cout << "\nEnter the name of product(must not be a complete number): " << endl;
		getline(cin, p.name);
		bool valid = true;

		for (int i = 0; i < p.name.length(); i++)
		{
			char c = p.name[i];
			if (!isalpha(c) && c != ' ') {
				cout << "Invalid Input. Please enter only letters." << endl;
				valid = false;
				break;
			}
		}

		if (valid && findProductByName(p.name) != -1)
		{
			cout << "\nProduct with this NAME already exists. Please enter a different name.\n";
			valid = false;
		}
		if (valid)
			break;

	}

	cout << endl;

	cout << "\nEnter the quantity of product: " << endl;

	while (!(cin >> p.qty) || (p.qty < 0)) {
		cout << "Invalid Input. Please enter a number: " << endl;
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();

	cout << "Enter the price of product: " << endl;

	while (!(cin >> p.pkr) || (p.pkr < 0)) {
		cout << "Invalid Input. Please enter a number: " << endl;
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();


	p.soldCount = 0;
	products[productcount++] = p;
	saveData();


	cout << "Congrats! New Product added Succesfully... " << endl;
}


// Function to update the product


void update()
{

	int id;
input:
	cout << "\nEnter the ID of the product to update: " << endl;

	while (!(cin >> id) || (id < 0))
	{
		cout << "Invalid Input. Please enter a number: " << endl;
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();

	int index = findProductByID(id);

	if (index == -1)
	{
		cout << "Sorry! Product not Found. Try Again..\n";
		goto input;
	}

	cout << setw(80) << setfill('-') << endl;
	cout << setw(6) << setfill(' ') << "ID" << setw(12) << setfill(' ') << "NAME" << setw(10) << setfill(' ') << "PKR" << setw(6) << setfill(' ') << "QTY" << endl;
	cout << setw(6) << setfill(' ') << products[index].id << setw(12) << setfill(' ') << products[index].name << setw(10) << setfill(' ') << products[index].pkr << setw(6) << setfill(' ') << products[index].qty << endl;
	cout << setw(80) << setfill('-') << endl;

	cout << "Enter the  new quantitiy of product: " << endl;

	while (!(cin >> products[index].qty) || (products[index].qty < 0))
	{
		cout << "Invalid Input. Please enter a number: " << endl;
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();

	cout << "Enter the  new price of product: " << endl;

	while (!(cin >> products[index].pkr) || (products[index].pkr < 0))
	{
		cout << "Invalid Input. Please enter a number: " << endl;
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();

	saveData();
	cout << "Congrats! Product Updated Succesfully..." << endl;

}

// Function to delete the product


void dlt()
{

	if (productcount == 0)
	{
		cout << "\nReminder!! No Products are in your Inventory. " << endl;
		return;
	}

	int id;
input:
	cout << "\nEnter the ID of the Product to Delete: " << endl;

	while (!(cin >> id) || (id < 0))
	{
		cout << "\nInvalid input. Please enter a number: " << endl;
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();

	int index = findProductByID(id);

	if (index == -1)
	{
		cout << "Sorry! Product not Found. Try Again..." << endl;
		goto input;
	}

	cout << setw(80) << setfill('-') << endl;
	cout << setw(6) << setfill(' ') << "ID" << setw(12) << setfill(' ') << "NAME" << setw(10) << setfill(' ') << "PKR" << setw(6) << setfill(' ') << "QTY" << endl;
	cout << setw(6) << setfill(' ') << products[index].id << setw(12) << setfill(' ') << products[index].name << setw(10) << setfill(' ') << products[index].pkr << setw(6) << setfill(' ') << products[index].qty << endl;
	cout << setw(80) << setfill('-') << endl;


	for (int i = index; i < productcount - 1; i++)
	{
		products[i] = products[i + 1];
	}
	productcount--;

	cout << "\nCongrats! Product Deleted Succesfully..." << endl;

	saveData();
}


// Function to search the product either by " ID " or by " NAME "


void searchprd()

{

	string choice;
	cout << "\nSearch by: " << endl;
	cout << "\n1.ID\n2.Name" << endl;

	do
	{
		cout << "\nEnter choice : ";
		getline(cin, choice);
	} while (choice != "1" && choice != "2");

	if (choice == "1")
	{
		int id;
	input:
		cout << "\nEnter the ID of the product: " << endl;

		while (!(cin >> id) || (id < 0))
		{
			cout << "Invalid input. Please enter a number." << endl;
			cin.clear();
			cin.ignore(1000, '\n');
		}
		cin.ignore();

		int index = findProductByID(id);

		if (index == -1)

		{
			cout << "Not found.\n";
			goto input;
		}
		else
		{
			cout << setw(80) << setfill('-') << endl;
			cout << setw(6) << setfill(' ') << "ID" << setw(12) << setfill(' ') << "NAME" << setw(10) << setfill(' ') << "PKR" << setw(6) << setfill(' ') << "QTY" << endl;
			cout << setw(6) << setfill(' ') << products[index].id << setw(12) << setfill(' ') << products[index].name << setw(10) << setfill(' ') << products[index].pkr << setw(6) << setfill(' ') << products[index].qty << endl;
			cout << setw(80) << setfill('-') << endl;
		}
	}
	else if (choice == "2")
	{
		string name;
	input_:
		cout << "\nEnter the name of product (must not be a complete number): " << endl;

		while (true)
		{
			getline(cin, name);
			bool valid = true;
			for (int i = 0; i < name.length(); i++)
			{
				char c = name[i];
				if (!isalpha(c) && c != ' ')
				{
					cout << "Invalid input. Please enter only letters." << endl;
					valid = false;
					break;
				}
			}
			if (valid)
				break;
		}
		cout << endl;

		int index = findProductByName(name);
		if (index == -1)
		{
			cout << "Not found.\n";
			goto input_;
		}
		else
		{
			cout << setw(80) << setfill('-') << endl;
			cout << setw(6) << setfill(' ') << "ID" << setw(12) << setfill(' ') << "NAME" << setw(10) << setfill(' ') << "PKR" << setw(6) << setfill(' ') << "QTY" << endl;
			cout << setw(6) << setfill(' ') << products[index].id << setw(12) << setfill(' ') << products[index].name << setw(10) << setfill(' ') << products[index].pkr << setw(6) << setfill(' ') << products[index].qty << endl;
			cout << setw(80) << setfill('-') << endl;

		}
	}

	saveData();
}


// Function to make sales of the product

void recordSale()
{

	if (productcount == 0)
	{
		cout << "Sorry, No products available to sell.\n";
		return;
	}

	int id1, quanty;

input:

	cout << "Enter the ID of the product you want to sell: " << endl;

	while (!(cin >> id1) || (id1 < 0))
	{
		cout << "Invalid Input. Please enter a number: " << endl;
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();

	int index = findProductByID(id1);

	if (index == -1)
	{
		cout << "Sorry! Product not found. Try Again...\n";
		goto input;
	}

input_:

	cout << "\nEnter the quantity of product to sell: " << endl;

	while (!(cin >> quanty) || (quanty < 0))
	{
		cout << "Invalid input. Please enter a number." << endl;
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();

	if (quanty > products[index].qty)
	{
		cout << "Sorry! Not enough Stock Available! Try with someother quantity: \n";
		goto input_;
	}

	float bill = quanty * products[index].pkr;

	// Implementation of discount policy

	bool discount = false;

	if (bill >= 10000 && bill <= 20000)
	{
		bill *= 0.95;
		discount = true;
	}
	else if (bill > 20000)
	{
		bill *= 0.85;
		discount = true;
	}
	else
		discount = false;

	products[index].qty -= quanty;
	products[index].soldCount += quanty;


	sales[salecount].productID = id1;
	sales[salecount].quantitySold = quanty;
	sales[salecount].totalPrice = bill;
	salecount++;
	totrev += bill;


	if (discount == true)
	{
		cout << "Sale recorded. Bill (Discount Granted) : " << bill << endl;
	}
	else if (discount == false)
	{
		cout << "Sale recorded. Bill (Discount not Granted) : " << bill << endl;
	}

	saveData();
}


// Function to show the total sales of the day


void showSales()
{

	if (salecount == 0)
	{
		cout << "No sales recorded yet.\n";
		return;
	}

	cout << endl;
	cout << setw(50) << setfill('-') << "" << "\n";
	cout << " \tSales Report \n";
	cout << setw(50) << setfill('-') << "" << endl;


	for (int i = 0; i < salecount; i++)
	{

		cout << setw(80) << setfill('-') << endl;
		cout << setw(6) << setfill(' ') << "ID" << setw(15) << setfill(' ') << "QTY SOLD" << setw(15) << setfill(' ') << "TOTAL PRICE" << endl;
		cout << setw(6) << setfill(' ') << sales[i].productID << setw(12) << setfill(' ') << sales[i].quantitySold << setw(10) << setfill(' ') << sales[i].totalPrice << endl;
		cout << setw(80) << setfill('-') << endl;
	}

}


// Function to show the top selling product of the day


void showTopSelling()
{

	if (productcount == 0)
	{
		cout << "No products.\n";
		return;
	}

	int maxSold = 0;

	for (int i = 0; i < productcount; i++)
	{
		if (products[i].soldCount > maxSold)
		{
			maxSold = products[i].soldCount;
		}
	}

	if (maxSold == 0)
	{
		cout << "No products sold yet.\n";
		return;
	}

	cout << "\nHey Congrats! Your Top Selling Product(s) is/are: \n";

	for (int i = 0; i < productcount; i++)
	{
		if (products[i].soldCount == maxSold)
		{
			cout << products[i].name << " (Sold: " << products[i].soldCount << ")\n";
		}
	}
	saveData();
}

// Function to show the total revenue generated through sales


void showRevenue()
{

	cout << "Total Revenue Generated: " << totrev << endl;

}


// Function to trnasfer data to text files through file handling


void loadData()
{

	ifstream productFile("products.txt");
	ifstream salesFile("sales.txt");

	if (productFile.is_open())
	{
		Product p;
		while (productFile >> p.id >> p.name >> p.pkr >> p.qty >> p.soldCount)
		{
			products[productcount++] = p;
		}
		productFile.close();
	}

	if (salesFile.is_open())
	{
		Sale s;
		while (salesFile >> s.productID >> s.quantitySold >> s.totalPrice)
		{
			sales[salecount++] = s;
			totrev += s.totalPrice;
		}
		salesFile.close();
	}
}


// Function to clear up all the inventory


void clearData()
{
	ofstream productFile("products.txt");
	ofstream salesFile("sales.txt");
	productFile.close();
	salesFile.close();
	productcount = 0;
	salecount = 0;
	totrev = 0;
}

// Start of main function

int main()
{

	string choice;
	loadData();

	do
	{
		cout << setw(80) << setfill('-');
		cout << "\n===== INVENTORY & SALES TRACKER =====\n";
		cout << setw(60) << setfill('-');
		cout << "\n1. Add Product\n";
		cout << "2. Update Product\n";
		cout << "3. Delete Product\n";
		cout << "4. View Inventory\n";
		cout << "5. Search Product\n";
		cout << "6. Record Sale\n";
		cout << "7. View All Sales\n";
		cout << "8. Top Selling Product\n";
		cout << "9. Total Revenue\n";
		cout << "10. Clear All Data from Inventory\n";
		cout << "11. Exit\n";
		cout << setw(60) << setfill('-');
		cout << "\nEnter choice: ";
		getline(cin, choice);
		if (choice == "1")
		{
			addproduct();
		}
		else if (choice == "2")
		{
			update();
		}
		else if (choice == "3")
		{
			dlt();
		}
		else if (choice == "4")
		{
			viewprod();
		}
		else if (choice == "5")
		{
			searchprd();
		}
		else if (choice == "6")
		{
			recordSale();
		}
		else if (choice == "7")
		{
			showSales();
		}
		else if (choice == "8")
		{
			showTopSelling();
		}
		else if (choice == "9")
		{
			showRevenue();
		}
		else if (choice == "10")
		{
			clearData();
			cout << "Data cleared successfully.\n";
		}
		else if (choice == "11")
		{
			cout << "Exit- Thanks for Using it.\n";
		}
		else
		{
			cout << "Invalid choice.\n";
		}
		if (choice != "10")
			saveData();
	} while
		(choice != "11");

	return 0;

}




