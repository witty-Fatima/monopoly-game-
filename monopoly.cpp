#include<iostream>
#include <fstream>
#include<vector>
#include<unordered_map>
using namespace std;
struct cities
{
string name;
int rent_h0;
string color;
int price;
int rent_h1;
int rent_h2;
int rent_h3;
int rent_H;
int cost_house;
int mortage_value;
int no_of_house=0;
bool hotel=false;
};
class players
{
    public:
 string name;
 int balance;
 bool credit_use;
 bool passport;
 players(string s, int b){
    name=s;
    balance=b;
    credit_use=false;
    passport=true;
 }
//  void start_credit_use_rounds(){
//    int rounds=0;
//    cout<<"press one(1) to add a round"<<endl;
//    int x;
//    cin>>x;}
void add_balance(){
    cout<<"enter amount";
    int x;
    cin>>x;
    balance+=x;
}
void withdraw_balance(){
    cout<<"enter amount";
    int x;
    cin>>x;
    balance-=x;
}
void withdraw_balance(int x){
    balance-=x;
}
};


int main(){
ifstream fin("Cities.txt");
if(!fin){
    cout<<"cant open"<<endl;
    return 1;
}
vector<cities>v1;
cities c1; 
while(fin>>c1.name>>c1.rent_h0>>c1.color>>c1.price){
    v1.push_back(c1);
}
fin.close();
for(int i=0; i<v1.size(); i++){
    cout<<v1[i].name<<" "<<v1[i].rent_h0<<" "<<v1[i].color<<endl;
}
cout<<"Enter no of players";
int n;
cin>>n;
vector<players>p1;
string s;
int b;
cout<<"initial balance: ";
cin>>b;
for(int i=0; i<n; i++){
    cout<<"name: ";
    cin>>s;
    players p(s,b);
p1.push_back(p);
}
cout<<"------------------manual gameplay turn----------------------"<<endl;
cout<<"press b to buy a property"<<endl;
cout<<"press h to create a house"<<endl;
cout<<"press H to create a hotel"<<endl;
cout<<"press s to sell a property"<<endl;
cout<<"press v to view balance"<<endl;
cout<<"press c to use credit card"<<endl;
cout<<"press p to terminale passport"<<endl;
cout<<"press a to add balance "<<endl;
cout<<"press w to withdraw balance"<<endl;
cout<<"press e to exit"<<endl;
// unordered_map<string,int>
unordered_map<string,string>city_ownership;
string name;
string name_p;
bool name_found=false;
bool game_running=true;
while(game_running==true){
    char option;
cin>>option;
switch (option){

case 'b': 
{
cout<<"name(city): ";
  cin>>name;
cout<<"name(player): ";
cin>>name_p;
for(int i=0; i<v1.size(); i++){
    if(v1[i].name==name){
        name_found=true;
        if(city_ownership.count(v1[i].name)!=0){
            cout<<"----CANNOT BUY: city already bought----"<<endl;
            break;
        }
      for(int j=0; j<p1.size(); j++){
        if(p1[j].name==name_p){
          if(p1[j].balance<v1[i].price){
            cout<<"----ERROR!insufficient balance----"<<endl;
               if(p1[j].credit_use==false){
                cout<<"want to use your credit card? (y for yes, anywhere else to continue)"<<endl;
                char choice;
                cin>>choice;

                  if(choice=='y'){
                    p1[j].credit_use=true;
                    p1[j].balance+=10000;
                    cout<<"player new balance: "<<p1[j].balance<<endl;
                    if(p1[j].balance>=v1[i].price){
                        cout<<"balance now sufficient"<<endl;
                       city_ownership.insert({v1[i].name, p1[j].name});
                       cout<<"------OWNERSHIP GIVEN----"<<endl;
                       p1[j].balance-=v1[i].price;
                       cout<<"current balance: "<<p1[j].balance<<endl;
                    }
                    else{
                        cout<<"---ERROR!balance still unsufficient----"<<endl;
                        break;
                    }
                  }
                  else{
                    cout<<"-----NO PROPERTY BOUGHT----"<<endl;
                    break;
                  }

               }
          }
          else{
            p1[j].balance=p1[j].balance-v1[i].price;
            cout<<"-------OWNERSHIP GIVEN--------"<<endl;
             cout<<"player new balance: "<<p1[j].balance<<endl;
            city_ownership.insert({v1[i].name, p1[j].name});
             
             }
        break;
     }
    }
break;
}
}
if(name_found==false){
    cout<<"---INVALID NAME----"<<endl;
}
cout<<endl;
break;
}

case 'h':
{
cout<<"name(city) ";
cin>>name;
for(int i=0; i<v1.size();i++){
    if(v1[i].name==name){
        name_found=true;
        if(city_ownership.count(v1[i].name)==0){//<mumbai,mahvas>
            cout<<"----CITY NOT BOUGHT YET----"<<endl;
            break;
        }
          string owner=city_ownership[v1[i].name];
            v1[i].no_of_house++;
            cout<<"--------"<<owner<<" has a new house in "<<v1[i].name<<"---------------"<<endl;
            break;
        }
}
if(name_found==false){
    cout<<"---INVALID NAME----"<<endl;
}
cout<<endl;
break;
}

case 'H':
{
cout<<"name(city): ";
cin>>name;
for(int i=0; i<v1.size(); i++){
    if(v1[i].name==name){
        name_found=true;
        if(city_ownership.count(v1[i].name)==0){
            cout<<"----CITY NOT BOUGHT YET------"<<endl;
        }
        string owner=city_ownership[v1[i].name];
        v1[i].hotel=true;
        cout<<owner<<" has hotel in city "<<v1[i].name<<endl;
        break;
    }
}
if(name_found==false){
    cout<<"---INVALID NAME----"<<endl;
}
break;
}

case 's':
{
cout<<"name(city) ";
cin>>name;
for(int i=0; i<v1.size();i++){
    if(v1[i].name==name){
        string owner=city_ownership[v1[i].name];
        city_ownership.erase(v1[i].name);
        cout<<owner<<" no longer owns "<<v1[i].name;
        break;
}
}
break;
}

case 'v':
{
    cout<<"enter player name: ";
    cin>>name_p;
    for(int i=0; i<p1.size(); i++){
        if(p1[i].name==name_p){
            cout<<"balance: "<<p1[i].balance<<endl;
            if(p1[i].credit_use==false){
                cout<<"credit card balance: 10,000"<<endl;
            }
            else{
                cout<<"credit card balance: 0"<<endl;
            }
            if(p1[i].passport==true){
                cout<<"passport status: valid"<<endl;
            }
            else{
                cout<<"passport status: invalid"<<endl;
            }
            break;
        }
    }
    break;
}
case 'c':
{
    cout<<"enter player name ";
    cin>>name_p;
    for(int i=0; i<p1.size(); i++){
        if(p1[i].name==name_p){
             p1[i].credit_use=true;
             p1[i].balance+=10000;
        }
    }
break;
}

case 'p':
{
 cout<<"enter player name ";
    cin>>name_p;
    for(int i=0; i<p1.size(); i++){
        if(p1[i].name==name_p){
             p1[i].passport=false;
             cout<<name_p<<"ka passport zabt karliya"<<endl;
             break;
        }
    }
break;
}

case 'a':
{

     cout<<"enter player name ";
    cin>>name_p;
    for(int i=0; i<p1.size(); i++){
        if(p1[i].name==name_p){
             p1[i].add_balance();
             break;
        }
    }
break;
}
case 'w':
{
     cout<<"enter player name ";
    cin>>name_p;
    for(int i=0; i<p1.size(); i++){
        if(p1[i].name==name_p){
             p1[i].withdraw_balance();
             break;
        }
    }
break;
}
case 'e':
{
    game_running=false;
    break;
}
default:
{
    cout<<"invalid choice ";
    break;
}
}
}
}

