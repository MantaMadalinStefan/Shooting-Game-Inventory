#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

class Item {
    private:
    //Class Atributes
        string name;
        int item_id;
        string item_type;
        double price;
    public:
    //getters for item
        string get_name(){
            return this->name;
        }
        int get_item_id(){
            return this->item_id;
        }
        string get_item_type(){
            return this->item_type;
        }
        double get_price(){
            return this->price;
        }
    //getters for shop
        string get_name_shop(){
            return this->name;
        }
        int get_item_id_shop(){
            return this->item_id;
        }
        string get_item_type_shop(){
            return this->item_type;
        }
        double get_price_shop(){
            return this->price;
        }
    //setters for items
        void set_name(string u_name){
            this->name=u_name;
        }
        void set_item_id(int u_item_id){
            this->item_id=u_item_id;
        }
        void set_item_type(string u_item_type){
            this->item_type=u_item_type;
        }
        void set_price(double u_price){
            this->price=u_price;
        }
    //setters for shop
        void set_name_shop(string u_name){
            this->name=u_name;
        }
        void set_item_id_shop(int u_item_id){
            this->item_id=u_item_id;
        }
        void set_item_type_shop(string u_item_type){
            this->item_type=u_item_type;
        }
        void set_price_shop(double u_price){
            this->price=u_price;
        }
    //Constructors
        Item() {} //Implicit Constructor
        Item(string name, int item_id, string item_type, double price): name(name), item_id(item_id), item_type(item_type), price(price) {}
    //Constructor with parameters
        Item(Item &object);    //Copy constructor
    //Destructor
        ~Item();
    //Friend method
        friend void check_item_similarity(Item &object_1, Item &object_2);
};

class Consumable : public Item {
    private:
        int no_uses;
    public:
        Consumable(string name, int item_id, string item_type, double price, int no_uses):Item(name,item_id,item_type,price), no_uses(no_uses){}
    //Setter and getter
        void set_no_uses(int u_no_uses){
            this->no_uses=u_no_uses;
        }
        int get_no_uses(){
            return this->no_uses;
        }
};

class Unique : public Item {
    public:
    //Constructor with parameters
        Unique(string name, int item_id, string item_type, double price):Item(name, item_id, item_type, price) {}
};

class Stackable : public Item {
    private:
        int no_stacks;
    public:
    //Setter and getter
        int get_no_stacks(){
            return this->no_stacks;
        }
        void set_no_stacks(int u_no_stacks){
            this->no_stacks=u_no_stacks;
        }
    //Constructor with parameters
        Stackable(string name, int item_id, string item_type, double price, int no_stacks){}
};

//function which helps in sorting by name
bool sortName(Item* a, Item* b){
	return a->get_name() < b->get_name();
}

class Inventory {
    private:
        vector<Item*> items;
    public:
        double wallet;
    //function to add items into the vector
        void addItem(Item* item) {
            items.push_back(item);
    }
    //function to show the inventory
    void showInventory(){
        for(int i=0; i<items.size(); ++i){
            cout<<"Name: "<<items[i]->get_name()<<endl;
            cout<<"ID: "<<items[i]->get_item_id()<<endl;
            cout<<"Type: "<<items[i]->get_item_type()<<endl;
            cout<<"Price: "<<items[i]->get_price()<<endl;
            cout<<endl;
        }
    }
    //setter for wallet
    void setWallet(double wallet_sent){
        this->wallet=wallet_sent;
    }
    //function to show wallet
    void showWallet(double& wallet){
        cout<<"Your wallet: "<<wallet<<endl;
    }
    //function that sorts by name
    void sortItemsbyName() {
        sort(items.begin(), items.end(), sortName);
        cout << "Inventory ordered." << endl;
    }
    //function which consumes an item
    void consumeItem(int item_id) {
        for (int i=0; i<items.size(); ++i) {
            if (items[i]->get_item_id() == item_id)
                    for (vector<Item*>::iterator it = items.begin(); it != items.end(); ++it)
                        if((*it)->get_item_type()=="consumable" || ((*it))->get_item_type()=="stackable"){
                            items.erase(it);
                            cout<<"You have consumed this item."<<endl;
                            break; //Exit the loop after consuming the item
                        }
                        else
                            if(items[i]->get_item_type()=="unique"){
                                cout<<"You cannot consume this item."<<endl;
                                break;
                            }
        }
    }
    //function that discards an item
    void discardItem(int item_id){
        for (int i=0; i<items.size(); i++)
            if (items[i]->get_item_id() == item_id){
                for (vector<Item*>::iterator it = items.begin(); it != items.end(); ++it)
                    if ((*it)->get_item_id() == item_id) {
                        items.erase(it);
                        cout<<"You have discarded this item."<<endl;
                        break;  // Exit the loop after removing the item
                    }
            }
            else
                cout<<"The item has not been found in your inventory "<<endl;
    }
    //function that sells the item by ID
    void SellItembyID(int item_id, double& wallet) {
        for (int i=0; i<items.size(); i++)
            if (items[i]->get_item_id() == item_id){
                for (vector<Item*>::iterator it = items.begin(); it != items.end(); ++it)
                    if ((*it)->get_item_id() == item_id) {
                        wallet=wallet+items[i]->get_price();
                        cout<<"You have sold this item succesfully."<<endl;
                        items.erase(it);
                        break;  // Exit the loop after removing the item
                    }
            }
            else
                cout<<"The item has not been found in your inventory "<<endl;
        cout<<"Your wallet is now: "<<wallet<<endl;
    }
    //function that searches the item by ID
    int searchItemByID(int item_id) {
        for (int i=0; i<items.size(); i++)
            if (items[i]->get_item_id() == item_id){
                return 1;
            }
            else
                return 0;
   }
    //function that searches the item by Name
    int searchItemByName(string name) {
        for (int i=0; i<items.size(); i++)
            if (items[i]->get_name() == name){
               return 1;
            }
            else
                return 0;
   }
};

