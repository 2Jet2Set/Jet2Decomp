/* JSRF Decompilation: JSRF/Stage/GraphSearch.hpp
GraphSearch: finds a way through a graph of boxes, the nodes, that are linked where they touch.
*/

#ifndef GRAPHSEARCH_HPP
#define GRAPHSEARCH_HPP

#include "../Files/SaveData.hpp" // g_scratchPad
#include <stddef.h>
#include "../../MUSASHI/MMatrix.hpp"

float __fastcall vDistSquared(D3DVECTOR * u, D3DVECTOR * v);

// A way from one node into a neighbour
struct GraphLink {
	int       node;   // 0x00
	D3DVECTOR point;  // 0x04
};

// A box of the graph
struct GraphNode {
	float           min[3];     // 0x00
	float           max[3];     // 0x0C
	D3DVECTOR       center;     // 0x18
	UINT            linkCount;  // 0x24
	GraphLink * links;      // 0x28
};

struct BoxGraph {
	UINT            nodeCount;  // 0x00
	GraphNode * nodes;      // 0x04
	float *         matrix;     // 0x08, from the world's space to the graph's, NULL for none
};

// What the search knows of a node: where it was reached from and at what cost
struct GraphCost {
	int   from;   // 0x00, -1 when not reached, -2 for the start
	float cost;   // 0x04
};

// One step of a route; the steps form a ring
struct RouteStep {
	enum {
		KIND_INSIDE, // a node
		KIND_ACROSS, // a link
		KIND_END = 4
	};

	int             node;   // 0x00, -1 ends the route
	D3DVECTOR *     point;  // 0x04
	int             kind;   // 0x08
	RouteStep * next;   // 0x0C
};

// The lists and the costs stand in g_scratchPad.
struct GraphSearch {
	BoxGraph *     graph;     // 0x00
	int *           lists[2];  // 0x04, nodes to expand and nodes reached, -1 ends a list
	GraphCost * costs;     // 0x0C
	int             current;   // 0x10, the list being expanded
	int             reached;   // 0x14, the list being filled
	int             goal;      // 0x18

	GraphSearch();
	UINT FindContainingBox(float * point);                                     // the node that contains point, or -1
	BOOL RunSearch();                                                  // FALSE when the goal cannot be reached
	void FindRoute(RouteStep * route, int start, int goal);         // the route from start to goal
};

#endif
