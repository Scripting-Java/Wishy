#include <iostream>
#include <string>
using namespace std;

string name;
int age;
int wishlistNum = 0;
//start wishy, collect name, collect age
int startUp(){
    cout <<"*********"<<endl;
    cout <<"Welcome to Wishy"<< endl;
    cout<<"*********"<<endl;
    cout<<"What is your name?"<<endl;
    cin >> name;    
    cout<<"Welcome "<<name<<endl;
    cout<<"*********"<<endl;
   return 0;
}

int collectAge(){
    cout<<"What is your age?"<<endl;
    cin>>age;
    return 0;
}

int mainChoices(){
    cout<<"What do you want to do?"<<endl;
    cout<<"1. Create A Wishlist"<<endl;
    cout<<"2. Edit A Wishlist";
    cout<<"3. Get Gift Reccomendations"<<endl;
    cout<<"4. Exit"<<endl;
    cout<<"What would you like to do?"<<endl;
    int choice;
    cin>>choice;
    if(choice==1)
        createWishlist();
    return 0;
}

int createWishlist(){
    wishlistNum++;
    cout<<"Wishlist "<<wishlistNum<<endl;
    cout<<"What would you like to do?"<<endl;
    cout<<"1. Add Item"<<endl;
    cout<<"2. Edit"<<endl;
    cout<<"3. Exit"<<endl;
    int choice;
    cin>>choice;
    //if(choice==1)
        //add an item
}

int addItem(){

}

int main(){
    startUp();
}