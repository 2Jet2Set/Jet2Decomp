/* JSRF Decompilation: JSRF/Stage/GraphSearch.cpp
GraphSearch: finds a way through a graph of boxes, for the enemies.
*/

#include "GraphSearch.hpp"

// Address: 0x000BFF60
// Status: matching
GraphSearch::GraphSearch() {
	this->graph = NULL;
	this->lists[0] = (int *)&g_scratchPad;
	this->lists[1] = (int *)((BYTE *)&g_scratchPad + 0x100);
	this->costs = (GraphCost *)((BYTE *)&g_scratchPad + 0x200);
}

// Address: 0x000BFF80
// Status: matching
// The index of the box that contains the point, which is given in the world's space; -1 without one.
UINT GraphSearch::FindContainingBox(float * point) {
	if (this->graph == NULL) {
		return -1;
	}
	UINT count = this->graph->nodeCount;
	if (count > 0) {
		GraphNode * node = this->graph->nodes;
		float local[3];
		if (this->graph->matrix != NULL) {
			PushMatrix();
			LoadMatrix(this->graph->matrix);
			TransformVertex(local, point);
			point = local;
			PopMatrix();
		}
		for (UINT i = 0; i < count; i++, node++) {
			if (node->min[0] <= point[0] && point[0] < node->max[0]
				&& node->min[1] <= point[1] && point[1] < node->max[1]
				&& node->min[2] <= point[2] && point[2] < node->max[2]) {
				return i;
			}
		}
	}
	return -1;
}

// Address: 0x000C0050
// Status: matching
// In every round each node of the current list reaches its neighbours; those reached for the first time or on
// a cheaper way are in the next round's list. Once the goal is reached, only cheaper nodes go on.
BOOL GraphSearch::RunSearch() {
	for (;;) {
		UINT count = 0;
		float best = -1.0f;
		int i = 0;
		while (this->lists[this->current][i] >= 0) {
			if (this->lists[this->current][i] != this->goal) {
				GraphNode * from = &this->graph->nodes[this->lists[this->current][i]];
				for (UINT k = 0; k < from->linkCount; k++) {
					float cost = this->costs[this->lists[this->current][i]].cost;
					int to = from->links[k].node;
					if (to != this->costs[this->lists[this->current][i]].from) {
						// the square of each step, so a way of many short steps wins
						float total = vDistSquared(&from->center, &this->graph->nodes[to].center) + cost;
						if (to == this->goal) {
							if (this->costs[this->goal].from == -1) {
								this->costs[this->goal].from = this->lists[this->current][i];
								this->costs[this->goal].cost = total;
								this->lists[this->reached][count] = this->goal;
								count++;
								best = total;
							} else if (total < this->costs[this->goal].cost) {
								this->costs[this->goal].from = this->lists[this->current][i];
								this->costs[this->goal].cost = total;
								best = total;
							}
						} else {
							if (this->costs[to].from == -1 || total < this->costs[to].cost) {
								this->costs[to].from = this->lists[this->current][i];
								this->costs[to].cost = total;
								this->lists[this->reached][count] = to;
								count++;
							}
						}
					}
				}
			} else {
				this->lists[this->reached][count] = this->goal;
				best = this->costs[this->goal].cost;
				count++;
			}
			i++;
			if (count >= 0x3E) break;
		}
		this->lists[this->reached][count] = -1;
		if (best >= 0.0f) {
			int kept = 0;
			int j = 0;
			while (this->lists[this->reached][j] >= 0) {
				if (this->lists[this->reached][j] == this->goal) {
					this->lists[this->current][kept] = this->lists[this->reached][j];
					kept++;
				} else if (this->costs[this->lists[this->reached][j]].cost < best) {
					this->lists[this->current][kept] = this->lists[this->reached][j];
					kept++;
				}
				j++;
			}
			this->lists[this->current][kept] = -1;
		} else {
			this->current = this->reached;
			this->reached = 1 - this->reached;
		}
		if (this->lists[this->reached][0] == this->goal) {
			break;
		}
		if (this->lists[this->reached][0] < 0) {
			return 0;
		}
	}
	return 1;
}

// Address: 0x000C02D0
// Status: matching
// Writes the route from start to goal into the ring of steps: the centre of each node and the link into the
// next, as far as the ring goes. Without a route it has the start only.
void GraphSearch::FindRoute(RouteStep * route, int start, int goal) {
	for (int i = 0; i < (int)this->graph->nodeCount; i++) {
		this->costs[i].from = -1;
		this->costs[i].cost = 0.0f;
	}
	this->costs[start].from = -2;
	this->current = 0;
	this->reached = 1 - this->current;
	this->goal = goal;
	UINT count = 0;
	this->lists[this->current][count] = start;
	count++;
	this->lists[this->current][count] = -1;
	this->lists[this->reached][0] = -1;
	if (this->RunSearch()) {
		int * path = (int *)(this->costs + this->graph->nodeCount);
		int n = 0;
		for (int node = goal; node != start; node = this->costs[node].from) {
			path[n] = node;
			n++;
		}
		path[n] = start;
		RouteStep * step = route;
		while (n > 0) {
			step->node = path[n];
			step->point = &this->graph->nodes[path[n]].center;
			step->kind = RouteStep::KIND_INSIDE;
			step->node = path[n - 1];
			GraphLink * link = this->graph->nodes[path[n - 1]].links;
			while (path[n] != link->node) {
				link++;
			}
			step->point = &link->point;
			RouteStep * next = step->next;
			step->kind = RouteStep::KIND_ACROSS;
			if (next == route) {
				step->node = -1;
				step->point = NULL;
				step->kind = RouteStep::KIND_END;
				step = step->next;
				break;
			}
			n--;
			step = next;
		}
		if (step != route) {
			if (step->next != route) {
				step->node = goal;
				step->point = &this->graph->nodes[goal].center;
				step->kind = RouteStep::KIND_INSIDE;
				step = step->next;
				step->node = -1;
				step->point = NULL;
				step->kind = RouteStep::KIND_END;
			} else {
				step = step->next;
				step->node = -1;
				step->point = NULL;
				step->kind = RouteStep::KIND_END;
			}
		}
	} else {
		route->node = start;
		route->point = &this->graph->nodes[start].center;
		route->kind = RouteStep::KIND_INSIDE;
		RouteStep * end = route->next;
		end->node = -1;
		end->point = NULL;
		end->kind = RouteStep::KIND_END;
	}
}
