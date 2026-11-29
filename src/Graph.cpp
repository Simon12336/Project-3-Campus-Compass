#include "Graph.h"

bool Graph::addLocation(int id, string& name)
{
    if (locationNames.find(id)==locationNames.end()) //If id is not already in the nameslist
    {
        locationNames[id]=name;

        adjacent[id];

        return true;

    }


   return false;

}

bool Graph::addEdge(int id_1, int id_2, int time)
{
    if (locationNames.find(id_1)!=locationNames.end() && locationNames.find(id_2)!=locationNames.end()) //If both locations are found
    {
        Edge id_1_adj;
        id_1_adj.to=id_2;
        id_1_adj.time=time;
        id_1_adj.isOpen=true;

        Edge id_2_adj;
        id_2_adj.to=id_1;
        id_2_adj.time=time;
        id_2_adj.isOpen=true;


        adjacent[id_1].push_back(id_1_adj);

        adjacent[id_2].push_back(id_2_adj);

        return true;
    }

    return false;
}

bool Graph::toggleEdge(int id_1, int id_2)
{
    if (locationNames.find(id_1)!=locationNames.end() && locationNames.find(id_2)!=locationNames.end()) //If both locations are found
    {
        for (Edge& edge: adjacent[id_1])
        {
            if (edge.to==id_2)
            {
                edge.isOpen= !edge.isOpen;
            }
        }

        for (Edge& edge: adjacent[id_2])
        {
            if (edge.to==id_1)
            {
                edge.isOpen= !edge.isOpen;
            }
        }

        return true;
    }
    return false;
}

string Graph::checkEdgeStatus(int id_1, int id_2)
{
    if (locationNames.find(id_1)!=locationNames.end() && locationNames.find(id_2)!=locationNames.end()) //If both locations are found
    {
        for (const Edge& edge: adjacent[id_1])
        {
            if (edge.to==id_2)
            {
                if (edge.isOpen)
                    return "open";
                else
                    return "closed";
            }
        }
    }
    return "DNE";
}

bool Graph::isConnected(int id_1, int id_2)
{
    queue<int> location_to_check;
    unordered_set<int> visited_location;

    if (locationNames.find(id_1)!=locationNames.end() && locationNames.find(id_2)!=locationNames.end())

    {
        if (id_1==id_2)
        {
            return true;
        }

        location_to_check.push(id_1);
        visited_location.insert(id_1);
        while (!location_to_check.empty()) //While locations to check are not empty
        {
            //parse through the adjacent edges of id_1
            //push them into visited locations
            int current=location_to_check.front();
            location_to_check.pop();

                for (const Edge& edge: adjacent.at(current))
                {
                    if (edge.isOpen)
                    {
                        if (edge.to==id_2)
                        {
                            return true;

                        }
                        if (visited_location.find(edge.to)==visited_location.end())
                        {
                            visited_location.insert(edge.to);
                            location_to_check.push(edge.to);
                        }
                    }

                }


        }

    }
    return false;
}



bool Graph::hasLocation(int id) {
    if (locationNames.find(id)==locationNames.end())
    {
        return false;
    }
    return true;
}
ShortestPathResult Graph::shortestDistances(int start)
{
    ShortestPathResult result;
    auto& distances = result.distances;
    auto& previous = result.previous;

    if (adjacent.find(start)== adjacent.end())
    {
        return result;
    }
    const auto infinity = numeric_limits<int>::max();
    for (const auto& location:adjacent)
    {
        distances[location.first]=infinity;

    }
    distances[start]=0;
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq;//first pair initializw info, vector is for storing info, and greater is to find pritority
    pq.push({0,start});

    while (!pq.empty())
    {
        auto current =pq.top();
        pq.pop();

        int current_distance= current.first;
        int current_location= current.second;
        if (current_distance> distances[current_location])
        {
            continue;
        }

        for (const Edge& edge: adjacent[current_location])
        {
            if (!edge.isOpen) {
                continue;
            }

            int new_distance = current_distance+edge.time;

            if (new_distance < distances[edge.to])
            {
                distances[edge.to]=new_distance;
                previous[edge.to]=current_location;
                pq.push({new_distance,edge.to});
            }

        }



    }
    return result;

}

vector<int> Graph::reconstructPath(const ShortestPathResult &paths, int start, int destination)
{
    vector<int> path;
    auto distance=paths.distances.find(destination);
    if (distance==paths.distances.end()|| distance->second==numeric_limits<int>::max())
    {
        return path;
    }

int current=destination;
    while (current!=start)  //Transversing the previous distances backwards
    {
        path.push_back(current);
        auto previous=paths.previous.find(current);

        if (previous==paths.previous.end()) {
            return {};
        }
        current= previous->second;




    }
    path.push_back(start);
    reverse(path.begin(), path.end());
    return path;
}

int Graph::minimumSpanningTree(const unordered_set<int> &vertices)
{
    if (vertices.empty())
    {
        return 0;
    }

    int start = *vertices.begin();

    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq;

    unordered_set<int> visited;
    int total_cost=0;
    pq.push({0,start});


    while (!pq.empty())
    {
        auto current =pq.top();
        pq.pop();
        int edgeweight= current.first;
        int currentlocation=current.second;

        if (visited.find(currentlocation) != visited.end())
        {
            continue;
        }
        visited.insert(currentlocation);
        total_cost+=edgeweight;
        for (const Edge& edge: adjacent[currentlocation])
        {
            if (vertices.find(edge.to)==vertices.end())
            {
                continue;
            }
            if (visited.find(edge.to)==visited.end()) //avoids pushing into the queue if already visited
            {
                pq.push({edge.time,edge.to});
            }
        }
    }
    return total_cost;


}