class Shop : public Inventory {
    private:
        vector<Item*> item_shop;
    public:
        void create_shop(){
        // First item in the shop
            Item* item1 = new Item();   //allocating the memory
            item1->set_name_shop("M4A1");
            item1->set_item_id_shop(1);
            item1->set_item_type_shop("unique");
            item1->set_price_shop(2900);
            item_shop.push_back(item1); //adding the item to the shop

        //Second item in the shop
            Item* item2 = new Item();
            item2->set_name_shop("AWP");
            item2->set_item_id_shop(2);
            item2->set_item_type_shop("unique");
            item2->set_price_shop(4700);
            item_shop.push_back(item2);

        //Third item in the shop
            Item* item3 = new Item();
            item3->set_name_shop("M4A4");
            item3->set_item_id_shop(3);
            item3->set_item_type_shop("unique");
            item3->set_price_shop(2900);
            item_shop.push_back(item3);

        //Fourth item in the shop
            Item* item4 = new Item();
            item4->set_name_shop("DEAGLE");
            item4->set_item_id_shop(4);
            item4->set_item_type_shop("unique");
            item4->set_price_shop(700);
            item_shop.push_back(item4);

        //Fifth item in the shop
            Item* item5 = new Item();
            item5->set_name_shop("FLASHBANG");
            item5->set_item_id_shop(5);
            item5->set_item_type_shop("stackable");
            item5->set_price_shop(200);

        item_shop.push_back(item5);

        //Sixth item in the shop
            Item* item6 = new Item();
            item6->set_name_shop("HE GRENADE");
            item6->set_item_id_shop(6);
            item6->set_item_type_shop("stackable");
            item6->set_price_shop(300);
            item_shop.push_back(item6);

        //Seventh item in the shop
            Item* item7 = new Item();
            item7->set_name_shop("MEDI-SHOT");
            item7->set_item_id_shop(7);
            item7->set_item_type_shop("consumable");
            item7->set_price_shop(500);
            item_shop.push_back(item7);

        //Eighth item in the shop
            Item* item8 = new Item();
            item8->set_name_shop("MEDI-SHOT");
            item8->set_item_id_shop(8);
            item8->set_item_type_shop("consumable");
            item8->set_price_shop(500);
            item_shop.push_back(item8);

        //Ninth item in the shop
            Item* item9 = new Item();
            item9->set_name_shop("ENERGY DRINK");
            item9->set_item_id_shop(9);
            item9->set_item_type_shop("consumable");
            item9->set_price_shop(400);
            item_shop.push_back(item9);

        //Tenth item in the shop
            Item* item10 = new Item();
            item10->set_name_shop("ENERGY DRINK");
            item10->set_item_id_shop(10);
            item10->set_item_type_shop("consumable");
            item10->set_price_shop(400);
            item_shop.push_back(item10);

        //Eleventh item in the shop
            Item* item11 = new Item();
            item11->set_name_shop("AK-47");
            item11->set_item_id_shop(11);
            item11->set_item_type_shop("unique");
            item11->set_price_shop(2700);
            item_shop.push_back(item11);
    }

