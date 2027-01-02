# Graphs and Trees

A graph G = (V, E) is a combinatorial structure consisting of a set of vertices V and a set of edges E. Unless otherwise stated, both are assumed to be finite. 
Each edge is associated with two vertices called its end points. IF these two end points have the same relation to the edge, the edge has no natural orientation and is considered undirectional. 
In this case E is a set of unordered pairs of vertices.
If not, we may consider one of the end points as the start vertex and other as the finish vertext, and in this case the edge is considered directed. For directed graphs E is a subset of the cartesian product V x V.

Usually, when we draw a representation of G, the vertices are represented by points and the edges are represented by lines, not necessarily straight.

If the edges are directed, we add an arrowhead to specify its direction. The vertex set and edge set of the graph G are also denoted by V(G) and E(G) respectively.
```
      a
      *----------* d
      | \
      |  \
      |   \
      *    \
     b       * c

              g    
           *-----------------------*j
         /     \                   /
        /        \        *-------/    
       /          \      / i    
      /            \    /     
     /              \ /       
     * -------------*   
     f               h


     G1
```

The Graph G1 is undirected it has V(G1) = {a,b,c,d,e,f,g,h,i,j} and E(G1) = {ab,ac,ad,fg,fh,gh,gj,hi,ji)}
     
