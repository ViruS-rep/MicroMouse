#include <bits/stdc++.h>
#include "Maze2.h"
#include "API.h"
#include "Stack.h"
// #include"Floodfill.h"
int dir = 0;
int dy[4] = {1, 0, -1, 0};
int dx[4] = {0, 1, 0, -1};
int h = 5;
int x = 0, y = 0;

using namespace std;
void log(const string &text)
{
    cout << text << endl;
}
void printCoord(int x, int y)
{
    string s = to_string(x) + "," + to_string(y);
    cout << s << endl;
}
void moveForward(int *x, int *y)
{
    API::moveForward();
    int nx, ny;
    nx = (*x) + dx[dir];
    ny = (*y) + dy[dir];
    (*x) = nx;
    (*y) = ny;
    return;
}
int check_goalReached(int *x, int *y, int *reached)
{
    if ((*x == SIZE / 2 && (*y == SIZE / 2 || *y == SIZE / 2 - 1)) || (*x == SIZE / 2 - 1 && (*y == SIZE / 2 || *y == SIZE / 2 - 1)))
    {
        *reached = 1;
        return 1;
    }
    *reached = 0;
    return 0;
}
void check_start_reached(int *x, int *y, int *found_start)
{

    if (*x == 0 && *y == 0)
    {
        *(found_start) = TRUE;
    }
}
void checkpoint_reached(int *x, int *y, int *found_start)
{

    if (*x == 15 && *y == 0)
    {
        *(found_start) = TRUE;
    }
}
void printfloodval(Maze *maze)
{
    // log("Printing flood value");
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            string s = to_string(maze->map[i][j]->floodval);
            API::setText(j, 15 - i, s);
        }
    }
    // log("printed");
}
void move_dir(Maze *maze, int *x, int *y)
{
    Node *this_node;
    this_node = maze->map[15 - *y][*x];
    int next_dir = get_smallest_neighbor_dir(this_node, dir);
    if (next_dir - dir == 1 || next_dir - dir == -3)
    {
        API::turnRight();
    }
    if (next_dir - dir == 2 || next_dir - dir == -2)
    {
        API::turnRight();
        API::turnRight();
    }
    if (next_dir - dir == 3 || next_dir - dir == -1)
    {
        API::turnLeft();
    }
    dir = next_dir;
    moveForward(x, y);
}
void move_dir_unvisited(Maze *maze, int *x, int *y)
{
    Node *this_node;
    this_node = maze->map[15 - *y][*x];
    int next_dir = unvisited_neighbour(this_node, dir);
    if (next_dir - dir == 1 || next_dir - dir == -3)
    {
        API::turnRight();
    }
    if (next_dir - dir == 2 || next_dir - dir == -2)
    {
        API::turnRight();
        API::turnRight();
    }
    if (next_dir - dir == 3 || next_dir - dir == -1)
    {
        API::turnLeft();
    }
    dir = next_dir;
    moveForward(x, y);
}


