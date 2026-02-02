#include <string>
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>
using namespace std;

//Declaration of node class
class node{
    private:
    string directName;
    string path;
    node* child;
    node* sibling;

    public:
    //Constructor
    node(string thisName, string thisPath);
    //Adds the given pointer to the node as a child or its child sibling
    void addChild(node newChild);
    //Adds the given pointer to the node as a sibling or its sibling's sibling
    void addSibling(node newSibling);
    //Returns the Directory Name
    string getDirectName();
    //Returns the path leading to this node
    string getPath();
    //Returns  the pointer to the node's child
    node* getChild();
    //Returns the pointer to the node's sibling
    node* getSibling();
    //Locates the first instance of a matching node
    node* findPath(string path);
    //Finds all possible instances where this path may be
    vector<node*> findInstances(string path);
};


//Builds the tree
node* createDirectory(){
    //Handles the file
    fstream directFile("LinuxDir.txt");
    if (!directFile.is_open()){
        cout << "LinuxDir.txt cannot be opened. Please check that the file exist.";
        exit(404);
    }


    string line;
    
    int lineNumber = 1;//Debugging variable

    //Special Case to  build the root or head
    getline(directFile, line);
    stringstream file(line);
    string fileName;
    getline(file, fileName, '/');
    getline(file, fileName, '/');
    node* head = new node(fileName, "");
    vector<string> path;
    path.push_back(fileName);

    //Set-up for the path for finding where we are adding to and the path in the actual node
    string fullPath;
    node* pathLocation = head;

    //Driver to actually build the tree
    while(getline(directFile, line)){
        //Replace colons with slashes so they act as delimiters and be ignored and not added to the vector
        for(int i = 0; i < line.length(); i++){
            if(line[i] == ':'){
                line[i] = '/';
            }
        }

        stringstream file(line); //Object to seperate into vector
        string token; //Current individual token
        vector<string> tokenLine; //Entire line (minus the "/")
        ++lineNumber;

        //Handles every token in a line
        while(getline(file, token, '/')){
            //just skips if it is an empty line
            if (token == ""){
                continue;
            }
            //Everything other token is a file/directory so add it
            else{
                tokenLine.push_back(token);
            }
        }
        //If its a directory/file and not a path, tokenLine should be 1, so this adds the nodes
        //Found a new node to be added, add the node to the current path
        if(tokenLine.size() == 1){
            pathLocation->addChild(node(tokenLine.at(0), fullPath));
        }
        //This is a new path
        //locate the path
        else if(tokenLine.size() > 1){
            node* currentNode = head;
            fullPath = "";
            //Navigate through all tokens to find the path
            //Goes to the first path (home), then piggybacks off that search to continue searching farther down until it finds the next directory in the path
            for(int i = 0; i < tokenLine.size(); i++){
                
                fullPath += "/" + tokenLine.at(i); //Put into the path variable in the new nodes
                
                //Finds the next node in the path
                currentNode = currentNode->findPath(tokenLine.at(i));
                //Error Handling
                if (currentNode == nullptr){
                    cout << "Tree Construction Error at line: " << lineNumber << endl;
                    cout << "Looking for: " << tokenLine.at(i) << endl;
                    exit(100);
                }
            }
            //Sets the path
            pathLocation = currentNode;
        }
    }

    return head;
}

//Part that actually searches the tree
//Takes in the full tree
vector<node*> searchDirectory(node* tree, string args){
    //Seperates the argument into tokens
    stringstream argument(args);
    string token;
    vector<string> path; //Path is erased as we find the path
    while(getline(argument, token, '/')){
        if (token == ""){
            continue;
        }
        else{
            path.push_back(token);
        }
    }


    string directory = path.at(0); //What node we are looking for rn
    vector<node*> foundDirectory = tree->findInstances(directory); //Holds all possible instances matching the search until narrowed down

    //There were initial results, keep looking
    if(foundDirectory.size() != 0){
        path.erase(path.begin());
    }
    //Nothing was found with that path
    else{
        cout << "Cannot find any directories matching that" << endl;
        exit(200);
    }

    //Continues until we have checked all path items against all initially found directories
    while (path.size() > 0){
        //Navigates found directory to narrow down
        for(int j = foundDirectory.size() - 1; j > -1; --j){

            node* child = foundDirectory.at(j)->getChild();

            //Just navigates the child of the initial node and checks its siblings
            while (child != nullptr){
                if ((*child).getDirectName() == path.at(0)){
                    foundDirectory.at(j) = child;
                    break;
                }
                else{
                    child = (*child).getSibling();
                }
            }
            //Removes false entries
            if (child == nullptr){
                foundDirectory.erase(foundDirectory.begin() + j);
            }
            else{

            }
        }

        //Can't find any matching directories
        if(foundDirectory.size() == 0){
            cout << "Cannot find any directories matching that" << endl;
            exit(201);
        }
        //Moves to the next section of the path
        else{
            path.erase(path.begin());
        }
    }
    return foundDirectory;
}

