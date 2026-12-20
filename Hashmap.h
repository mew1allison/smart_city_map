
#ifndef HASHMAP_H
#define HASHMAP_H

const int TABLE_SIZE = 10;

struct HashNode
{
    char cityName[30];
    int nodeIndex;

    char weather[20];
    float weatherMultiplier;
    float trafficMultiplier;

    HashNode* next;
};

class HashMap
{
private:

    HashNode* table[TABLE_SIZE];

    int hashFunction(const char cityName[]);

public:

    HashMap();

    ~HashMap();

    void insert(const char cityName[], int nodeIndex,
                const char weather[], float weatherMultiplier);

    HashNode* search(const char cityName[]);

    void updateWeather(const char cityName[],
                       const char newWeather[],
                       float newMultiplier);

    void updateTraffic(const char cityName[],
                       float newMultiplier);

    void display();
};

#endif

