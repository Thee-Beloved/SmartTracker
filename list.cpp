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
};

//  MAIN PROGRAM 
int main() {
    Role r;
    cout << "Enter Role ID: ";
    cin >> r.role_id;
    cout << "Enter Role Title: ";
    cin >> r.role_title;
    

    cout << endl;

    User u;
    cout << "Enter User ID: ";
    cin >> u.user_id;
    cout << "Enter User Name: ";
    cin >> u.user_name;
   

    cout << endl;

    Traffic t;
    cout << "Enter Traffic ID: ";
    cin >> t.traffic_id;
    cout << "Enter Traffic Name: ";
    cin >> t.traffic_name;
    

    cout << endl;

    Routes route;
    cout << "Enter Route ID: ";
    cin >> route.route_id;
    cout << "Enter Route Name: ";
    cin >> route.route_name;
    cout << endl;

    // ==================  OUTPUT =====================
    cout << "======================================" << endl;
    cout << "           DATA  SUMMARY        " << endl;
    cout << "======================================" << endl;

    cout << "Role Information:" << endl;
    cout << "  Role ID       : " << r.role_id << endl;
    cout << "  Role Title    : " << r.role_title << endl;
    cout << "--------------------------------------" << endl;

    cout << "User Information:" << endl;
    cout << "  User ID       : " << u.user_id << endl;
    cout << "  User Name     : " << u.user_name << endl;
    cout << "--------------------------------------" << endl;

    cout << "Traffic Information:" << endl;
    cout << "  Traffic ID    : " << t.traffic_id << endl;
    cout << "  Traffic Name  : " << t.traffic_name << endl;
    cout << "--------------------------------------" << endl;

    cout << "Route Information:" << endl;
    cout << "  Route ID      : " << route.route_id << endl;
    cout << "  Route Name    : " << route.route_name << endl;
    cout << "======================================" << endl;
    cout << "                         " << endl;
    cout << "======================================" << endl;

    return 0;
}