//This prints out a given directory and its children, can also print siblings and their children if triggered
//When called from main, printSiblings shou;d be false so that it doesn't print adjacent direcotries
//We toggle it on to recurse and also print all the siblings and their children if it is below what we initially told it to print
void printResults(node* directory, int tabs, bool printSiblings){
    cout << string(tabs, '\t') << directory->getDirectName() << endl;
    node* child = directory->getChild();
    node* sibling = directory->getSibling();
    //If there is a child
    if (child != nullptr){
        printResults(child, tabs + 1, true);
        //It also has a siibling
        //Requires toggle to run
        if (sibling != nullptr && printSiblings){
            printResults(sibling, tabs, true);
        }
        //It does not have a sibling, end of branch
        else{
            return;
        }
        
    }
    //If No child, but there is a sibling
    //Requires toggle to run
    else if (sibling != nullptr && printSiblings){
        printResults(sibling, tabs, true);
    }
    //If end of branch
    else{
        return;
    }
    return;
}

int main(int argc, char* argv[]){
    //Handles Arguments
    string args;
    if (argc == 1){
        cout << "Insuficcient Arguments" << endl;
        exit(101);
    }
    else{
        args = argv[1];
    }

    //Drives the program
    node* tree = createDirectory();
    vector<node*> searchResults = searchDirectory(tree, args);
    for(int i = 0; i < searchResults.size(); ++i){
        cout << searchResults.at(i)->getPath() << endl;
        printResults(searchResults.at(i), 0, false);
    }
}


//Definition of Node class
node::node(string thisName, string thisPath){
    child = nullptr;
    sibling = nullptr;
    directName = thisName;
    //Has to add its own name to its path
    path += thisPath + "/" + directName + "/";
};

void node::addChild(node newChild){
    //If its empty, we can just add a child
    if (child == nullptr){
        child = new node(newChild);
    }
    else{
        //Now we call .addSibling instead of .addChild because we are now on the child level, so it is now a sibling
        (*child).addSibling(newChild);
    }
    return;
};

void node::addSibling(node newSibling){
    //If its empty, we can just add a sibling
    if (sibling == nullptr){
        sibling = new node(newSibling);
    }
    else{
        //If not we add it to its sibling
        (*sibling).addSibling(newSibling);
    }
    return;
}

string node::getDirectName(){
    return directName;
};

string node::getPath(){
    return path;
}

node* node::getChild(){
    return child;
};

node* node::getSibling(){
    return sibling;
};

node* node::findPath(string path){
    //Checks if we've arrived at the node
    if (path == directName){
        return this;
    }
    //Check children first if we need to continue
    if (child != nullptr){
        node* nodeLocation = (*child).findPath(path);
        if (nodeLocation != nullptr){
            return nodeLocation;
        }
    }
    //Then check siblings second if we can't find the node in children
    if (sibling != nullptr){
        return (*sibling).findPath(path);
    }
    //Not found in this branch
    return nullptr;
}

//Nearly identical to findPath, but checks for all instances of the path, not just the first
vector<node*> node::findInstances(string path){
    vector<node*> results;
    //Checks if we've arrived at the node
    if (path == directName){
        results.push_back(this);
    }
    //Check children first
    if (child != nullptr){
        vector<node*> nodeLocations = (*child).findInstances(path);
        if (nodeLocations.size() != 0){
            for(int i = 0; i < nodeLocations.size(); ++i){
                results.push_back(nodeLocations.at(i));
            }
        }
    }
    //Then check siblings second
    if (sibling != nullptr){
        vector<node*> nodeLocations = (*sibling).findInstances(path);
        if (nodeLocations.size() != 0){
            for(int i = 0; i < nodeLocations.size(); ++i){
                results.push_back(nodeLocations.at(i));
            }
        }
    }
    //Not found in this branch
    return results;
}