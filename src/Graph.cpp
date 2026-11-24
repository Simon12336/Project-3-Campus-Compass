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