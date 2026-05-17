#include <iostream>
#include <vector>
#include <queue>
#include <ctime>
#include <cstdlib>
#include <omp.h>

using namespace std;

class Graph {

    int V;
    vector<vector<int>> adj;

public:

    Graph(int vertices) {
        V = vertices;
        adj.resize(V);
    }

    /* ---------- Add Edge ---------- */

    void addEdge(int u, int v) {

        adj[u].push_back(v);
        adj[v].push_back(u); // Undirected Graph
    }

    /* ---------- Display Graph ---------- */

    void displayGraph() {

        cout << "\nAdjacency List Representation:\n";

        for (int i = 0; i < V; i++) {

            cout << i << " -> ";

            for (int j = 0; j < adj[i].size(); j++) {
                cout << adj[i][j] << " ";
            }

            cout << endl;
        }
    }

    /* ---------- Sequential BFS ---------- */

    void sequentialBFS(int start) {

        vector<bool> visited(V, false);
        queue<int> q;

        visited[start] = true;
        q.push(start);

        cout << "\nSequential BFS Traversal: ";

        while (!q.empty()) {

            int node = q.front();
            q.pop();

            cout << node << " ";

            for (int i = 0; i < adj[node].size(); i++) {

                int neighbor = adj[node][i];

                if (!visited[neighbor]) {

                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }

        cout << endl;
    }

    /* ---------- Parallel BFS ---------- */

    void parallelBFS(int start) {

        vector<bool> visited(V, false);
        queue<int> q;

        visited[start] = true;
        q.push(start);

        cout << "\nParallel BFS Traversal: ";

        while (!q.empty()) {

            int node;

            #pragma omp critical
            {
                node = q.front();
                q.pop();

                cout << node << " ";
            }

            #pragma omp parallel for
            for (int i = 0; i < adj[node].size(); i++) {

                int neighbor = adj[node][i];

                if (!visited[neighbor]) {

                    #pragma omp critical
                    {
                        if (!visited[neighbor]) {

                            visited[neighbor] = true;
                            q.push(neighbor);
                        }
                    }
                }
            }
        }

        cout << endl;
    }

    /* ---------- Sequential DFS ---------- */

    void sequentialDFSUtil(int node, vector<bool>& visited) {

        visited[node] = true;

        cout << node << " ";

        for (int i = 0; i < adj[node].size(); i++) {

            int neighbor = adj[node][i];

            if (!visited[neighbor]) {

                sequentialDFSUtil(neighbor, visited);
            }
        }
    }

    void sequentialDFS(int start) {

        vector<bool> visited(V, false);

        cout << "\nSequential DFS Traversal: ";

        sequentialDFSUtil(start, visited);

        cout << endl;
    }

    /* ---------- Parallel DFS ---------- */

    void parallelDFSUtil(int node, vector<bool>& visited) {

        visited[node] = true;

        #pragma omp critical
        cout << node << " ";

        #pragma omp parallel for
        for (int i = 0; i < adj[node].size(); i++) {

            int neighbor = adj[node][i];

            if (!visited[neighbor]) {

                parallelDFSUtil(neighbor, visited);
            }
        }
    }

    void parallelDFS(int start) {

        vector<bool> visited(V, false);

        cout << "\nParallel DFS Traversal: ";

        parallelDFSUtil(start, visited);

        cout << endl;
    }
};

/* ---------- Main Function ---------- */

int main() {

    int V, E;

    cout << "=====================================\n";
    cout << " BFS and DFS using OpenMP\n";
    cout << "=====================================\n";

    cout << "\nEnter number of vertices: ";
    cin >> V;

    cout << "Enter number of edges: ";
    cin >> E;

    Graph g(V);

    /* ---------- Random Graph Generation ---------- */

    srand(time(0));

    // Connect every vertex at least once
    for (int i = 0; i < V - 1; i++) {

        g.addEdge(i, i + 1);
    }

    // Add remaining random edges
    for (int i = V - 1; i < E; i++) {

        int u = rand() % V;
        int v = rand() % V;

        if (u != v) {

            g.addEdge(u, v);
        }
    }

    cout << "\nRandom Graph Generated Successfully!\n";

    // Display graph
    g.displayGraph();

    int start;

    cout << "\nEnter starting vertex: ";
    cin >> start;

    double start_time, end_time;

    /* ---------- Sequential BFS ---------- */

    start_time = omp_get_wtime();

    g.sequentialBFS(start);

    end_time = omp_get_wtime();

    cout << "Sequential BFS Execution Time: "
         << end_time - start_time
         << " seconds\n";

    /* ---------- Parallel BFS ---------- */

    start_time = omp_get_wtime();

    g.parallelBFS(start);

    end_time = omp_get_wtime();

    cout << "Parallel BFS Execution Time: "
         << end_time - start_time
         << " seconds\n";

    /* ---------- Sequential DFS ---------- */

    start_time = omp_get_wtime();

    g.sequentialDFS(start);

    end_time = omp_get_wtime();

    cout << "Sequential DFS Execution Time: "
         << end_time - start_time
         << " seconds\n";

    /* ---------- Parallel DFS ---------- */

    start_time = omp_get_wtime();

    g.parallelDFS(start);

    end_time = omp_get_wtime();

    cout << "Parallel DFS Execution Time: "
         << end_time - start_time
         << " seconds\n";

    return 0;
}
//Correct Command in VS Code Terminal

// Run:

// C:\msys64\ucrt64\bin\g++ -fopenmp Hpc1.cpp -o Hpc1.exe

// Then run:

// .\Hpc1.exe
/*
========================================================
  Steps to Install MSYS2 and Run OpenMP Programs
========================================================

Step 1: Download MSYS2
----------------------------------------
Open:
https://www.msys2.org/

Download:
- Windows x86_64 installer


Step 2: Install MSYS2
----------------------------------------
Run installer.

Keep install location as:
C:\msys64

Click:
- Next
- Install
- Finish


Step 3: Open MSYS2 UCRT64
----------------------------------------
From Start Menu open:
MSYS2 UCRT64


Step 4: Update MSYS2
----------------------------------------
Run:

pacman -Syu

Press:
Y

If terminal closes:
- reopen MSYS2 UCRT64

Run again:

pacman -Syu

Repeat until fully updated.


Step 5: Install GCC Compiler
----------------------------------------
Run:

pacman -S mingw-w64-ucrt-x86_64-gcc

Press:
Y

Wait for installation.


Step 6: Check Compiler
----------------------------------------
Run:

g++ --version

You should see:
gcc version 15.x


Step 7: Add MSYS2 to PATH
----------------------------------------
Copy this path:

C:\msys64\ucrt64\bin


Step 8: Open Environment Variables
----------------------------------------
Search in Windows:

Edit the system environment variables

Open it.

Click:
Environment Variables


Step 9: Edit PATH
----------------------------------------
Under:
System Variables

Select:
Path

Click:
- Edit
- New

Paste:

C:\msys64\ucrt64\bin

Click OK everywhere.


Step 10: Restart VS Code / CMD
----------------------------------------
Close all terminals.

Open new CMD or VS Code terminal.


Step 11: Verify Compiler
----------------------------------------
Run:

g++ --version

If you see:
MSYS2 / gcc 15.x

then setup is successful.


Step 12: Compile OpenMP Program
----------------------------------------
Go to folder containing your .cpp file.

Example:

cd C:\OpenMP

Compile:

g++ -fopenmp Hpc1.cpp -o Hpc1.exe


Step 13: Run Program
----------------------------------------
Run:

Hpc1.exe

Now OpenMP programs will work correctly.

========================================================
*/
/*
========================================================
  Configure Dev-C++ for OpenMP using MSYS2
========================================================

Step 1: Install MSYS2
----------------------------------------
Follow MSYS2 installation steps first.

Install location:
C:\msys64


Step 2: Install GCC Compiler
----------------------------------------
Open:
MSYS2 UCRT64

Run:

pacman -S mingw-w64-ucrt-x86_64-gcc

Press:
Y


Step 3: Open Dev-C++
----------------------------------------
Open Dev-C++


Step 4: Open Compiler Options
----------------------------------------
Go to:

Tools -> Compiler Options


Step 5: Enable OpenMP
----------------------------------------
Inside Compiler Options:

Go to:
Settings -> Code Generation

Enable:
Support for GNU OpenMP

OR manually add:

-fopenmp


Step 6: Change Compiler Path
----------------------------------------
Inside Compiler Options:

Go to:
Programs

You will see:
- C Compiler
- C++ Compiler


Step 7: Set C Compiler Path
----------------------------------------
Set:

C:\msys64\ucrt64\bin\gcc.exe


Step 8: Set C++ Compiler Path
----------------------------------------
Set:

C:\msys64\ucrt64\bin\g++.exe


Step 9: Apply Changes
----------------------------------------
Click:
OK

Restart Dev-C++


Step 10: Test OpenMP
----------------------------------------
Run this sample program:

#include <iostream>
#include <omp.h>

using namespace std;

int main() {

    #pragma omp parallel
    {
        cout << "Hello from thread "
             << omp_get_thread_num()
             << endl;
    }

    return 0;
}


Step 11: Expected Output
----------------------------------------
Hello from thread 0
Hello from thread 1
Hello from thread 2
...

If multiple thread messages appear,
then OpenMP is working correctly.


Step 12: Run Your OpenMP Programs
----------------------------------------
Now you can run:
- Parallel Bubble Sort
- Parallel Merge Sort
- Parallel BFS
- Parallel DFS

successfully in Dev-C++.

========================================================
*/