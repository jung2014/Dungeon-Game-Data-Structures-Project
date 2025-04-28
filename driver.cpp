#include<iostream>
#include <vector>
#include<fstream>
#include <cstdlib>
#include <ctime>
#include <chrono>

#include "hash.hpp"
#include "PriorityQueue.hpp"
#include "enemy_graph.hpp"

using namespace std;
using namespace std::chrono;

void displayMenu()//keep it in starter code
{
    cout<<"------------------"<<endl;
    cout<<"1: Build the datastructure (call it only once)"<<endl;
    cout<<"2: Add a new item"<<endl;
    cout<<"3: Peek most powerful item from character"<<endl;
    cout<<"4: Pop most powerful item from character"<<endl;
    cout<<"5: Print all items for character"<<endl;
    cout<<"6: Get number of collisions"<<endl;
    cout<<"7: Print the table"<<endl;
	cout<<"8: Find easiest route through dungeon"<<endl;
    cout<<"9: Exit"<<endl;
    cout<<"------------------"<<endl;

}

int main(int argc, char* argv[])
{
    if (argc < 3)
    {
        cout<<"need correct num of arg"<<endl;
    }
   
    string fname = argv[1];
    int tableSize = stoi(argv[2]);
    int ch = 0;
    string chs;
    HashTable ht(5); 
    bool built = false;
    while(ch!=9)
    {
        displayMenu();
        cout<<"Give your choice >> ";
        getline(cin, chs); 
        ch = stoi(chs);
        switch (ch)
        {
            case 1:
            { 
                // bulk build (should only build on first call)
				// TODO
                if(!built)
                {
                    ht.buildBulk(fname);
                    built = true; 
                } 
                break;

            }
            case 2:
            { 
                // Insert new items from console
				// TODO
                string name, itemName, comment, damage; 
                ItemInfo item; 
                cout << "CharacterName: "; 
                getline(cin, name); 
                
                cout << "ItemName: "; 
                getline(cin, itemName); 

                cout << "Damage: "; 
                getline(cin, damage); 

                cout << "Comment: "; 
                getline(cin, comment); 

                item.characterName = name; 
                item.itemName = itemName; 
                item.damage = stoi(damage);
                item.comment = comment; 


                ht.insertItem(item);
                break;
            }
            case 3:
            { // Peek 
				//TODO
                string nameChar; 
                cout << "Character name: "; 
                getline(cin, nameChar); 
                node* characterNode = ht.searchCharacter(nameChar);
                
                if(characterNode)
                {
                    cout << "retrieved result" << endl;
                    cout << "Character: " << characterNode->characterName << endl;
                    cout << "Item: " << characterNode->pq.peek()->itemName << endl;
                    cout << "Damage: " << characterNode->pq.peek()->damage << endl; 
                    cout << "Comment: " << characterNode->pq.peek()->comment << endl;

                }
                else
                {
                    cout << "no record found"; 
                }
                break;
			}
            case 4:
            { // Pop
				// TODO
                
                string nameChar; 
                
                cout << "Character name: "; 
                getline(cin, nameChar); 
    
                node* characterNode = ht.searchCharacter(nameChar);
                string topItem = characterNode->pq.peek()->itemName; 
                ht.deleteEntry(characterNode->characterName, topItem);
                break;
                
            }
            case 5:
            { // Print all items for character
				// TODO
                string nameChar; 
                cout << "Character name: "; 
                getline(cin, nameChar); 
                node* characterNode = ht.searchCharacter(nameChar);
                
                if(characterNode)
                {
                    cout << "Character: " << characterNode->characterName << endl;
                    characterNode->pq.print(); 
                }
                else
                {
                    cout << "no record found"; 
                }
                break;
			}
            case 6: 
            { // Display collisions
				// TODO
                cout << "Number of collision: " << ht.getNumCollision() << endl;
                break; 
			}
            case 7: 
            { // Print table
				// TODO
                ht.printTable();
                break;
			}
			case 8:
            { // Find easiest path through dungeon
				cout << "Input dungeon(file name): " << endl;
				string dungeonFile;
				getline(cin, dungeonFile);
				EnemyGraph G;
				G.buildGraphFromFile(dungeonFile);
				cout << G.findEasiestPath(ht) << endl;
				break;
			}
			case 9:
            {
				cout << "Goodbye..." << endl;
                return 0; 
			
            }
            default:
            {
                cout<<"Give a valid entry"<<endl;
                break;
            }
        }
    }
}
