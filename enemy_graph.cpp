#include "enemy_graph.hpp"
#include <iostream>

EnemyGraph::EnemyGraph() 
{
	return;
}

EnemyGraph::~EnemyGraph() 
{
    for (auto entry : vertices) 
    {
        delete entry.second;
    }
    vertices.clear();
}

Vertex* EnemyGraph::addVertex(string id) {
    // Check for unique ID
    if (vertices.count(id) > 0) {
        cout << "ID already exists: " << id << endl;
        return nullptr;
    }
    Vertex* v = new Vertex();
    v->id = id;
	v->distance = 0;
	v->solved = false;
    vertices.insert({id, v});
    return v;
}

Vertex* EnemyGraph::searchVertex(string id) {
	Vertex* toReturn = nullptr;
	for (auto entry : vertices) {
		if (entry.first == id)
			return entry.second;
	}
	return toReturn;
}

/**
 * Adds an undirected edge between two vertices with specified IDs.
 */
void EnemyGraph::addEdge(string v1_id, string v2_id, string enemy_id) {
    // Verify that the IDs exist and are unique
    if (v1_id == v2_id) {
        cout << "v1_id and v2_id must be different!" << endl;
        return;
    }
    if (vertices.count(v1_id) == 0) {
        cout << "No Vertex with ID: " << v1_id << endl;
        return;
    }
    if (vertices.count(v2_id) == 0) {
        cout << "No Vertex with ID: " << v2_id << endl;
        return;
    }

    Vertex* v1 = vertices.at(v1_id);
    Vertex* v2 = vertices.at(v2_id);

    // Verify that edge doesn't already exist
    for (const auto &v : v1->adjacent) {
        if (v.v->id == v2_id) {
            cout << "There is already an edge between " << v1_id << " and " << v2_id << endl;
            return;
        }
    }
    for (const auto &v : v2->adjacent) {
        if (v.v->id == v1_id) {
            cout << "There is already an edge between " << v1_id << " and " << v2_id << endl;
            return;
        }
    }

    AdjacentVertex adj_v2;
    adj_v2.v = v2;
    adj_v2.enemy_id = enemy_id;
    v1->adjacent.push_back(adj_v2);

    AdjacentVertex adj_v1;
    adj_v1.v = v1;
    adj_v1.enemy_id = enemy_id;
    v2->adjacent.push_back(adj_v1);
}

/**
 *
 */
void EnemyGraph::buildGraphFromFile(string fname) 
{
    
    ifstream ifile;
    ifile.open(fname.c_str());
    if( !ifile.is_open())
    {
        cout<<"wrong file name or path"<<endl;
        return;
    }
    string line;
    while(getline(ifile,line))
    {
        stringstream s(line);
        string type; // vertex or edge
		string vertex_ID; // data for vertex
		string vertex1, vertex2, charName; // data for edges
        getline(s,type,';'); //cout<<movieName<<endl;
		if (type == "vertex") {
        	getline(s,vertex_ID,';'); 
			addVertex(vertex_ID);
		} else if (type == "edge") {
        	getline(s,vertex1,';');
        	getline(s,vertex2,';'); 
        	getline(s,charName,';'); 
			addEdge(vertex1, vertex2, charName);
		} else {
			cout << "line read error..." << endl;
		}
    }
    
}

/**
 *  Your implmentation should run a Dijkstra's search from the start vertex to the end
 *   - Edges are labeled with character names, 
 *   - Edge weights will be the character's highest damage item
 */
int EnemyGraph::findEasiestPath(HashTable ht) {
	//TODO
    if(vertices.empty() == true)
    {
        return -1;
    }
   
    unordered_map<string,int> distances;
    unordered_map<string,bool> visited;
    string start = "start";
    string end = "end";
     

    if(vertices.count(start) == 0 || vertices.count(end) == 0)
    {
        return -1;
    }

    for(auto& pair : vertices)
    {
        distances[pair.first] = INT_MAX;
        visited[pair.first] = false;
    }
    distances[start] = 0;

    while(true)
    {
        string current = "";
        int minDistance = INT_MAX;
        for(auto& pair : distances)
        {
            if(!visited[pair.first] && pair.second < minDistance)
            {
                minDistance = pair.second;
                current = pair.first;
            }
        }
        if(current == "")
        {
            break;
        }
        if(current == "end")
        {
            break;
        }

        visited[current] = true;
        Vertex* currentV = vertices[current];

        for(auto& neighbor : currentV->adjacent)
        {
            string neighborRoom = neighbor.v->id;

            node* enemy = ht.searchCharacter(neighbor.enemy_id);
            int weight = INT_MAX;
            if(enemy != nullptr && !enemy->pq.isEmpty())
            {
                weight = enemy->pq.peek()->damage;
            }

            if(!visited[neighborRoom] && distances[current] + weight < distances[neighborRoom])
            {
                distances[neighborRoom] = distances[current] + weight;
            }
        }
    }
    if(distances[end] == INT_MAX)
    {
        return -1;
    }
    else
    {
        return distances[end];
    }
}

