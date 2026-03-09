#include<iostream>
#include<vector>
#include<unordered_map>
#include<fstream>
#include<queue>
#include<climits>

using namespace std;

/* ---------------- USERS ---------------- */

unordered_map<string,string> users;
bool loggedIn = false;

/* Load users from file */

void loadUsers()
{
    ifstream file("users.txt");

    string username,password;

    while(file >> username >> password)
        users[username] = password;

    file.close();
}

/* Register */

void registerUser()
{
    string username,password;

    cout<<"Enter username: ";
    cin>>username;

    cout<<"Enter password: ";
    cin>>password;

    if(users.find(username) != users.end())
    {
        cout<<"User already exists\n";
        return;
    }

    users[username] = password;

    ofstream file("users.txt",ios::app);
    file<<username<<" "<<password<<endl;
    file.close();

    cout<<"Registration successful\n";
}

/* Login */

void loginUser()
{
    string username,password;

    cout<<"Enter username: ";
    cin>>username;

    cout<<"Enter password: ";
    cin>>password;

    auto it = users.find(username);

    if(it != users.end() && it->second == password)
    {
        loggedIn = true;
        cout<<"Login successful\n";
    }
    else
        cout<<"Invalid login\n";
}

/* ---------------- PRODUCT BST ---------------- */

struct Product
{
    int id;
    string name;
    double price;
    Product* left;
    Product* right;
};

Product* root = NULL;

Product* insert(Product* root,int id,string name,double price)
{
    if(root == NULL)
        return new Product{id,name,price,NULL,NULL};

    if(price < root->price)
        root->left = insert(root->left,id,name,price);
    else
        root->right = insert(root->right,id,name,price);

    return root;
}

/* Load catalog from file */

void loadCatalog()
{
    ifstream file("catalog.txt");

    int id;
    string name;
    double price;

    while(file >> id >> name >> price)
        root = insert(root,id,name,price);

    file.close();
}

/* Display products */

void displayProducts(Product* root)
{
    if(root==NULL) return;

    displayProducts(root->left);

    cout<<root->id<<" "
        <<root->name<<" "
        <<root->price<<endl;

    displayProducts(root->right);
}

/* Search product */

Product* searchProduct(Product* root,int id)
{
    if(root==NULL)
        return NULL;

    if(root->id == id)
        return root;

    Product* left = searchProduct(root->left,id);

    if(left !=NULL) return left;

    return searchProduct(root->right,id);
}

/* Price filter */

void priceFilter(Product* root,double low,double high)
{
    if(root==NULL) return;

    if(root->price >= low && root->price <= high)
        cout<<root->id<<" "<<root->name<<" "<<root->price<<endl;

    priceFilter(root->left,low,high);
    priceFilter(root->right,low,high);
}

/* ---------------- CART ---------------- */

struct CartItem
{
    int id;
    string name;
    double price;
};

vector<CartItem> cart;

void addToCart()
{
    if(!loggedIn)
    {
        cout<<"Login first\n";
        return;
    }

    int id;
    cout<<"Enter product id: ";
    cin>>id;

    Product* p = searchProduct(root,id);

    if(!p)
    {
        cout<<"Product not found\n";
        return;
    }

    cart.push_back({p->id,p->name,p->price});

    cout<<"Added to cart\n";
}

void viewCart()
{
    double total = 0;

    for(auto c : cart)
    {
        cout<<c.id<<" "<<c.name<<" "<<c.price<<endl;
        total += c.price;
    }

    cout<<"Total: "<<total<<endl;
}

/* ---------------- DELIVERY GRAPH ---------------- */

vector<pair<int,int>> graph[100];

void addRoute()
{
    int u,v,w;

    cout<<"Enter source destination distance: ";
    cin>>u>>v>>w;

    graph[u].push_back({v,w});
    graph[v].push_back({u,w});
}

/* ---------------- DIJKSTRA ---------------- */

void shortestRoute()
{
    int src,dest,n;

    cout<<"Enter warehouse: ";
    cin>>src;

    cout<<"Enter destination: ";
    cin>>dest;

    cout<<"Enter number of locations: ";
    cin>>n;

    vector<int> dist(n,INT_MAX);
    vector<int> parent(n,-1);

    priority_queue<pair<int,int>,
    vector<pair<int,int>>,
    greater<pair<int,int>>> pq;

    dist[src] = 0;
    pq.push({0,src});

    while(!pq.empty())
    {
        int u = pq.top().second;
        pq.pop();

        for(auto edge : graph[u])
        {
            int v=edge.first;
            int w=edge.second;

            if(dist[v] > dist[u] + w)
            {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push({dist[v],v});
            }
        }
    }

    if(dist[dest] == INT_MAX)
    {
        cout<<"No path\n";
        return;
    }

    cout<<"Shortest distance: "<<dist[dest]<<endl;

    vector<int> path;

    for(int v=dest; v!=-1; v=parent[v])
        path.push_back(v);

    cout<<"Path: ";

    for(int i=path.size()-1;i>=0;i--)
        cout<<path[i]<<" ";

    cout<<endl;
}

/* ---------------- MAIN ---------------- */

int main()
{
    loadUsers();
    loadCatalog();

    int choice;

    while(true)
    {
        cout<<"\n===== SMARTCART =====\n";

        cout<<"1 Register\n";
        cout<<"2 Login\n";
        cout<<"3 Show Products\n";
        cout<<"4 Search Product\n";
        cout<<"5 Filter by Price\n";
        cout<<"6 Add to Cart\n";
        cout<<"7 View Cart\n";
        cout<<"8 Add Route\n";
        cout<<"9 Shortest Delivery Path\n";
        cout<<"0 Exit\n";

        cin>>choice;

        switch(choice)
        {
            case 1: registerUser(); break;
            case 2: loginUser(); break;
            case 3: displayProducts(root); break;
            case 4:
            {
                int id;
                cout<<"Enter id: ";
                cin>>id;

                Product* p = searchProduct(root,id);

                if(p)
                    cout<<"Found "<<p->name<<" "<<p->price<<endl;
                else
                    cout<<"Not found\n";
                break;
            }
            case 5:
            {
                double l,h;
                cin>>l>>h;
                priceFilter(root,l,h);
                break;
            }
            case 6: addToCart(); break;
            case 7: viewCart(); break;
            case 8: addRoute(); break;
            case 9: shortestRoute(); break;
            case 0: return 0;
        }
    }
}