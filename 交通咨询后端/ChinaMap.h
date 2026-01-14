#include "include/nlohmann/json.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;
using namespace nlohmann;

class ChinaMap {
public:
    struct City {
        string name;
        string code;
        int id;
        City(int i, string n, string c);
        City() = default;
        json to_json() const;
        static City from_json(const json& j);
    };

    struct Route {
        int from;
        int to;
        string startTime;
        string endTime;
        string num;
        int id;
        int price;
        int type;
        Route(int f, int t, string s, string e, string n, int i, int p,int tp);
        Route() = default;
        json to_json() const;
        static Route from_json(const json& j);
    };

public:
    map<int, City> city_map;
	map<string, int> city_name_to_id;
    map<int, Route> route_map;
    map<int, vector<Route>> graph;

public:
    int current_city_id;
    int current_route_id;

    // 文件操作
    void load_from_file(const string& city_file_name = "city.json", const string& route_file_name = "route.json");
    void save_to_file(const string& city_file_name = "city.json", const string& route_file_name = "route.json");

    // 城市操作
    void addCity(const string& name, const string& code);
    bool deleteCity(int id);
    bool updateCity(int id, const string& newName, const string& newCode);
    json getAllCities() const;
    json getCity(int id);

    // 路线操作
    void addRoute(int from, int to, string startTime, string endTime, string num, int price,int type);
    bool deleteRoute(int id);
    bool updateRoute(int id, int from, int to, string startTime, string endTime, string num, int price,int type);
    json getAllRoutes() const;
    json getRoute(int id);

    // 最优决策功能
    json getCheapestPath(int from, int to);
    json getFastestPath(int from, int to);
    json getLessTransferPath(int from, int to);
};