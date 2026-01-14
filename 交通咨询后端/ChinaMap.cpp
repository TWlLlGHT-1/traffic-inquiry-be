#include "ChinaMap.h" 
#include <fstream>
#include <queue>
#include <stack>
#include <algorithm>
#include <climits> 
using namespace std;
// ==========================================
// 1. City 结构体实现
// ==========================================
ChinaMap::City::City(int i, string n, string c) : id(i), name(n), code(c) {}

json ChinaMap::City::to_json() const {
    return json{
        {"id", id},
        {"name", name},
        {"code", code}
    };
}

ChinaMap::City ChinaMap::City::from_json(const json& j) {
    int id = j.at("id");
    string name = j.at("name");
    string code = j.at("code");
    return City(id, name, code);
}

// ==========================================
// 2. Route 结构体实现
// ==========================================
ChinaMap::Route::Route(int f, int t, string s, string e, string n, int i, int p,int tp)
    : from(f), to(t), startTime(s), endTime(e), num(n), id(i), price(p) ,type(tp){
}

json ChinaMap::Route::to_json() const {
    return json{
        {"from", from}, {"to", to},
        {"startTime", startTime}, {"endTime", endTime},
        {"num", num}, {"price", price},{"type",type},{"id",id}
    };
}

ChinaMap::Route ChinaMap::Route::from_json(const json& j) {
    return Route(
        j.at("from"), j.at("to"),
        j.at("startTime"), j.at("endTime"),
        j.at("num"), j.at("id"), j.at("price"), j.at("type")
    );
}

// ==========================================
// 3. 文件操作
// ==========================================
void ChinaMap::load_from_file(const string& city_file_name, const string& route_file_name) {
    // 读取城市
    ifstream cityFile(city_file_name);
    if (cityFile.is_open()) {
        if (cityFile.peek() != ifstream::traits_type::eof()) {
            json jarr;
            cityFile >> jarr;
            city_map.clear();
            current_city_id = 0;
            if (jarr.is_array()) {
                for (const auto& j : jarr) {
                    City c = City::from_json(j);
                    city_map[c.id] = c;
					city_name_to_id[c.name] = c.id;
                    if (c.id > current_city_id) current_city_id = c.id;
                }
            }
        }
        cityFile.close();
    }

    // 读取路线
    ifstream routeFile(route_file_name);
    if (routeFile.is_open()) {
        if (routeFile.peek() != ifstream::traits_type::eof()) {
            json jarr;
            routeFile >> jarr;
            route_map.clear();
            graph.clear();
            current_route_id = 0;
            if (jarr.is_array()) {
                for (const auto& j : jarr) {
                    Route r = Route::from_json(j);
                    route_map[r.id] = r;
                    graph[r.from].push_back(r);
                    if (r.id > current_route_id) current_route_id = r.id;
                }
            }
        }
        routeFile.close();
    }
}

void ChinaMap::save_to_file(const string& city_file_name, const string& route_file_name) {
    // 保存城市
    json j_cities = json::array();
    for (const auto& [id, city] : city_map) {
        j_cities.push_back(city.to_json());
    }
    ofstream cityFile(city_file_name);
    cityFile << j_cities.dump(4);
    cityFile.close();

    // 保存路线
    json j_routes = json::array();
    for (const auto& [id, route] : route_map) {
        j_routes.push_back(route.to_json());
    }
    ofstream routeFile(route_file_name);
    routeFile << j_routes.dump(4);
    routeFile.close();
}

// ==========================================
// 4. 城市操作
// ==========================================
void ChinaMap::addCity(const string& name, const string& code) {
    int id = ++current_city_id;
    City c(id, name, code);
    city_map[id] = c;
	city_name_to_id[name] = id;
    save_to_file();
}

bool ChinaMap::deleteCity(int id) {
    if (city_map.find(id) == city_map.end()) return false;
	city_name_to_id.erase(city_map[id].name);
    city_map.erase(id);
    save_to_file();
    return true;
}

bool ChinaMap::updateCity(int id, const string& newName, const string& newCode) {
    if (city_map.find(id) == city_map.end()) return false;
    city_name_to_id.erase(city_map[id].name);
    city_map[id].name = newName;
    city_map[id].code = newCode;
    city_name_to_id[newName] = id;
    save_to_file();
    return true;
}

json ChinaMap::getAllCities() const {
    json j = json::array();
    for (const auto& [id, city] : city_map) {
        j.push_back(city.to_json());
    }
    return j;
}

json ChinaMap::getCity(int id) {
    if (city_map.find(id) != city_map.end()) {
        return city_map[id].to_json();
    }
    return json{};
}

// ==========================================
// 5. 路线操作
// ==========================================
void ChinaMap::addRoute(int from, int to, string startTime, string endTime, string num, int price,int type) {
    int id = ++current_route_id;
    Route r(from, to, startTime, endTime, num, id, price,type);
    route_map[id] = r;
    graph[from].push_back(r);
    save_to_file();
}

bool ChinaMap::deleteRoute(int id) {
    if (route_map.find(id) == route_map.end()) return false;
    Route r = route_map[id];
    route_map.erase(id);
    // 从邻接表 graph 中删除
    auto& routes = graph[r.from];
    for (auto it = routes.begin(); it != routes.end(); ) {
        if (it->id == id) {
            it = routes.erase(it);
        }
        else {
            ++it;
        }
    }
    save_to_file();
    return true;
}

bool ChinaMap::updateRoute(int id, int from, int to, string startTime, string endTime, string num, int price,int type) {
    if (route_map.find(id) == route_map.end()) return false;
    deleteRoute(id);
    Route r(from, to, startTime, endTime, num, id, price,type);
    route_map[id] = r;
    graph[from].push_back(r);
    save_to_file();
    return true;
}

