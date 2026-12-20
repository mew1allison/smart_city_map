
#include <iostream>
#include <cstring>
#include "HashMap.h"

using namespace std;

// Constructor
HashMap::HashMap()
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        table[i] = NULL;
    }
}

// Destructor
HashMap::~HashMap()
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        HashNode* current = table[i];

        while (current != NULL)
        {
            HashNode* temp = current;
            current = current->next;
            delete temp;
        }
    }
}

// Hash Function
int HashMap::hashFunction(const char cityName[])
{
    unsigned long hash = 0;

    for (int i = 0; cityName[i] != '\0'; i++)
    {
        hash = hash * 31 + cityName[i];
    }

    return hash % TABLE_SIZE;
}

// Insert City
void HashMap::insert(const char cityName[],
                     int nodeIndex,
                     const char weather[],
                     float weatherMultiplier)
{
    // Check if city already exists
    HashNode* existing = search(cityName);

    if (existing != NULL)
    {
        existing->nodeIndex = nodeIndex;

        strcpy(existing->weather, weather);

        existing->weatherMultiplier = weatherMultiplier;

        return;
    }

    int index = hashFunction(cityName);

    HashNode* newNode = new HashNode;

    strcpy(newNode->cityName, cityName);

    newNode->nodeIndex = nodeIndex;

    strcpy(newNode->weather, weather);

    newNode->weatherMultiplier = weatherMultiplier;

    newNode->trafficMultiplier = 1.0;

    // Separate Chaining
    newNode->next = table[index];

    table[index] = newNode;
}

// Search City
HashNode* HashMap::search(const char cityName[])
{
    int index = hashFunction(cityName);

    HashNode* current = table[index];

    while (current != NULL)
    {
        if (strcmp(current->cityName, cityName) == 0)
        {
            return current;
        }

        current = current->next;
    }

    return NULL;
}

// Update Weather
void HashMap::updateWeather(const char cityName[],
                            const char newWeather[],
                            float newMultiplier)
{
    HashNode* city = search(cityName);

    if (city != NULL)
    {
        strcpy(city->weather, newWeather);

        city->weatherMultiplier = newMultiplier;
    }
}

// Update Traffic
void HashMap::updateTraffic(const char cityName[],
                           float newMultiplier)
{
    HashNode* city = search(cityName);

    if (city != NULL)
    {
        city->trafficMultiplier = newMultiplier;
    }
}

// Display Hash Table
void HashMap::display()
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        cout << "\nBucket " << i << ": ";

        HashNode* current = table[i];

        while (current != NULL)
        {
            cout << current->cityName
                 << " [Index: " << current->nodeIndex
                 << ", Weather: " << current->weather
                 << ", Weather Multiplier: " << current->weatherMultiplier
                 << ", Traffic Multiplier: " << current->trafficMultiplier
                 << "] -> ";

            current = current->next;
        }

        cout << "NULL";
    }

    cout << endl;
}
