#include<vector>
#include<string>
#include<unordered_map>
using namespace std;

class Edge {
public:
    int to=-1;
    int time=0;
    bool isOpen=true;

};
class Graph {
private:
 unordered_map<int, vector<Edge>> adjacent; //key is the location ID, while the values are all adjacent roads to that location
    unordered_map<int,string> locationNames;


public:
    bool addLocation(int id, string& name);
    bool addEdge(int id_1, int id_2, int time);
    bool toggleEdge(int id_1, int id_2);
    string checkEdgeStatus(int id_1,int id_2);
    bool isConnected(int id_1, int id_2);





};