// Constants
#include<bits/stdc++.h>
// using namespace std;
#ifndef Maze_h
#define Maze_h


#ifndef TRUE
#define TRUE 1
#endif

#ifndef FALSE
#define FALSE 0
#endif

#define SIZE 16			// Size of one dimention of Map


// Directions
#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

// Shortcut Constants
#define MAPIJ this_maze->map[i][j]
#define MAP this_maze->map
#define FLOODVAL this_node->floodval
#define ROW this_node->row
#define COL this_node->column
#define VISITED this_node->visited
#define LEFT this_node->left
#define RIGHT this_node->right
#define UP this_node->up
#define DOWN this_node->down

// Stack Constants
#define SPI 1			// Stack Pointer Index
#define SSI 0 			// Stack Size Index
#define STACK_OFFSET 2
#define STACKSIZE 80

// Solver Constants - will be used on mouse
#define START_X 15
#define START_Y 0
#define LARGEVAL 301

// Solver Constants - for command line simulation only
#define NEWLINE 13
#define YES 'y'
#define NO 'n'

/* Main template constants */
#define ONECELL 61
#define LEFT_WALL_SENSED 1700
#define FRONT_WALL_SENSED 2200
#define RIGHT_WALL_SENSED 1700
#define LEFT_BASE_SPEED 23000
#define RIGHT_BASE_SPEED 23000
#define P_VAL 7
#define D_VAL 0
#define TURN_LEFT_COUNT 17
#define TURN_RIGHT_COUNT 18
#define ABOUT_FACE_COUNT 39
#define CENTER 2000
#define LEFT_TWO_AWAY 570
#define RIGHT_TWO_AWAY 630


typedef struct Node { 

	/* data fields */
	int floodval;
	int row;
	int column;
	int visited;

	/* pointers to neighbors */
	struct Node * left;
	struct Node * right;
	struct Node * up;
	struct Node * down;
	
} Node;

typedef struct Maze {

	Node * map [SIZE][SIZE];	

} Maze;

typedef struct Stack {

	int properties [STACK_OFFSET];
	Node * the_stack [STACKSIZE];

} Stack;


// Node Functions
Node * new_Node (const int i, const int j);
void delete_Node (Node ** npp);
void flood_fill (Node * this_node, std::stack <Node*>*this_stack, const int reflood_flag);
void flood_fill_unvisited(Node *this_node, std:: stack<Node *> *this_stack, const int reflood_flag);
void set_wall (Node * this_node, const int dir);
void set_value (Node * this_node, const int value);
void set_visited (Node * this_node);
int get_smallest_neighbor_dir (Node * this_node, const int preferred_dir);
int unvisited_neighbour(Node *this_node, const int preferred_dir);

// Floodfill Helper Functions
int get_smallest_neighbor (Node * this_node);
int floodval_check(Node * this_node) ;
void update_floodval (Node * this_node);
void push_open_neighbors (Node * this_node,  std::stack <Node*>*this_stack);


// Maze Functions
Maze * new_Maze ();
void delete_Maze (Maze ** mpp);
void print_map (const Maze * this_maze);


int wallLeft(int curr_dir);

// Stack Functions
Stack * new_Stack();
void delete_Stack (Stack ** spp);
int is_empty_Stack (Stack * this_stack);
void pop (Stack * this_stack, Node ** npp);
void push (Stack * this_stack, Node * this_node);

// Debug On, Off
void set_debug_on ();
void set_debug_off ();
int get_debug_mode ();

#endif