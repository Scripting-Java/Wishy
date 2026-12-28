#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <fstream>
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

// save a wishlist
int saveWishlist()
{
    ofstream fileWriter("wishlists.txt");
    for (Wishlist w : wishlists)
    {
        fileWriter << w.name << endl;
        for (string item : w.items)
        {
            fileWriter << item << endl;
        }
        // this a predictable line break
        fileWriter << "---------" << endl;
    }
    fileWriter.close();
    return 0;
}

int loadWishlist()
{
    wishlists.clear();
    wishlistNum=0;
    // this must be the unloaded file that was saved from wishy, cuz there's some special formatting
    ifstream fileReader("wishlists.txt");
    string line;
    // temp wishlist to hold stuff in
    Wishlist w1;

    while (getline(fileReader, line))
    {
        if (line == "---------")
        {
            wishlists.push_back(w1);
            w1.items.clear();
            w1.name = "";
        }
        else if (w1.name == "")
        {
            w1.name = line;
        }
        else
        {
            w1.items.push_back(line);
        }
    }
    wishlistNum = wishlists.size();
    fileReader.close();
    return 0;
}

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
        cin >> age;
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

// get giftReccomendations
void giftRecommendation(int age)
{
    struct Recommendation
    {
        string name;
        string reason;
        string price;
    };

    vector<Recommendation> options;

    if (age < 10)
    {
        options = {{"Building Set", "Encourages creativity and hands-on play", "$20-$40"},
                   {"Board Game", "Fun for family or group play", "$15-$30"},
                   {"Art Kit", "Supports imagination and creative skills", "$15-$25"}};
    }
    else if (age < 18)
    {
        options = {{"LEGO Set", "A rewarding hobby with room to customize", "$30-$150"},
                   {"Gaming Gift Card", "Lets them choose their own games or content", "$25-$50"},
                   {"Headphones", "Useful for gaming, music, and school", "$40-$80"}};
    }
    else if (age < 25)
    {
        options = {{"Collectible Figure", "Fits a popular collection or fandom", "$20-$60"},
                   {"Concert Ticket", "Creates a memorable shared experience", "$50-$150"},
                   {"Portable Speaker", "Great for studying, travel, and hanging out", "$30-$70"}};
    }
    else if (age < 30)
    {
        options = {{"Weekend Trip", "Creates lasting memories and offers a break", "$150-$400"},
                   {"Experience Voucher", "A flexible gift they can tailor to their interests", "$50-$150"},
                   {"Smart Watch", "Useful for fitness, alerts, and daily routines", "$100-$250"}};
    }
    else if (age < 45)
    {
        options = {{"Gift Card", "Gives them freedom to choose what they need", "$25-$100"},
                   {"Cooking Class", "A fun activity they can enjoy solo or together", "$40-$100"},
                   {"Quality Coffee Set", "Adds an easy upgrade to a daily routine", "$30-$80"}};
    }
    else if (age < 60)
    {
        options = {{"Sweater", "A practical comfort they can use throughout the season", "$40-$100"},
                   {"Spa Experience", "Offers relaxation and time to unwind", "$60-$150"},
                   {"Personalized Photo Book", "Highlights meaningful memories", "$30-$80"}};
    }
    else if (age < 80)
    {
        options = {{"Comfort Gift Basket", "Combines useful snacks and relaxing items", "$40-$100"},
                   {"Family Photo Frame", "Keeps loved ones close and visible", "$25-$60"},
                   {"Garden Kit", "Encourages a calm, rewarding hobby", "$30-$90"}};
    }
    else
    {
        options = {{"Family Time", "The experience emphasizes connection and time together", "$0-$50"},
                   {"Custom Memory Album", "Celebrates a lifetime of shared moments", "$30-$80"},
                   {"Comfort Blanket", "Provides warmth and everyday comfort", "$40-$100"}};
    }

    for (size_t i = options.size(); i > 1; i--)
    {
        size_t j = rand() % i;
        Recommendation temp = options[i - 1];
        options[i - 1] = options[j];
        options[j] = temp;
    }

    cout << "Gift recommendations:" << endl;
    for (size_t i = 0; i < 3; i++)
    {
        cout << i + 1 << ". " << options[i].name << endl;
        cout << "   Reason: " << options[i].reason << endl;
        cout << "   Example price: " << options[i].price << endl;
    }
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
            cin >> choice;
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
                    cin >> tempChoice;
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
                        cin >> tempchoice2;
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
            cin >> tempChoice;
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
                    cin >> tempChoice2;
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
    while (choice != 5)
    {
        cout << "#@#@#@#@#@#@#@#@#@#@#@#@#@#@#@#@#@##@#@#@#@#@#@#@#@#@#@#@#@#@#@#@#@#@#" << endl;
        cout << "What do you want to do?" << endl;
        cout << "1. Create A Wishlist" << endl;
        cout << "2. View/Edit A Wishlist" << endl;
        cout << "3. Get Gift Reccomendations" << endl;
        cout << "4. Save/Load Wishlist" << endl;
        cout << "5. Exit" << endl;
        cout << "What would you like to do?" << endl;
        cout << "#@#@#@#@#@#@#@#@#@#@#@#@#@#@#@#@#@##@#@#@#@#@#@#@#@#@#@#@#@#@#@#@#@#@#" << endl;
        cin >> choice;
        while (cin.fail())
        {
            cin.clear();
            // realistically you're not typing in >100 numbers
            cin.ignore(100, '\n');
            displayQ("Please Enter 1, 2, 3, or 4");
            cin >> choice;
        }
        if (choice == 1)
            createWishlist();
        if (choice == 2)
            viewEditWishlist();
        if (choice == 3)
            giftRecommendation(age);
        if (choice == 4)
        {
            displayQ("Would you like to 1. Load Wishlist 2. Save Wishlist");
            int saveLoadchoice;
            cin >> saveLoadchoice;
            while (cin.fail())
            {
                cin.clear();
                // realistically you're not typing in >100 numbers
                cin.ignore(100, '\n');
                displayQ("Please Enter 1 or 2");
                cin >> saveLoadchoice;
            }
            if (saveLoadchoice == 1)
                loadWishlist();
            if (saveLoadchoice == 2)
                saveWishlist();
        }
    }
    return 0;
}

int main()
{
    srand(static_cast<unsigned int>(time(nullptr)));
    startUp();
    mainChoices();
    return 0;
}