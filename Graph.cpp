#include <iostream>
#include <fstream>
#include <string>

using namespace std;


// CITY STRUCTURE
struct City
{
    int id;
    string name;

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

struct HeapNode
{
    int cityID;
    float distance;
};

class MinHeap
{
private:
    HeapNode* arr;
    int size;
    int capacity;

    void heapifyUp(int index)
    {
        while(index > 0)
        {
            int parent = (index - 1) / 2;

            if(arr[index].distance < arr[parent].distance)
            {
                HeapNode temp = arr[index];
                arr[index] = arr[parent];
                arr[parent] = temp;

                index = parent;
            }
            else
                break;
        }
    }

    void heapifyDown(int index)
    {
        while(true)
        {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int smallest = index;

            if(left < size && arr[left].distance < arr[smallest].distance)
                smallest = left;

            if(right < size && arr[right].distance < arr[smallest].distance)
                smallest = right;

            if(smallest != index)
            {
                HeapNode temp = arr[index];
                arr[index] = arr[smallest];
                arr[smallest] = temp;

                index = smallest;
            }
            else
                break;
        }
    }

public:
    MinHeap(int cap)
    {
        capacity = cap;
        size = 0;
        arr = new HeapNode[capacity];
    }

    void insert(int cityID, float distance)
    {
        //Our MinHeap contains previous distances of cities too, so if size exceeds capacity, we 
        //create a new array and copy elements into it
        if(size == capacity)
        {
            capacity *= 2;
            HeapNode* newArr = new HeapNode[capacity];

            for(int i = 0; i < size; i++)
                newArr[i] = arr[i];

            delete[] arr;
            arr = newArr;
        }

        //Size keeps track of current no of entries
        arr[size].cityID = cityID;
        arr[size].distance = distance;

        heapifyUp(size); //Start from the current node
        size++;
    }

    HeapNode extractMin()
    {
        HeapNode result = arr[0];
        arr[0] = arr[size - 1];
        size--;

        if(size > 0)
            heapifyDown(0);

        return result;
    }

    bool isEmpty()
    {
        return size == 0;
    }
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

        trafficFactor = 1 + road->trafficPercent / 100.0; //Traffic increase in %age


        int destination = road->destination;

        float weatherFactor;

        weatherFactor = (cities[source].weatherMultiplier + cities[destination].weatherMultiplier) / 2.0; //Average Weather


        float finalTime;

        finalTime = baseTime * trafficFactor * weatherFactor;

        return finalTime;
    }

    const int INF = 99999;
    //DIJKSTRA'S ALGORITHM
    void dijkstra(int source)
{
    int c = totalCities;
    float dist[100];
    bool visited[100];
    int parent[100];

    // Initialize arrays
    for(int i = 0; i < c; i++)
    {
        dist[i] = INF;
        visited[i] = false;
        parent[i] = -1;
    }

    dist[source] = 0;

    // Create heap and insert source
    MinHeap heap(100);
    heap.insert(source, 0);

    // Process cities while heap is not empty (heap stores entries waiting to be processed)
    while(!heap.isEmpty())
    {
        HeapNode current = heap.extractMin();
        int u = current.cityID;

        // Skip outdated entries
        if(current.distance != dist[u] || visited[u])
            continue;
        
        visited[u] = true;

        // Traverse adjacent roads
        EdgeNode* p = head[u];

        while(p != NULL)
        {
            int adjNode = p->destination;
            float newDistance = dist[u] + calculateTravelTime(u, p);

            if(!visited[adjNode] && newDistance < dist[adjNode])
            {
                dist[adjNode] = newDistance;
                parent[adjNode] = u;

                // Insert improved distance into heap
                heap.insert(adjNode, newDistance);
            }

            p = p->next;
        }
    }

    // Display shortest travel times
    cout << "\nShortest travel times from " << cities[source].name << ":\n";

    for(int i = 0; i < c; i++)
    {
        cout << cities[i].name << " : " << dist[i] << " hours\n";
    }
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

    g.dijkstra(0);

    return 0;
}