    void display_shop(){
        for(int i = 0; i < item_shop.size(); i++){
            cout << "Name: " << item_shop[i]->get_name_shop() << endl;
            cout << "ID: " << item_shop[i]->get_item_id_shop() << endl;
            cout << "Type: " << item_shop[i]->get_item_type_shop() << endl;
            cout << "Price: " << item_shop[i]->get_price_shop() << endl;
            cout << endl;
        }
    }

    void buyItem(int item_id, double &wallet, Inventory& playerInventory){
        for (vector<Item*>::iterator it = item_shop.begin(); it != item_shop.end(); ++it) {
            if ((*it)->get_item_id_shop() == item_id) {
                if (wallet >= (*it)->get_price_shop()) {
                    //Add the purchased item to the inventory
                    Item* purchasedItem = new Item(); //allocating the memory
                    purchasedItem->set_name((*it)->get_name_shop());
                    purchasedItem->set_item_id((*it)->get_item_id_shop());
                    purchasedItem->set_item_type((*it)->get_item_type_shop());
                    purchasedItem->set_price((*it)->get_price_shop());
                    playerInventory.addItem(purchasedItem);
                    wallet -= (*it)->get_price_shop();//modify the wallet value
                    cout << "You have bought the item " << ((*it))->get_name_shop() << endl;
                    it = item_shop.erase(it);
                    break; //Exit the loop after buying the item
                }
                else {
                    cout << "You don't have enough money." << endl;
                }
            }
        }
    }
};

void displayMenu(double& wallet, Inventory &playerInventory) {
    cout<<endl;
    cout << "MMS 2023 SHOOTER - GAME MENU:" << endl;
    cout << "1) Add item to the inventory" << endl;
    cout << "2) Show the inventory" << endl;
    cout << "3) Consume item from inventory" << endl;
    cout << "4) Order the inventory (by name) " << endl;
    cout << "5) Search an item based on ID" << endl;
    cout << "6) Search an item based on name" << endl;
    cout << "7) Discard item" << endl;
    cout << "8) Sell item" << endl;
    cout << "9) Buy item" << endl;
    cout << "0) Close the program" << endl;
    playerInventory.showWallet(wallet);
    cout<<endl;
    cout<<"--------------------------"<<endl;
}

double wallet = 4000;

void gameMenu() {

    Inventory playerInventory;
    Shop shop;
    playerInventory.setWallet(wallet);
    cout<<"--------------------------"<<endl;
    cout<<"SHOP: "<<endl;
    shop.create_shop();
    shop.display_shop();
    cout<<endl;
    cout<<"--------------------------"<<endl;
    while (true) {
        displayMenu(wallet, playerInventory);
        float menu_option;
        cout << "Enter your choice: ";
        cin >> menu_option;
        if (menu_option == 1) {
            //Add item to the player's inventory
            string name, item_type;
            int item_id;
            double price;
            cout << "Enter item name: ";
            cin.ignore(); //this ignores the enter pressed at the end of an input
            getline(cin, name); //this inputs a string
            cout << "Enter item ID: ";
            cin >> item_id;
            cout << "Enter item type: ";
            cin >> item_type;
            cout << "Enter item price: ";
            cin >> price;
            cin.ignore();
			playerInventory.addItem(new	Item(name, item_id, item_type, price));
            cout << "Item added to inventory." << endl;
        }
        else if (menu_option == 2) {
            cout<<"--------------------------"<<endl;
            cout<<"Your inventory: "<<endl;
            playerInventory.showInventory();
        }
        else if (menu_option == 3) {
            //Consume item from the player's inventory
            cout<<"--------------------------"<<endl;
            int item_id;
            cout << "Enter item ID to consume: ";
            cin >> item_id;
            playerInventory.consumeItem(item_id);
       }
        else if (menu_option == 4) {
            cout<<"--------------------------"<<endl;
            //Order the player's inventory by name
            playerInventory.sortItemsbyName();
        }
        else if (menu_option == 5) {
            cout<<"--------------------------"<<endl;
            //Search item in the player's inventory by ID
            int item_id;
            cout << "Enter item ID to search: ";
            cin >> item_id;
            if(playerInventory.searchItemByID(item_id)==1)
                cout<<"You have the item in your inventory"<<endl;
            else
                if(playerInventory.searchItemByID(item_id)==0)
                    cout<<"You don't have the item in your inventory"<<endl;
        }
        else if (menu_option == 6) {
            cout<<"--------------------------"<<endl;
            //Search item in the player's inventory by name
            string name;
            cout << "Enter item name to search: ";
            cin >> name;
            if(playerInventory.searchItemByName(name)==1)
                cout<<"You have the item in your inventory"<<endl;
            else
                if(playerInventory.searchItemByName(name)==0)
                    cout<<"You don't have the item in your inventory"<<endl;
        }
        else if (menu_option == 7) {
            cout<<"--------------------------"<<endl;
            //Discard item from the player's inventory
            int item_id;
            cout << "Enter item ID to discard: ";
            cin >> item_id;
            playerInventory.discardItem(item_id);
        }
        else if (menu_option == 8) {
            cout<<"--------------------------"<<endl;
            //Sell item from the player's inventory to the shop
            int item_id;
            cout << "Enter item ID to sell: ";
            cin >> item_id;
            playerInventory.SellItembyID(item_id, wallet);
        }
        else if (menu_option == 9) {
            cout<<"--------------------------"<<endl;
            //Buy item from the shop and add it to the player's inventory
            int item_id;
            cout<<"SHOP"<<endl;
            cout<<"--------------------------"<<endl;
            shop.display_shop();
            cout << "Enter item ID to buy: ";
            cin >> item_id;
            shop.buyItem(item_id, wallet, playerInventory);
        }
        else if (menu_option == 0) {
            //Close the program
            break;
        }
        else {
                    cout << "Invalid choice. Please try again." << endl;
        }
    }
}

