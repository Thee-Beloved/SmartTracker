#include <iostream>
#include <string>
using namespace std;

// ================== ROLE CLASS =====================
class Role {
public:
    int role_id;
    string role_title;
    string role_description;

    void addRole() {
        cout << "Role added: " << role_title << endl;
    }

    void editRole() {
        cout << "Role edited: " << role_title << endl;
    }

    void searchRole() {
        cout << "Searching Role ID: " << role_id << endl;
    }
};

// ================== PERMISSION CLASS =====================
class Permission {
public:
    int permission_id;
    int permission_role_id;
    string permission_title;

    void addPermission() {
        cout << "Permission added: " << permission_title << endl;
    }

    void editPermission() {
        cout << "Permission edited: " << permission_title << endl;
    }

    void searchPermission() {
        cout << "Searching Permission ID: " << permission_id << endl;
    }
};

// ================== USER CLASS =====================
class User {
public:
    int user_id;
    int user_role_id;
    string user_name;
    string user_email;
    string user_dob;

    void addUser() {
        cout << "User added: " << user_name << endl;
    }

    void editUser() {
        cout << "User edited: " << user_name << endl;
    }

    void deleteUser() {
        cout << "User deleted: " << user_name << endl;
    }
};

// ================== TRAFFIC POLICE CLASS =====================
class TrafficPolice {
public:
    int traffic_police_id;
    string traffic_police_name;
    string traffic_police_designation;
    string traffic_police_password;

    void addTrafficPolice() {
        cout << "Traffic police added: " << traffic_police_name << endl;
    }

    void editTrafficPolice() {
        cout << "Traffic police edited: " << traffic_police_name << endl;
    }

    void deleteTrafficPolice() {
        cout << "Traffic police deleted: " << traffic_police_name << endl;
    }

    void searchTrafficPolice() {
        cout << "Searching Traffic Police ID: " << traffic_police_id << endl;
    }
};

// ================== TRAFFIC CLASS =====================
class Traffic {
public:
    int traffic_id;
    string traffic_name;
    string traffic_type;
    string traffic_description;

    void addTraffic() {
        cout << "Traffic record added: " << traffic_name << endl;
    }

    void editTraffic() {
        cout << "Traffic record edited: " << traffic_name << endl;
    }

    void deleteTraffic() {
        cout << "Traffic record deleted: " << traffic_name << endl;
    }

    void searchTraffic() {
        cout << "Searching Traffic ID: " << traffic_id << endl;
    }
};

// ================== ROUTES CLASS =====================
class Routes {
public:
    int route_id;
    int route_length;
    string route_name;
    string route_type;
    string route_description;

    void addRoutes() {
        cout << "Route added: " << route_name << endl;
    }

    void editRoutes() {
        cout << "Route edited: " << route_name << endl;
    }

    void deleteRoutes() {
        cout << "Route deleted: " << route_name << endl;
    }
};

// ================== DIVERSION CLASS =====================
class Diversion {
public:
    int diversion_id;
    string diversion_type;
    string diversion_description;

    void addDiversion() {
        cout << "Diversion added: " << diversion_type << endl;
    }

    void editDiversion() {
        cout << "Diversion edited: " << diversion_type << endl;
    }

    void searchDiversion() {
        cout << "Searching Diversion ID: " << diversion_id << endl;
    }
};

// ================== LENGTH CLASS =====================
class Length {
public:
    int length_id;
    string length_name;
    string length_description;
    string length_type;

    void addLength() {
        cout << "Length added: " << length_name << endl;
    }

    void editLength() {
        cout << "Length edited: " << length_name << endl;
    }

    void searchLength() {
        cout << "Searching Length ID: " << length_id << endl;
    }
};

//  MAIN PROGRAM 
int main() {

    Role r;
    r.role_id = 1;
    r.role_title = "Admin";
    r.addRole();

    User u;
    u.user_id = 101;
    u.user_name = "Moses Mugi";
    u.addUser();

    Traffic t;
    t.traffic_id = 22;
    t.traffic_name = "Heavy Traffic";
    t.addTraffic();

    Routes route;
    route.route_id = 55;
    route.route_name = "Highway 7";
    route.addRoutes();

    return 0;
}