void visit_Node(Maze *this_maze, stack<Node *> *this_stack, int x, int y, char flag)
{
    // cout << x << y;
    Node *this_node;
    int northwall, eastwall, southwall, westwall;

    this_node = this_maze->map[15 - y][x];
    northwall = eastwall = southwall = westwall = 0;
    switch (dir)
    {
    case 3:
        if (API::wallFront())
        {
            westwall = 1;
            API::setWall(x, y, 'w');
        }
        if (API::wallLeft())
        {
            southwall = 1;
            API::setWall(x, y, 's');
        }
        if (API::wallRight())
        {
            northwall = 1;
            API::setWall(x, y, 'n');
        }
        break;
    case 0:
        if (API::wallFront())
        {
            northwall = 1;
            API::setWall(x, y, 'n');
        }
        if (API::wallLeft())
        {
            westwall = 1;
            API::setWall(x, y, 'w');
        }
        if (API::wallRight())
        {
            eastwall = 1;
            API::setWall(x, y, 'e');
        }
        break;
    case 1:
        if (API::wallFront())
        {
            eastwall = 1;
            API::setWall(x, y, 'e');
        }
        if (API::wallLeft())
        {
            northwall = 1;
            API::setWall(x, y, 'n');
        }
        if (API::wallRight())
        {
            southwall = 1;
            API::setWall(x, y, 's');
        }
        break;
    case 2:
        if (API::wallFront())
        {
            southwall = 1;
            API::setWall(x, y, 's');
        }
        if (API::wallLeft())
        {
            eastwall = 1;
            API::setWall(x, y, 'e');
        }
        if (API::wallRight())
        {
            westwall = 1;
            API::setWall(x, y, 'w');
        }
        break;
    }
    // log("here1");
    int m_x = this_node->row;
    int m_y = this_node->column;

    // log("here2");
    if (northwall)
    {
        if (this_node->row != 0)
        {
            // log("here3");
            // push(this_stack, MAP[m_x - 1][m_y]);
            this_stack->push(MAP[m_x - 1][m_y]);

            // cout << "Pushed node (" << m_x - 1 << ", " << m_y << ") to stack (North)" << endl;
            set_wall(this_node, NORTH);
        }
    }

    if (eastwall)
    {
        // log("here3");
        if (this_node->column != SIZE - 1)
        {
            // push(this_stack, MAP[m_x][m_y + 1]);
            this_stack->push(MAP[m_x][m_y + 1]);
            // cout << "Pushed node (" << m_x << ", " << m_y + 1 << ") to stack (East)" << endl;
            set_wall(this_node, EAST);
        }
    }

    if (southwall)
    {
        if (this_node->row != SIZE - 1)
        {
            // push(this_stack, MAP[m_x + 1][m_y]);
            this_stack->push(MAP[m_x + 1][m_y]);
            set_wall(this_node, SOUTH);
        }
    }

    if (westwall)
    {
        if (this_node->column != 0)
        {
            // push(this_stack, MAP[m_x][m_y - 1]);
            this_stack->push(MAP[m_x][m_y - 1]);
            set_wall(this_node, WEST);
            // cout << "Pushed node (" << m_x << ", " << m_y - 1 << ") to stack (West)" << endl;
        }
    }

    /* Push this node itself, as it was updated */
    // push(this_stack, this_node);
    this_stack->push(this_node);
    set_visited(this_node);
    // cout << "Pushed current node (" << m_x << ", " << m_y << ") to stack | Stack size: " << this_stack->properties[SPI] << endl;

    while (!this_stack->empty())
    {
        // printf("Popping from stack\n");
        Node *temp_node = this_stack->top();
        this_stack->pop();
        // cout<<"Flood filling node"<< this_node->row<<" "<< this_node->column;
        flood_fill(temp_node, this_stack, flag);
        // cout<<to_string(this_stack->size())<<endl;
    }
    // log("Exiting visit_Node\n");
}
int main(int argc, char *argv[])
{
    log("Running...");
    API::setColor(0, 0, 'G');
    API::setText(0, 0, "abc");
    Maze *my_maze = new_Maze();
    stack<Node *> my_stack;
    // vector<Node *> my_path; /* stack used for flood fill */
    int found_dest = 0; /* flag if goal is reached */
                        /* keeps track of current row, col value mouse is in within maze */
    Node *temp;         /*used for in-between start->goal, goal->start transition */
    int goal_x, goal_y;
    // x = START_X;
    // y = START_Y;
    found_dest = FALSE;
    int found_start = TRUE;
    int exit_solver_loop = 0;
    set_debug_off();
    dir = 0;
    // log("Started");
    int exit_loop = 0;
    while (!exit_loop)
    {
        while (!found_dest)
        {
            // printf("CURRENT LOCATION: %d, %d\n", x, y);
            temp = my_maze->map[y][15 - x];
            printfloodval(my_maze);
            visit_Node(my_maze, &my_stack, x, y, FALSE);
            move_dir(my_maze, &x, &y);

            // printf("NEW LOCATION: %d,%d\n", x, y);
            // print_map(my_maze);
            if (check_goalReached(&x, &y, &found_dest))
            {
                goal_x = x;
                goal_y = y;
                API::setColor(x, y, 'G');
                log("Goal Reached");
            }
        }
        API::turnRight();
        API::turnRight();
        dir = (dir + 2) % 4;
        for (int i = 0; i < SIZE; i++)
            for (int j = 0; j < SIZE; j++)
                my_maze->map[i][j]->floodval = LARGEVAL;

        /* set the start value to zero */
        set_value(my_maze->map[15][0], 0);
        log("Reflooded from start ");
        push_open_neighbors(my_maze->map[15][0], &my_stack);
        while (!my_stack.empty())
        {
            temp = my_stack.top();
            my_stack.pop();
            if (!(temp->row == 15 && temp->column == 0))
                flood_fill(temp, &my_stack, TRUE);
            printfloodval(my_maze);
        }
        found_dest = FALSE;
        while (!found_dest)
        {
            visit_Node(my_maze, &my_stack, x, y, TRUE);
            move_dir_unvisited(my_maze, &x, &y);
            printfloodval(my_maze);
            check_start_reached(&x, &y, &found_dest);
            /* negative coord check ... for errors */
            if (x < 0 || y < 0)
            {
                printf("NEGATIVE COORD: ERROR\n");
                return FALSE;
            }
            // press_enter_to_continue();
        }
        for (int i = 0; i < SIZE; i++)
            for (int j = 0; j < SIZE; j++)
                my_maze->map[i][j]->floodval = LARGEVAL;
        set_value(my_maze->map[15-goal_y][goal_x], 0);

        // /* with start as zero, update everycell's floodval */
        push_open_neighbors(my_maze->map[15-goal_y][goal_x], &my_stack);
        while (!my_stack.empty())
        {
            temp=my_stack.top();
            my_stack.pop();
            flood_fill(temp, &my_stack, FALSE);
        }
        printfloodval(my_maze);
        API::turnRight();
        API::turnRight();
        dir = (dir + 2) % 4;
        found_dest = FALSE;
        while (!found_dest)
        {
            visit_Node(my_maze, &my_stack, x, y, FALSE);
            move_dir(my_maze, &x, &y);
            printfloodval(my_maze);
            check_goalReached(&x, &y, &found_dest);
            /* negative coord check ... for errors */
            if (x < 0 || y < 0)
            {
                printf("NEGATIVE COORD: ERROR\n");
                return FALSE;
            }
            // press_enter_to_continue();
        }
        exit_loop = TRUE;
    }
}