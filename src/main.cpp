#include "btree.h"
#include <iostream>
#include <string>
#include <chrono>

int main(){
    BTree* tree = btree_open("db.dat","meta.dat");

    std::string command;
    while(true){
        std::cout<< "> ";
        std::cin>>command;
        if(command == "INSERT"){
            int key, value;
            std::cin >> key >> value;

            auto start = std::chrono::high_resolution_clock::now();

            insert(tree, key, value);

            auto end = std::chrono::high_resolution_clock::now();

            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(
                end - start
            );

            std::cout << "Inserted key: " << key
                    << " | Time: " << duration.count() << " us\n";
        }
        else if(command == "GET"){
            int key;
            std::cin>>key;
            int val = search(tree,key);
            if(val == -1) std::cout<<"Not found\n";
            else std::cout<<val<<"\n";
        }
        else if(command == "EXIT" || command == "END" || command == "X"){
            pager_close(tree->page);
            break;
        } 
        else if(command == "PRINT"){
            print_tree(tree, tree->root_page, 0);
        }
        else if(command == "RANGE"){
            int left,right; std::cin>>left>>right;
            std::vector<std::pair<int,int>> p =  range_query(tree,left,right);

            std::cout<<"Range query: ";
            for(auto &[x,y]: p) std::cout<<"Key: "<<x<<", Val: "<<y<<"\n";
        }
        else if(command == "DELETE"){
            int key; std::cin>>key;
            delete_key(tree, key);
        }
    }

    return 0;
}