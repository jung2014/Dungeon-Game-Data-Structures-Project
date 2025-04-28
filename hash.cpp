// CPP program to implement hashing with chaining
#include<iostream>
#include "hash.hpp"
#include<sstream>


using namespace std;


node* HashTable::createNode(string charName, node* nextNode)
{
	// TODO
	node* newNode = new node(); 
	newNode->characterName = charName; 
	newNode->next = nextNode; 
	newNode->pq = PriorityQ(50);; 
	return newNode; 
	
}


HashTable::HashTable(int bsize)
{
	// TODO
	tableSize = bsize; 
	numCollision = 0; 
	table = new node*[tableSize](); 
	  
}

HashTable::~HashTable()
{
	for (int i = 0; i < tableSize; i++) 
	{
        node* character = table[i];
        while (character != nullptr) 
		{
            node* prev = character;
            character = character->next;
            delete prev;
        }
    }
    delete[] table;

}

void HashTable::printTable()
{
	// TODO
	for(int i = 0; i < tableSize; i++)
	{
		
		node* curr = table[i]; 
		cout << "table[" << i << "]: "; 
		while(curr)
		{
			cout << curr->characterName;
			if(curr->next)
			{
				cout << ", "; 
			}
			curr = curr->next;
		}
		cout << endl;
	}
}


//function to calculate hash function
unsigned int HashTable::hashFunction(string charName)
{
	// TODO
	unsigned int sum = 0; 
	for(int i = 0; i < charName.length(); i++)
	{
		sum += charName[i]; 
	}

	return sum%tableSize; 

}



node* HashTable::searchCharacter(string charName)
{
	// TODO
	unsigned int bucketNum = hashFunction(charName); 
	node* curr = table[bucketNum]; 
	while(curr)
	{
		if(curr->characterName == charName)
		{
			return curr; 
		}
		curr = curr->next;
	}
	return nullptr; 
}



//function to insert
void HashTable::insertItem(ItemInfo newItem)
{
	// TODO
	node* character = searchCharacter(newItem.characterName);
	
	if(character)
	{
		character->pq.insertElement(newItem);
	}
	else
	{
		
		node* newCharacter = createNode(newItem.characterName, nullptr);
		newCharacter->pq.insertElement(newItem); 
		unsigned int newBucket = hashFunction(newItem.characterName); 
		if(table[newBucket])
		{
			node* curr = table[newBucket];
			while(curr->next)
			{
				curr = curr->next;
			}
			curr->next = newCharacter;
			numCollision++; 
		}

		else
		{
			table[newBucket] = newCharacter; 
		}
	}
	


}


void HashTable:: buildBulk(string fname)
{
    // TODO
	ifstream fin(fname); 
	string line; 
	ItemInfo newItem;
	string newCharName; 
	string newItemName; 
	string newDamage; 
	string newComment; 

	if(!fin.is_open())
	{
		cout << "error file not opened" << endl; 
	}
	else
	{
		while(getline(fin, line))
		{
			stringstream ss(line); 
			getline(ss, newCharName, ';'); 
			getline(ss, newItemName, ';'); 
			getline(ss, newDamage, ';');
			getline(ss, newComment, ';');
			newItem.characterName = newCharName; 
			newItem.itemName = newItemName; 
			newItem.damage = stoi(newDamage); 
			newItem.comment = newComment;
			insertItem(newItem); 
		}
	}
	

}

void HashTable::deleteEntry(string charName, string itemName) 
{
	// TODO
	node* characterNode = searchCharacter(charName); 
	if(characterNode)
	{
		characterNode->pq.deleteKey(itemName); 
		if(characterNode->pq.isEmpty())
		{
			unsigned int characterInd = hashFunction(charName);
        	node* current = table[characterInd];
        	node* prev = nullptr;
        
        	while(current != nullptr && current != characterNode)
        	{
            	prev = current;
            	current = current->next;
        	}
        
        	if(current == characterNode)
        	{
            	if(prev == nullptr) //HEAD
				{
					table[characterInd] = current->next;
				}
				else //MID OR TAIL 
				{
					prev->next = current->next;
				}
            
            	delete current;
        	}
    	}
		
	}
	else
	{
		cout << "no record found"; 
	}

}
