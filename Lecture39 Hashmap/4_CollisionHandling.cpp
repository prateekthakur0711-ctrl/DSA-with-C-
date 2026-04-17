#include<iostream>
using namespace std;

class node{
public:
    int key;
    node* next;
    node(int k){
        key = k;
        next = NULL;
    }
};

class Hash{
    int m, count;
    node** table;
public:
    Hash(int size){
        m = size;
        count = 0;
        table = new node*[m];
        for (int i = 0; i < m; i++) table[i] = NULL;
    }
    int hashFunction(int i){
        return i % m;
    }
    void rehash(){
        auto oldsize = m;
        m = 2*m;
        auto oldtable = table;
        table = new node*[m];
        for (int i = 0; i < m; i++) table[i]=NULL;
        count = 0;
        for (int i = 0; i < oldsize; i++){
            auto temp = oldtable[i];
            while(temp){
                insert(temp->key);
                temp = temp->next;
            }
        }
    }
    void insert(int k){
        float load = (float)count/m;
        if (load > 0.7) rehash();
        count++;
        int i = hashFunction(k);
        node* n = new node(k);
        n->next = table[i];
        table[i] = n;
    }
    void display(){
        for (int i = 0; i < m; i++){
            cout << i << ": ";
            auto temp = table[i];
            while(temp){
                cout << temp->key << " ";
                temp = temp->next;
            }
            cout << "NULL";
            cout << endl;
        }
    }
};

class LinearHash {
    int* table;
    int m, count;

public:
    LinearHash(int size){
        m = size;
        count = 0;
        table = new int[m];
        for(int i = 0; i < m; i++)
            table[i] = -1;
    }

    int hashFunc(int key){
        return key % m;
    }

    void rehash(){
        int oldSize = m;
        m = 2 * m;

        int* oldTable = table;
        table = new int[m];

        for(int i = 0; i < m; i++)
            table[i] = -1;

        count = 0;

        for(int i = 0; i < oldSize; i++){
            if(oldTable[i] != -1)
                insert(oldTable[i]);
        }
    }

    void insert(int key){
        float load = (float)count / m;
        if(load > 0.7){
            rehash();
        }

        int i = hashFunc(key);

        while(table[i] != -1){
            i = (i + 1) % m;
        }

        table[i] = key;
        count++;
    }

    void display(){
        for(int i = 0; i < m; i++)
            cout << i << ": " << table[i] << endl;
    }
};

class DoubleHash {
    int* table;
    int m, count;

public:
    DoubleHash(int size){
        m = size;
        count = 0;
        table = new int[m];

        for(int i = 0; i < m; i++)
            table[i] = -1;
    }

    int h1(int key){
        return key % m;
    }

    int h2(int key){
        return 7 - (key % 7);
    }

    void rehash(){
        int oldSize = m;
        m = 2 * m;

        int* oldTable = table;
        table = new int[m];

        for(int i = 0; i < m; i++)
            table[i] = -1;

        count = 0;

        for(int i = 0; i < oldSize; i++){
            if(oldTable[i] != -1)
                insert(oldTable[i]);
        }
    }

    void insert(int key){
        float load = (float)count / m;
        if(load > 0.7){
            rehash();
        }

        int i = 0, index;

        while(i < m){
            index = (h1(key) + i * h2(key)) % m;

            if(table[index] == -1){
                table[index] = key;
                count++;
                return;
            }
            i++;
        }
    }

    void display(){
        for(int i = 0; i < m; i++)
            cout << i << ": " << table[i] << endl;
    }
};

int main(){
    Hash h(5);

    int arr[] = {10, 20, 30, 40, 50, 60};
    for(int i = 0; i < 6; i++)
        h.insert(arr[i]);

    h.display();
}