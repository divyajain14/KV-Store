#include<iostream>
#include<unordered_map>
#include<ctime>
#include<list>
using namespace std;

unordered_map<string, string> store; 
unordered_map<string,long long>expiry; // to store the expiry time of the key-value pair.
int CAPACITY = 5;
list<string> recentOrder; // to maintain the order of recently used keys for eviction.
void updateRecent(string key){
    recentOrder.remove(key);
    recentOrder.push_front(key);
}
void EvictIfFull(){
    if((int)store.size() >= CAPACITY && !recentOrder.empty()){
        string lru = recentOrder.back();
        recentOrder.pop_back();
        store.erase(lru);
        expiry.erase(lru);
        cout << "LRU evicted " << lru << endl;
    }
}

 void set(string key, string value) {  
    if(!store.count(key)) EvictIfFull();        // function to  save the data.
    store[key] = value;
    expiry.erase(key);
    updateRecent(key);
 }
 void setwithTTL(string key, string value, int seconds) {
 if (!store.count(key))  EvictIfFull();        // function to save the data with expiry time.
    store[key] = value;
    expiry[key] = time(0) + seconds; // store the expiry time in seconds.
    updateRecent(key);
 }
string get(string key){                 //function to fetch the data.
    if (!store.count(key)) return nullptr ;
    if (expiry.count(key) && expiry[key] < time(0)) {
        store.erase(key);
        expiry.erase(key);
     recentOrder.remove(key);
        return "EXPIRED";
    }updateRecent(key);
    return store[key];
}
void del(string key){                 //function to delete the data.
    store.erase(key);
    expiry.erase(key);
    recentOrder.remove(key);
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
   else if(command=="SETEX"){
        int seconds;
        cin>>key>>value>>seconds;
        setwithTTL(key,value,seconds);
        cout<<"OK expires in "<<seconds<<" seconds"<<endl;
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