int main()
{
    cout<<"ITEM SUGGESTIONS"<<endl;
    cout<<endl;
    //Item 1
    cout<<"1."<<endl;
    cout<<"ITEM NAME: M4A1"<<endl;
    cout<<"ITEM ID: 1"<<endl;
    cout<<"ITEM TYPE: unique"<<endl;
    cout<<"ITEM PRICE: 2900"<<endl;
    cout<<endl;
    //Item 2
    cout<<"2."<<endl;
    cout<<"ITEM NAME: AWP"<<endl;
    cout<<"ITEM ID: 2"<<endl;
    cout<<"ITEM TYPE: unique"<<endl;
    cout<<"ITEM PRICE: 4700"<<endl;
    cout<<endl;
    //Item 3
    cout<<"3."<<endl;
    cout<<"ITEM NAME: M4A4"<<endl;
    cout<<"ITEM ID: 3"<<endl;
    cout<<"ITEM TYPE: unique"<<endl;
    cout<<"ITEM PRICE: 3100"<<endl;
    cout<<endl;
    //Item 4
    cout<<"4."<<endl;
    cout<<"ITEM NAME: DEAGLE"<<endl;
    cout<<"ITEM ID: 4"<<endl;
    cout<<"ITEM TYPE: unique"<<endl;
    cout<<"ITEM PRICE: 700"<<endl;
    cout<<endl;
    //Item 5
    cout<<"5."<<endl;
    cout<<"ITEM NAME: FLASHBANG"<<endl;
    cout<<"ITEM ID: 5"<<endl;
    cout<<"ITEM TYPE: stackable"<<endl;
    cout<<"ITEM PRICE: 200"<<endl;
    cout<<endl;
    //Item 6
    cout<<"6."<<endl;
    cout<<"ITEM NAME: HE GRENADE"<<endl;
    cout<<"ITEM ID: 6"<<endl;
    cout<<"ITEM TYPE: stackable"<<endl;
    cout<<"ITEM PRICE: 300"<<endl;
    cout<<endl;
    //Item 7
    cout<<"7."<<endl;
    cout<<"ITEM NAME: MEDI-SHOT"<<endl;
    cout<<"ITEM ID: 7"<<endl;
    cout<<"ITEM TYPE: consumable"<<endl;
    cout<<"ITEM PRICE: 500"<<endl;
    cout<<endl;
    //Item 8
    cout<<"8."<<endl;
    cout<<"ITEM NAME: ENERGY DRINK"<<endl;
    cout<<"ITEM ID: 8"<<endl;
    cout<<"ITEM TYPE: consumable"<<endl;
    cout<<"ITEM PRICE: 400"<<endl;
    cout<<endl;
    //Item 9
    cout<<"9."<<endl;
    cout<<"ITEM NAME: AK-47"<<endl;
    cout<<"ITEM ID: 9"<<endl;
    cout<<"ITEM TYPE: unique"<<endl;
    cout<<"ITEM PRICE: 2700"<<endl;
    cout<<endl;
    gameMenu();
    return 0;
}
