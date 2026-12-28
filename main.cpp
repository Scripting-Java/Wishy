#include <iostream>
#include <string>
#include <vector>
using namespace std;

string name;
int age;
int wishlistNum = 0;

// Wishlist Structure
struct Wishlist
{
    string name;
    vector<string> items;
};
// wishlists holder
vector<Wishlist> wishlists;

// display title/header text
int displayTextFunc(string toDisplay)
{
    cout << "==============================================================" << endl;
    cout << "                 " << toDisplay << endl;
    cout << "==============================================================" << endl;
    return 0;
}

// display a question
int displayQ(string q)
{
    cout << "**************************************************************" << endl;
    cout << "                 " << q << endl;
    cout << "**************************************************************" << endl;
    return 0;
}

// collecting age for reccomendations
int collectAge()
{
    displayQ("How Old Are You?");
    cin >> age;
    while (cin.fail())
    {
        cin.clear();
        // realistically you're not typing in >100 numbers
        cin.ignore(100, '\n');
        displayQ("Please Enter A Valid Age");
        cin>>age;
    }
    return 0;
}

// start wishy, collect name, collect age
int startUp()
{
    displayTextFunc("Wishy");
    displayQ("What Is Your Name?");
    cin >> name;
    collectAge();
    displayTextFunc("Welcome " + name);
    return 0;
}

// declaration of main loop, but defined later
int mainChoices();

// delete an item from the wishlist.
//  pointer to the wishlist, item index
int deleteItem(Wishlist &w1, size_t i)
{
    w1.items.erase(w1.items.begin() + i);
    return 0;
}

int createWishlist()
{
    wishlistNum++;
    displayTextFunc("Wishlist #" + to_string(wishlistNum));
    displayQ("What Would You Like To Name It?");
    string name;
    getline(cin >> ws, name);
    Wishlist w1;
    w1.name = name;
    int choice = 0;
    while (choice != 3)
    {
        cout << "What would you like to do?" << endl;
        cout << "1. Add Item" << endl;
        cout << "2. Edit" << endl;
        cout << "3. Exit To Main Screen" << endl;
        cin >> choice;
        while (cin.fail())
        {
            cin.clear();
            // realistically you're not typing in >100 numbers
            cin.ignore(100, '\n');
            displayQ("Please Enter 1, 2, or 3");
            cin>>choice;
        }
        if (choice == 1)
        {
            string item;
            cout << "What would you like to add?";
            getline(cin >> ws, item);
            w1.items.push_back(item);
        }
        if (choice == 2)
        {
            for (size_t i = 0; i < w1.items.size(); i++)
            {
                cout << i + 1 << ". " << w1.items[i] << endl;
                cout << "Edit this Item? 1. Yes, 2. No" << endl;
                int tempChoice;
                cin >> tempChoice;
                while (cin.fail())
                {
                    cin.clear();
                    // realistically you're not typing in >100 numbers
                    cin.ignore(100, '\n');
                    displayQ("Please Enter 1 or 2");
                    cin>>tempChoice;
                }
                if (tempChoice == 1)
                {
                    cout << "Would you like to 1. Change It or 2. Delete It?" << endl;
                    int tempchoice2;
                    cin >> tempchoice2;
                    while (cin.fail())
                    {
                        cin.clear();
                        // realistically you're not typing in >100 numbers
                        cin.ignore(100, '\n');
                        displayQ("Please Enter 1 or 2");
                        cin>>tempchoice2;
                    }
                    if (tempchoice2 == 1)
                    {
                        cout << "What would you like to change it to?" << endl;
                        string newItem;
                        getline(cin >> ws, newItem);
                        w1.items[i] = newItem;
                    }
                    if (tempchoice2 == 2)
                    {
                        deleteItem(w1, i);
                        break;
                    }
                }
            }
        }
    }
    wishlists.push_back(w1);
    return 0;
}

int viewEditWishlist()
{
    if (wishlistNum == 0)
        displayTextFunc("You Have No Wishlists!");
    for (int i = 0; i < wishlistNum; i++)
    {
        cout << wishlists[i].name << endl;
        cout << "1. Edit, 2. Delete, 3. Skip" << endl;
        int tempChoice;
        cin >> tempChoice;
        while (cin.fail())
        {
            cin.clear();
            // realistically you're not typing in >100 numbers
            cin.ignore(100, '\n');
            displayQ("Please Enter 1, 2, or 3");
            cin>>tempChoice;
        }
        Wishlist &w1 = wishlists[i];
        if (tempChoice == 1)
        {
            for (size_t i = 0; i < w1.items.size(); i++)
            {
                cout << i + 1 << ". " << w1.items[i] << endl;
                cout << "1. Edit, 2. Delete, 3. Skip" << endl;
                int tempChoice2;
                cin >> tempChoice2;
                while (cin.fail())
                {
                    cin.clear();
                    // realistically you're not typing in >100 numbers
                    cin.ignore(100, '\n');
                    displayQ("Please Enter 1, 2, or 3");
                    cin>>tempChoice2;
                }
                if (tempChoice2 == 1)
                {
                    cout << "What would you like to change it to?" << endl;
                    string newItem;
                    getline(cin >> ws, newItem);
                    w1.items[i] = newItem;
                }
                if (tempChoice2 == 2)
                {
                    deleteItem(w1, i);
                    break;
                }
            }
            displayTextFunc("No more items to edit, returning to main screen!");
        }
        if (tempChoice == 2)
        {
            wishlists.erase(wishlists.begin() + i);
            wishlistNum--;
            break;
        }
    }
    return 0;
}

int mainChoices()
{
    int choice = 0;
    while (choice != 4)
    {
        cout << "#@#@#@#@#@#@#@#@#@#@#@#@#@#@#@#@#@##@#@#@#@#@#@#@#@#@#@#@#@#@#@#@#@#@#" << endl;
        cout << "What do you want to do?" << endl;
        cout << "1. Create A Wishlist" << endl;
        cout << "2. View/Edit A Wishlist" << endl;
        cout << "3. Get Gift Reccomendations" << endl;
        cout << "4. Exit" << endl;
        cout << "What would you like to do?" << endl;
        cout << "#@#@#@#@#@#@#@#@#@#@#@#@#@#@#@#@#@##@#@#@#@#@#@#@#@#@#@#@#@#@#@#@#@#@#" << endl;
        cin >> choice;
        while (cin.fail())
        {
            cin.clear();
            // realistically you're not typing in >100 numbers
            cin.ignore(100, '\n');
            displayQ("Please Enter 1, 2, 3, or 4");
            cin>>choice;
        }
        if (choice == 1)
            createWishlist();
        if (choice == 2)
            viewEditWishlist();
    }
    return 0;
}

int main()
{
    startUp();
    mainChoices();
    return 0;
}