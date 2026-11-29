#include<vector>
#include<string>
#include<unordered_map>
#include<unordered_set>
#include<queue>
#include <limits>
#include <functional>

using namespace std;

class Edge {
public:
    int to=-1;
    int time=0;
    bool isOpen=true;

};
struct ShortestPathResult
{
    unordered_map<int,int> distances;
    unordered_map<int,int> previous;
};
class Graph {
private:
 unordered_map<int, vector<Edge>> adjacent; //key is the location ID, while the values are all adjacent roads to that location
    unordered_map<int,string> locationNames;


public:
    bool hasLocation(int id);
    bool addLocation(int id, string& name);
    bool addEdge(int id_1, int id_2, int time);
    bool toggleEdge(int id_1, int id_2);
    string checkEdgeStatus(int id_1,int id_2);
    bool isConnected(int id_1, int id_2);
    ShortestPathResult shortestDistances(int start);
    vector<int> reconstructPath(const ShortestPathResult& paths, int start, int destination);
    int minimumSpanningTree(const unordered_set<int>& vertices);






};