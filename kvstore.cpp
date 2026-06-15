#include<iostream>
#include<unordered_map>
using namespace std;

unordered_map<string, string> store; 
 void set(string key, string value) {     // function to  save the data.
    store[key] = value;
 }
string get(string key){                 //function to fetch the data.
    return store.count(key) ? store[key]: "NULL";
}
void del(string key){                 //function to delete the data.
    store.erase(key);
}
int main(){
   string command,key,value;
   while(true){
    cin>>command;
    if(command=="SET"){
        cin>>key>>value;
        set(key,value);
        cout<<"OK"<<endl;
    }else if(command=="GET"){
        cin>>key;
        cout<<get(key)<<endl;   
    }
    else if(command=="DEL"){
        cin>>key;
        del(key);
        cout<<"DELETED"<<endl;
   }
   else if(command=="EXIT"){
        break;
   }
   else{
    cout<<"UNKNOWN COMMAND"<<endl;
   }
}
   
    return 0;
}