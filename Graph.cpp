#include <iostream>
#include <fstream>
#include <string>

using namespace std;


// CITY STRUCTURE
struct City
{
    int id;
    char name[30];

    int x, y;

    string weather;
    float weatherMultiplier; //For finding time based on weather factor
};


// EDGE NODE STRUCTURE : Road
struct EdgeNode
{
    int destination;

    int distance;
    int speed;
    int fare;

    string mode;
    int trafficPercent;

    EdgeNode* next;
};


// GRAPH STRUCTURE
struct Graph
{
    int totalCities;

    City cities[100];

    EdgeNode* head[100];


    // CONSTRUCTOR
    Graph()
    {
        totalCities = 0;

        for(int i = 0; i < 100; i++)
        {
            head[i] = NULL;
        }
    }


    // ADD EDGE TO ADJACENCY LIST
    void addEdge(int source, int destination, int distance, int speed, int fare, string mode, int trafficPercent)
    {
        EdgeNode* newNode = new EdgeNode;

        newNode->destination = destination;

        newNode->distance = distance;
        newNode->speed = speed;
        newNode->fare = fare;
        newNode -> mode = mode;
        newNode->trafficPercent = trafficPercent;

        //Add this road to our cities existing roads at the front
        newNode->next = head[source];
        head[source] = newNode;
    }


    // LOAD DATASET
    void loadDataset(const string filename)
    {
        ifstream fin(filename);

        if(!fin)
        {
            cout << "File could not be opened!";
            return;
        }


        // READ CITIES

        fin >> totalCities;

        for(int i = 0; i < totalCities; i++)
        {
            fin >> cities[i].id;
            fin >> cities[i].name;

            fin >> cities[i].x;
            fin >> cities[i].y;

            fin >> cities[i].weather;

            fin >> cities[i].weatherMultiplier;
        }


        // READ ROADS

        int totalRoads;

        fin >> totalRoads;

        for(int i = 0; i < totalRoads; i++)
        {
            int source, destination;

            int distance, speed, fare;

            int traffic;

            string mode;


            fin >> source >> destination;

            fin >> distance >> speed >> fare;

            fin >> mode >> traffic;

            //We do this for bidirectional roads
            // ADD FORWARD CONNECTION

            addEdge(source, destination, distance, speed, fare, mode, traffic);
            // ADD REVERSE CONNECTION
            addEdge(destination, source, distance, speed, fare, mode, traffic);
        }


        fin.close();

        cout << "\nDataset loaded successfully!\n";
    }


    // CALCULATE DYNAMIC TRAVEL TIME
    float calculateTravelTime(int source, EdgeNode* road)
    {
        float baseTime;

        baseTime = (float)road->distance / road->speed;


        float trafficFactor;

        trafficFactor = 1 + road->trafficPercent / 100.0;


        int destination = road->destination;

        float weatherFactor;

        weatherFactor = (cities[source].weatherMultiplier + cities[destination].weatherMultiplier) / 2.0;


        float finalTime;

        finalTime = baseTime * trafficFactor * weatherFactor;

        return finalTime;
    }


    // DISPLAY ADJACENCY LIST
    void displayGraph()
    {
        cout << "\n========== GRAPH ==========\n";

        for(int i = 0; i < totalCities; i++)
        {
            cout << "\n" << cities[i].name << " --> ";

            EdgeNode* temp = head[i];

            while(temp != NULL)
            {
                cout << cities[temp->destination].name;
                cout << " --> ";

                temp = temp->next;
            }

            cout << "NULL\n";
        }

        cout << "\n===========================\n";
    }
};


// MAIN FUNCTION
int main()
{
    Graph g;

    g.loadDataset("network_data.txt");

    g.displayGraph();

    return 0;
}