json ChinaMap::getAllRoutes() const {
    json j = json::array();
    for (const auto& [id, route] : route_map) {
        if (city_map.find(route.from)!= city_map.end() && city_map.find(route.to) != city_map.end())j.push_back(route.to_json());
    }
    return j;
}

json ChinaMap::getRoute(int id) {
    if (route_map.find(id) != route_map.end() &&(city_map.find(route_map[id].from) != city_map.end() && city_map.find(route_map[id].to) != city_map.end())) {
        return route_map[id].to_json();
    }
    return json{};
}

// ==========================================
// 6. 最优决策算法
// ==========================================

json ChinaMap::getCheapestPath(int from, int to) {
    json path = json::array();
    json j;
    if (city_map.find(from) == city_map.end() || city_map.find(to) == city_map.end()) {
        j["code"] = 404;
        j["value"] = 1e9;
        j["path"] = path;
        return j;
    }
    j["code"] = 200;
    map<int, int> dis;
    map<int, Route> preRoute;
    for (auto& [id, city] : city_map) dis[id] = 1e9;
    priority_queue<array<int,2>, vector<array<int, 2>>, greater<array<int, 2>>> q;
    dis[from] = 0;
    q.push({ 0, from });
    while (!q.empty()) {
        int d = q.top()[0];
        int u = q.top()[1];
        q.pop();
        for (auto& route : graph[u]) {
            int v = route.to;
            int cost = route.price;
            if (dis[u] + cost < dis[v]) {
                dis[v] = dis[u] + cost;
                preRoute[v] = route;
                q.push({ dis[v], v });
            }
        }
    }
    if (dis[to] == 1e9) {
        j["code"] = 404;
        j["value"] = dis[to];
        j["path"] = path;
        return j;
    }
    else {
        auto dfs = [&](int u, auto&& dfs)->void {
            if (u != from) {
                dfs(preRoute[u].from, dfs);
                path.push_back(preRoute[u].to_json());
            }
            };
        dfs(to, dfs);
        j["code"] = 200;
        j["value"] = dis[to];
        j["path"] = path;
        return j;
    }
}

json ChinaMap::getFastestPath(int from, int to) {
    auto str_to_int = [&](string str)->int {
        int h = 0, m = 0;
        int p = 0;
        for (int i = 0; i < str.size(); i++) {
            if (str[i] == ':') {
                p = 1;
            }
            else {
                if (!p) {
                    h = h * 10 + (str[i] - '0');
                }
                else {
                    m = m * 10 + (str[i] - '0');
                }
            }
        }
        return h * 60 + m;
    };
    json path = json::array();
    json j;
    if (city_map.find(from) == city_map.end() || city_map.find(to) == city_map.end()) {
        j["code"] = 404;
        j["value"] = 0;
        j["path"] = path;
        return j;
    }
    j["code"] = 200;
    map<int, int> edtime;
    map<int, Route> preRoute;
    for (auto& [id, city] : city_map) edtime[id] = 1e9;
    priority_queue<array<int, 2>, vector<array<int, 2>>, greater<array<int, 2>>> q;
    edtime[from] = 0;
    q.push({ 0, from });
    while (!q.empty()) {
        int d = q.top()[0];
        int u = q.top()[1];
        q.pop();
        for (auto& route : graph[u]) {
            int v = route.to;
            int stt = str_to_int(route.startTime);
            int edt = str_to_int(route.endTime);
            int res = 0;
            if (stt >= edtime[u]%1440) res = edtime[u] + (stt - edtime[u]%1440)+(edt-stt+1440)%1440;
            else res = edtime[u] + 1440-edtime[u]%1440 +stt+ (edt - stt + 1440) % 1440;
            if (res < edtime[v]) {
                edtime[v] = res;
                preRoute[v] = route;
                q.push({ edtime[v], v });
            }
        }
    }
    if (edtime[to] == 1e9) {
        j["code"] = 404;
        j["value"] = edtime[to];
        j["path"] = path;
        return j;
    }
    else {
        auto dfs = [&](int u, auto&& dfs)->void{
            if (u != from) {
                dfs(preRoute[u].from,dfs);
                path.push_back(preRoute[u].to_json());
            }
            };
        dfs(to, dfs);
        j["code"] = 200;
        j["value"] = edtime[to];
        j["path"] = path;
        return j;
    }
}

json ChinaMap::getLessTransferPath(int from, int to) {
    json path = json::array();
    json j;
    if (city_map.find(from) == city_map.end() || city_map.find(to) == city_map.end()) {
        j["code"] = 404;
        j["value"] = 1e9;
        j["path"] = path;
        return j;
    }
    j["code"] = 200;
    map<int, int> dis;
    map<int, Route> preRoute;
    //map<int, int> preCity;
    for (auto& [id, city] : city_map) dis[id] = 1e9;
    queue<int> q;
    dis[from] = 0;
    q.push(from );
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (u == to) break;
        for (auto& route : graph[u]) {
            int v = route.to;
            if (dis[v] == 1e9) {
                dis[v] = dis[u] + 1; 
                preRoute[v] = route; 
                q.push(v);
            }
        }
    }
    if (dis[to] == 1e9) {
        j["code"] = 404;
        j["value"] = dis[to];
        j["path"] = path;
        return j;
    }
    else {
        auto dfs = [&](int u, auto&& dfs)->void {
            if (u != from) {
                dfs(preRoute[u].from, dfs);
                path.push_back(preRoute[u].to_json());
            }
            };
        dfs(to, dfs);
        j["code"] = 200;
        j["value"] = dis[to];
        j["path"] = path;
        return j;
    }
}