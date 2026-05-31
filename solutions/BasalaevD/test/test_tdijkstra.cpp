#include "tdijkstra.h"
#include <gtest.h>

TEST(TDijkstra, SimpleGraph) {
    Graph graph(5);
    graph[0] = {{1,4}, {2,2}};
    graph[1] = {{2,1}, {3,5}};
    graph[2] = {{3,8}, {4,10}};
    graph[3] = {{4,2}};
    graph[4] = {};
    
    TDijkstra d(graph);
    d.compute(0);
    
    EXPECT_EQ(d.getDistance(0), 0);
    EXPECT_EQ(d.getDistance(1), 4);
    EXPECT_EQ(d.getDistance(2), 2);
    EXPECT_EQ(d.getDistance(3), 9);  
    EXPECT_EQ(d.getDistance(4), 11);  
    
    EXPECT_TRUE(d.isReachable(0));
    EXPECT_TRUE(d.isReachable(4));
}

TEST(TDijkstra, UnreachableVertex) {
    Graph graph(3);
    graph[0] = {{1, 1}};
    graph[1] = {};
    graph[2] = {};
    
    TDijkstra d(graph);
    d.compute(0);
    
    EXPECT_EQ(d.getDistance(2), -1);
    EXPECT_FALSE(d.isReachable(2));
}

TEST(TDijkstra, Path) {
    Graph graph(4);
    graph[0] = {{1,1}, {2,4}};
    graph[1] = {{2,2}, {3,5}};
    graph[2] = {{3,1}};
    graph[3] = {};
    
    TDijkstra d(graph);
    d.compute(0);
    
    std::vector<int> path = d.getPath(3);
    ASSERT_EQ(path.size(), 4);
    EXPECT_EQ(path[0], 0);
    EXPECT_EQ(path[1], 1);
    EXPECT_EQ(path[2], 2);
    EXPECT_EQ(path[3], 3);
}

TEST(TDijkstra, EmptyPathUnreachable) {
    Graph graph(2);
    graph[0] = {};
    graph[1] = {};
    
    TDijkstra d(graph);
    d.compute(0);
    
    EXPECT_TRUE(d.getPath(1).empty());
}

TEST(TDijkstra, GetDistanceInvalidVertex) {
    Graph graph(2);
    graph[0] = {};
    graph[1] = {};
    
    TDijkstra d(graph);
    d.compute(0);
    
    EXPECT_EQ(d.getDistance(-1), -1);
    EXPECT_EQ(d.getDistance(2), -1);
}

TEST(TDijkstra, GetAllDistances) {
    Graph graph(3);
    graph[0] = {{1,2}};
    graph[1] = {{2,3}};
    graph[2] = {};
    
    TDijkstra d(graph);
    d.compute(0);
    
    const auto& distances = d.getAllDistances();
    ASSERT_EQ(distances.size(), 3);
    EXPECT_EQ(distances[0], 0);
    EXPECT_EQ(distances[1], 2);
    EXPECT_EQ(distances[2], 5);
}

TEST(TDijkstra, RerunFromDifferentStart) {
    Graph graph(3);
    graph[0] = {{1,5}};
    graph[1] = {{2,1}};
    graph[2] = {};
    
    TDijkstra d(graph);
    d.compute(0);
    EXPECT_EQ(d.getDistance(2), 6);
    
    d.compute(1);
    EXPECT_EQ(d.getDistance(2), 1);
    EXPECT_EQ(d.getDistance(0), -1);
}