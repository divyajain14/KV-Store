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
    set("name", "John");
    cout << get("name") << endl; // Output: John
    del("name");
    cout << get("name") << endl; // Output: NULL    
    return 0;
}