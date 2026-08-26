# Computer-assisted graph theory: a survey

JORIK JOOKEN $ ^{*}\dagger $

## Abstract

Computers and algorithms play an ever-increasing role in obtaining new results in graph theory. In this survey, we present a broad range of techniques used in computer-assisted graph theory, including the exhaustive generation of all pairwise non-isomorphic graphs within a given class, the use of searchable databases containing graphs and invariants as well as other established and emerging algorithmic paradigms. We cover approaches based on mixed integer linear programming, semidefinite programming, dynamic programming, SAT solving, metaheuristics and machine learning. The techniques are illustrated with numerous detailed results covering several important subareas of graph theory such as extremal graph theory, graph coloring, structural graph theory, spectral graph theory, regular graphs, topological graph theory, special sets in graphs, algebraic graph theory and chemical graph theory. We also present some smaller new results that demonstrate how readily a computer-assisted graph theory approach can be applied once the appropriate tools have been developed.

Keywords: Computer-assisted graph theory, computer proof, graph generation, algorithms, optimization, high-performance computing

## 1 Introduction

Computer-assisted graph theory is concerned with the development, implementation and execution of algorithms in order to gain insights into a problem in graph theory. These insights can take many forms in accordance with the many different use cases of computer-assisted graph theory. Typically, the main focus in the literature is on the graph-theoretical results rather than the algorithms even though the algorithms are often a very important ingredient to arrive at these results. As a consequence, the description of the graph-theoretical results is often much more detailed than the description of the algorithms. In some cases even only the graph-theoretical results are described without mentioning the use of an algorithm at all, since the output of the algorithm was part of the inspiration gathering process and this is often not explicitly written down in a paper. An example of this is finding a counterexample to a conjecture by means of a computer-assisted approach and subsequently providing a purely mathematical proof (without the need for a computer) that this is indeed a valid counterexample. The clear disadvantage of this practice is that it prevents other researchers from learning and following a similar computer-assisted approach for related problems and therefore slows down the potential progress that can be made. In this survey, we attempt to address this problem by

giving an overview of several existing techniques in the broad domain of computer-assisted graph theory as well as their use cases. Throughout this survey, we will also give several references to publicly available software libraries that are very useful for researchers wishing to engage in this domain themselves and we will give plenty of detailed examples to illustrate the use cases.

The use of computers in graph theory has a rich and evolving history. The birth of the domain of computer-assisted graph theory coincides with Appel and Haken's proof of the Four Color Theorem [11, 13], stating that the regions of any planar map (equivalently, the faces of any planar graph) can be colored with at most four colors so that no two adjacent regions share the same color. This was the first major result obtained with the help of a computer-assisted graph theory approach by reducing the problem to one where thousands of configurations have to be checked. However, this result was not without controversy for several reasons. At the time, the computer-assisted nature of the proof made people wonder about the question of what constitutes a proof. Moreover, several researchers pointed out some sources of errors (some of them being more severe than others). As a response to this, Appel and Haken later addressed and corrected the errors in a book [12] containing a 400-page supplement that aids the reader in checking the necessary cases. Since then, Robertson, Sanders, Seymour and Thomas [215] presented a new computer-assisted proof that is shorter and also leads to a quadratic time algorithm for producing the sought coloring (instead of the quartic time algorithm derived from Appel and Haken's proof). This convinced nearly the entire community of the validity of the proof. In 2007, any remaining doubts were dispelled by a formally verifiable computer-assisted proof using the proof assistant Rocq [116] (previously known as Coq). However, to this day there is still no classical mathematical human-made proof of the Four Color Theorem. Over the years, computer-assisted graph theory has developed into a mature research domain that led to several new exciting results that will be discussed later.

In this survey, we exclusively deal with simple undirected graphs, i.e., ordered pairs  $ (V, E) $ where  $ V $ is a set representing the vertices and  $ E \subseteq \{\{u, v\} \mid u, v \in V $ and  $ u \neq v\} $ is a set representing the edges (unordered pairs of distinct vertices). Henceforth, we will simply refer to these as graphs. We stress that many ideas appearing in computer-assisted graph theory are also applicable to other combinatorial objects (with which one can often naturally associate a graph) such as digraphs, multigraphs, hypergraphs, matroids, combinatorial designs and objects stemming from algebra and finite geometry (see [53, 154, 169, 173, 178, 198] for examples of computer-assisted methods playing an important role for other combinatorial objects). Throughout this survey we use standard graph theory terminology. We refer the reader to [75] for any terminology not defined in the current survey.

The rest of this survey is structured as follows: In Section 2 we discuss algorithms that can be used to generate all graphs satisfying given constraints. We focus on datasets of graphs (graph censuses) that were generated using such algorithms and discuss techniques that are used to avoid generating isomorphic copies. In Section 3 we present several publicly available databases containing graphs and various invariants. Such databases can be used to search for specific graphs that one is interested in. In Section 4 we discuss other algorithmic paradigms that are used in a computer-assisted graph theory context, namely mixed integer linear programming, semidefinite programming, dynamic programming, SAT-based approaches, metaheuristics and approaches based on machine learning. Finally, in Section 5, we close this survey by presenting some new results that can be obtained by elementary means using a computer-assisted graph theory approach.

## 2 Graph generation

For many problems in graph theory, it is useful to generate certain graph classes. Often, one is not interested in all of these graphs, but rather in a subset of these graphs that satisfy a given property. Therefore, these graph generators can often be reused if the graph class is a widely studied one, whereas the algorithm for checking the property might have to be implemented from scratch (depending on whether software for checking this property is already publicly available or not). Most algorithms for generating graphs expect at least one parameter as input, namely the order n of the graphs to be generated, and output a list of all pairwise non-isomorphic graphs of order n in the graph class that the algorithm intends to generate.

There are plenty of reasons why one could be interested in generating these graphs. For example, it is useful to find counterexamples to conjectures of the form ‘Every graph satisfying property  $ P_1 $ also satisfies property  $ P_2 $’. There are several different approaches that one could take to find counterexamples to such a conjecture, each one having its own strengths and weaknesses. For instance, one could generate all graphs and check which ones satisfy  $ P_1 $, but do not satisfy  $ P_2 $, or one could generate all graphs satisfying  $ P_1 $ and check which ones do not satisfy  $ P_2 $, or maybe one could even directly generate all graphs satisfying  $ P_1 $, but not satisfying  $ P_2 $. Although these subtleties seem to be details, they have a big impact on the graph generation algorithms that should be developed and their speed.

Apart from generating counterexamples, graph generation is also often useful to find suitable gadgets, i.e., graphs that will be used as part of a larger construction. Clearly, if the gadget is not too large, finding a gadget might be much easier than finding the larger construction for a generation algorithm (as we will see later, for many classes of graphs the number of pairwise non-isomorphic graphs of order n quickly increases for increasing n).

Graph generation is also useful for problems where one is interested in finding the smallest order $n$ of a graph that satisfies a certain property $P_1$. If the algorithm is an exhaustive algorithm (and hence generates all graphs of a given order satisfying $P_1$), checking every graph with order at most $n'$ and not finding any suitable graph leads to the lower bound $n' < n$. On the other hand, if the algorithm finds a suitable graph satisfying $P_1$, this clearly provides an upper bound for $n$. The latter situation where one is looking for upper bounds for $n$ often occurs when generating all graphs that satisfy $P_1$ is difficult, but generating all graphs that satisfy $P_1$ and also another property $P_2$ is easier. For example, it is often useful to encode some symmetry properties of the graphs using $P_2$, see for example [49].

In some cases, graph generation algorithms can also be used to prove that there are only finitely many graphs satisfying a certain property. This is achieved by implementing a recursive graph generation algorithm that employs certain pruning rules. The algorithm could recurse indefinitely without terminating, but in case these pruning rules are powerful enough the algorithm could terminate and this serves as a proof that there are only finitely many graphs satisfying a certain property.

Graph generation often also complements classical proofs by being able to rule out certain small graphs. These small graphs are often cumbersome to handle manually and this leads to large case distinctions. Handling them with a computer-assisted approach on the other hand leads to proofs that are easier to follow. A nice example of this can be found in [141].

In this section, we first give an overview of several publicly available algorithms for generating certain graph classes and give references to several downloadable lists of graphs (graph censuses). Graphs are ubiquitous and appear in a lot of contexts such as social networks, collaboration networks, road maps, biomedical datasets, web graphs and neural networks (see for example [217]).

However, in the current paper we limit ourselves to graph classes that have received considerable attention from a graph-theoretical point of view (based on for example their structure, properties and algorithmic tractability results) rather than from the point of view of network science [17]. Moreover, we remark that most of the graph generators that we discuss are exhaustive. In other words, they are capable of generating all graphs within a certain class (sometimes satisfying additional properties that the user can specify). Therefore, algorithms that focus on random generation of graphs are also out of scope (we refer the interested reader to [117] for more information about this interesting topic). Finally, we close this section by discussing some of the underlying principles of these graph generators and by discussing further considerations.

### 2.1 Generation algorithms and graph censuses

The nauty package [176] is a software package containing several useful programs for researchers in computer-assisted graph theory (this package is regularly updated and we refer the interested reader to [175] for a detailed description of the latest version). It also contains several well-known graph generators that we will now discuss.

The  $ geng $ generator allows one to generate all pairwise non-isomorphic graphs on  $ n $ vertices. Therefore, this graph generator is the most general one and applicable to almost any problem that involves the generation of graphs. However, as shown in Table 1 the number of pairwise non-isomorphic graphs on  $ n $ vertices grows very quickly as the order  $ n $ increases (see also [194]) and therefore in many cases it is useful to have additional constraints (and specialized graph generators) that allow one to effectively generate larger graphs satisfying these constraints.



<table border=1 style='margin: auto; word-wrap: break-word;'><tr><td style='text-align: center; word-wrap: break-word;'>n</td><td style='text-align: center; word-wrap: break-word;'>Number of pairwise non-isomorphic graphs on n vertices</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>1</td><td style='text-align: center; word-wrap: break-word;'>1</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>2</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>3</td><td style='text-align: center; word-wrap: break-word;'>4</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>4</td><td style='text-align: center; word-wrap: break-word;'>11</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>5</td><td style='text-align: center; word-wrap: break-word;'>34</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>6</td><td style='text-align: center; word-wrap: break-word;'>156</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>7</td><td style='text-align: center; word-wrap: break-word;'>1044</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>8</td><td style='text-align: center; word-wrap: break-word;'>12 346</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>9</td><td style='text-align: center; word-wrap: break-word;'>274 668</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>10</td><td style='text-align: center; word-wrap: break-word;'>12 005 168</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>11</td><td style='text-align: center; word-wrap: break-word;'>1 018 997 864</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>12</td><td style='text-align: center; word-wrap: break-word;'>165 091 172 592</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>13</td><td style='text-align: center; word-wrap: break-word;'>50 502 031 367 952</td></tr></table>

<div style="text-align: center;"><div style="text-align: center;">Table 1: The number of pairwise non-isomorphic graphs on n vertices.</div> </div>


The  $  \text{geng}  $ algorithm allows one to specify further constraints on the number of edges and the minimum and maximum degree of the vertices in the graph. It also allows one to only generate (bi-)connected graphs, chordal graphs [25], split graphs [182], perfect graphs [54, 161], bipartite graphs and  $  H  $-free graphs for every  $  H \in \{C_3, C_4, C_5, K_4, K_{1,3}\}  $ (see Fig. 1). Here, we say that a graph  $  G  $ is  $  H  $-free if  $  G  $ does not have an induced subgraph that is isomorphic to  $  H  $.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//0e0c8aaa-a8ae-4f89-9a83-5abd9007d600/markdown_0/imgs/img_in_image_box_177_113_1045_274.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A01Z%2F-1%2F%2Faae5a58b1092d2831bdf700202fdd1acee299f7cc9d97b65649f0e7ad787f48e" alt="Image" width="70%" /></div>


<div style="text-align: center;"><div style="text-align: center;"> $ C_{5} $,  $ K_{4} $ and  $ K_{1,3} $ (the last one is also known as the claw graph).</div> </div>


Other graph generators in the nauty package include gentreeg (for generating all trees on n vertices, where bounds for the diameter and an upper bound for the maximum degree can also be specified), genktreeg (for generating all k-trees on n vertices, i.e., the maximal graphs with treewidth k [190]), genquarticg (for generating 4-regular graphs) and genspecialg (for generating a large number of special graphs that are easy to generate due to their structural description, such as generalized Petersen graphs or flower snarks [134]).

Another graph class that attracted a lot of attention in the literature is the class of planar graphs [192] (i.e., graphs that can be embedded in the plane without crossing edges). An example of an interesting open conjecture for planar graphs is the Matheson-Tarjan conjecture [167] stating that every planar triangulation $G$ (i.e., maximal planar graph) of sufficiently large order $n$ has a dominating set (i.e., a vertex set $D \subseteq V(G)$ such that every vertex in $V(G)\backslash D$ has a neighbor in $D$) of size at most $n/4$. The most well-known graph generator for generating planar graphs is plantri [42, 43, 44, 234]. Apart from planar graphs, this generator also allows one to generate many important subclasses thereof such as planar triangulations and planar quadrangulations (where every face has size 3 or 4, respectively), planar bipartite graphs, triangulations of a disk, planar cubic and quartic graphs and Apollonian triangulations (i.e., the planar 3-trees). Moreover, plantri also allows one to specify further constraints on the vertex-connectivity, edge-connectivity, minimum degree and girth (the precise constraints depend on the subclass). Another important subclass worth mentioning is the class of fullerenes [152], i.e., planar cubic graphs in which all faces have size 5 or 6. These graphs are important in chemistry as they model the atom-bond structure of chemical fullerenes (carbon allotropes) for the discovery of which Kroto, Curl, and Smalley received the Nobel Prize in Chemistry in 1996. These graphs can be efficiently generated using the graph generators fullgen [35] and buckygen [39, 106]. Table 2 shows the number of pairwise non-isomorphic graphs on $n$ vertices for several subclasses of planar graphs (see also [195, 196, 197]) and supports our earlier claim that specialized generators are often desirable.

A Hamiltonian cycle in a graph is a cycle that contains every vertex of the graph precisely once. A k-regular graph is a graph in which every vertex has k neighbors. A longstanding conjecture by Sheehan states that every 4-regular graph containing a Hamiltonian cycle contains at least one more Hamiltonian cycle distinct from the first one [221]. This is one of the many examples of conjectures and reasons making it interesting to generate regular graphs. These graphs can be effectively generated using genreg [181]. Moreover, genreg also allows one to specify a lower bound on the girth of the graphs to be generated.

Among the regular graphs, the 3-regular graphs (further referred to as cubic graphs) received the most attention in the literature. Several of the most studied conjectures in graph theory such as the Petersen Coloring Conjecture [135], the 5-Flow Conjecture [233], the Berge-Fulkerson Conjecture [95], the Fan-Raspaud Conjecture [91] and the Cycle Double Cover Conjecture [219, 227] are either directly stated for cubic graphs or it is known that a smallest counterexample



<table border=1 style='margin: auto; word-wrap: break-word;'><tr><td style='text-align: center; word-wrap: break-word;'>n</td><td style='text-align: center; word-wrap: break-word;'>Number of pairwise non-isomorphic 3-connected planar graphs on n vertices</td><td style='text-align: center; word-wrap: break-word;'>Number of pairwise non-isomorphic 3-connected planar triangulations on n vertices</td><td style='text-align: center; word-wrap: break-word;'>Number of pairwise non-isomorphic 3-connected planar quadrangulations on n vertices</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>4</td><td style='text-align: center; word-wrap: break-word;'>1</td><td style='text-align: center; word-wrap: break-word;'>1</td><td style='text-align: center; word-wrap: break-word;'>0</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>5</td><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>1</td><td style='text-align: center; word-wrap: break-word;'>0</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>6</td><td style='text-align: center; word-wrap: break-word;'>7</td><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>0</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>7</td><td style='text-align: center; word-wrap: break-word;'>34</td><td style='text-align: center; word-wrap: break-word;'>5</td><td style='text-align: center; word-wrap: break-word;'>0</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>8</td><td style='text-align: center; word-wrap: break-word;'>257</td><td style='text-align: center; word-wrap: break-word;'>14</td><td style='text-align: center; word-wrap: break-word;'>1</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>9</td><td style='text-align: center; word-wrap: break-word;'>2606</td><td style='text-align: center; word-wrap: break-word;'>50</td><td style='text-align: center; word-wrap: break-word;'>0</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>10</td><td style='text-align: center; word-wrap: break-word;'>32 300</td><td style='text-align: center; word-wrap: break-word;'>233</td><td style='text-align: center; word-wrap: break-word;'>1</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>11</td><td style='text-align: center; word-wrap: break-word;'>440 564</td><td style='text-align: center; word-wrap: break-word;'>1249</td><td style='text-align: center; word-wrap: break-word;'>1</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>12</td><td style='text-align: center; word-wrap: break-word;'>6 384 634</td><td style='text-align: center; word-wrap: break-word;'>7595</td><td style='text-align: center; word-wrap: break-word;'>3</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>13</td><td style='text-align: center; word-wrap: break-word;'>96 262 938</td><td style='text-align: center; word-wrap: break-word;'>49 566</td><td style='text-align: center; word-wrap: break-word;'>3</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>14</td><td style='text-align: center; word-wrap: break-word;'>1 496 225 352</td><td style='text-align: center; word-wrap: break-word;'>339 722</td><td style='text-align: center; word-wrap: break-word;'>11</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>15</td><td style='text-align: center; word-wrap: break-word;'>23 833 988 129</td><td style='text-align: center; word-wrap: break-word;'>2 406 841</td><td style='text-align: center; word-wrap: break-word;'>18</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>16</td><td style='text-align: center; word-wrap: break-word;'>387 591 510 244</td><td style='text-align: center; word-wrap: break-word;'>17 490 241</td><td style='text-align: center; word-wrap: break-word;'>58</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>17</td><td style='text-align: center; word-wrap: break-word;'>6 415 851 530 241</td><td style='text-align: center; word-wrap: break-word;'>129 664 753</td><td style='text-align: center; word-wrap: break-word;'>139</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>18</td><td style='text-align: center; word-wrap: break-word;'>107 854 282 197 058</td><td style='text-align: center; word-wrap: break-word;'>977 526 957</td><td style='text-align: center; word-wrap: break-word;'>451</td></tr></table>

<div style="text-align: center;"><div style="text-align: center;">Table 2: The number of pairwise non-isomorphic graphs on n vertices for several subclasses of planar graphs.</div> </div>


(should one exist) must be cubic. Apart from being cubic, for many conjectures it is known that a counterexample cannot admit a proper 3-edge-coloring. We will refer to cubic graphs that do not admit a proper 3-edge-coloring as snarks. The Petersen graph is without doubt the most famous example of a snark. We remark that in many cases, even much more is known about a potential smallest counterexample such as lower bounds on the girth or cyclic edge-connectivity [131, 164]. We say that a graph G is cyclically k-edge-connected if G does not contain a set of edges C such that G - C contains at least two components having at least one cycle and |C| < k. The cyclic edge-connectivity of a graph G is then equal to the largest integer k such that G is cyclically k-edge-connected. Cubic graphs can be effectively generated using minibaum [31] and snarkhunter [37, 38]. The former generator also allows one to only output bipartite graphs and specify a lower bound on the girth, whereas the latter generator allows one to specify a lower bound on the girth and only output snarks.

We believe that the above graph generators are among the most well-known ones, but of course, there exist many other graph generators that are either more recent than the previously discussed ones, focus on a narrower class of graphs or for which the source code itself is not available for download, but instead the graph census obtained by running the graph generator is downloadable. Among others, we mention those shown in Table 3 and Table 4. For each of the graph classes, we added keywords that are directly relevant for the definition of the graph class. For more details, we refer the interested reader to the corresponding papers for a definition of these graph classes and to [47, 130, 180, 204, 239] for online overviews of such graph generators and censuses. Some graph classes received so much attention from the computer-assisted graph theory viewpoint that listing all relevant sources is impossible and therefore we point to relevant surveys containing such sources instead. Among others, we mention small regular graphs of large girth (cages) [85], large graphs of given maximum degree and diameter [184], Ramsey graphs [209] and strongly regular graphs [48].



<table border=1 style='margin: auto; word-wrap: break-word;'><tr><td style='text-align: center; word-wrap: break-word;'>Graph class</td><td style='text-align: center; word-wrap: break-word;'>Degree sequence</td><td style='text-align: center; word-wrap: break-word;'>Girth</td><td style='text-align: center; word-wrap: break-word;'>Automorphisms</td><td style='text-align: center; word-wrap: break-word;'>2-Factor</td><td style='text-align: center; word-wrap: break-word;'>Distance</td><td style='text-align: center; word-wrap: break-word;'>Edge coloring</td><td style='text-align: center; word-wrap: break-word;'>Planar</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Small regular graphs\nof large girth (cages) [45, 83, 85, 87, 174, 181]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Small bi-regular graphs\nof large girth [105]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Edge-girth-regular graphs [102]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Vertex-girth-regular graphs [136]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Regular graphs with girth g\nbut no (g+1)-cycles [88]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Strongly regular graphs [47, 48, 61, 123, 133, 177, 222, 223]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Nanocones [46]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Minimal Cayley graphs [96]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Vertex-transitive graphs [129]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Edge-transitive graphs [203]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Cubic vertex-transitive and\nCayley graphs [206, 207]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Cubic edge-transitive graphs [60]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Cubic arc-transitive graphs [57, 58]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Cubic semisymmetric graphs [57, 59]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Quartic edge-transitive graphs [208]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Quartic arc-transitive graphs [206, 207]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Quartic 2-arc-transitive graphs [205]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Circulant graphs [170]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Many classes of graphs\ndefined by automorphism group [204]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Cycle permutation\ngraphs [111]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Permutation snarks [111]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Large graphs of given\nmaximum degree and diameter [76, 82, 162, 184]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Alternating plane graphs [3]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Several classes\nof planar graphs [36, 179]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Quartic integral graphs [185]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Highly irregular graphs [170]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Halin graphs [228]</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td></tr></table>

<div style="text-align: center;"><div style="text-align: center;">Table 3: An overview of different graph generators or censuses and keywords ('Degree sequence', 'Girth', 'Automorphisms', '2-Factor', 'Distance', 'Edge coloring', 'Planar') that are directly relevant for the definition of the graph class. Graph classes for which we found source code to generate graphs are indicated in italics.</div> </div>


### 2.2 Underlying principles

The generated graphs are often built in an incremental fashion (e.g., by adding edges one by one), where backtracking is used to explore all possibilities (complemented by pruning rules to speed up the generation). An important source of inefficiency stems from the fact that building graphs in two different ways can lead to isomorphic graphs and the search space is duplicated if the search continues from these isomorphic copies. Therefore, it is important that the algorithms try to avoid generating isomorphic copies (both for intermediate graphs and the final graphs) as this leads to redundancy. In this subsection, we will discuss several techniques that can be used to achieve this.



<table border=1 style='margin: auto; word-wrap: break-word;'><tr><td style='text-align: center; word-wrap: break-word;'>Graph class</td><td style='text-align: center; word-wrap: break-word;'>Long cycles</td><td style='text-align: center; word-wrap: break-word;'>Criticality</td><td style='text-align: center; word-wrap: break-word;'>Spectrum</td><td style='text-align: center; word-wrap: break-word;'>Intersection</td><td style='text-align: center; word-wrap: break-word;'>Genus</td><td style='text-align: center; word-wrap: break-word;'>Vertex coloring</td><td style='text-align: center; word-wrap: break-word;'>Distance</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>(Almost) hypohamiltonian graphs [2, 115]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>$ K_{{2}} $-(hypo)hamiltonian graphs [112, 113]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Perihamiltonian graphs [89]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Platypus graphs [108]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Graphs with few Hamiltonian cycles [107]</td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>HIST-critical graphs [109]</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Minimal Ramsey graphs [7, 110, 209]</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Torus obstructions [189]</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Minimal  $ \mathcal{F} $-free obstructions to H-coloring [104, 114, 128, 246, 247]</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>(Maximal) triangle-free (k-chromatic) graphs [29, 30, 41, 101]</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Extremal graphs for Turán-type problems [1]</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Extremal graphs for Zarankiewicz numbers [100]</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Nut graphs [63]</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Conduction-isomorphic graphs [24]</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Cospectral graphs [124]</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Graphs with maximal algebraic connectivity for a given order, diameter or girth [86]</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Interval graphs [250]</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Permutation graphs [250]</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Cographs [137]</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Block graphs [77]</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Graphs embedded on a surface [33, 225]</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Distance-hereditary graphs [249]</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Ptolemaic graphs [249]</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>✓</td></tr></table>

<div style="text-align: center;"><div style="text-align: center;">Table 4: An overview of different graph generators or censuses and keywords ('Long cycles', 'Criticality', 'Spectrum', 'Intersection', 'Genus', 'Vertex coloring', 'Distance') that are directly relevant for the definition of the graph class. Graph classes for which we found source code to generate graphs are indicated in italics.</div> </div>


Before we introduce these techniques, however, it is necessary to discuss three closely related problems.

- The first problem is the graph isomorphism problem, which asks one to decide for two given graphs G and H whether they are isomorphic. This problem is a classical example of a problem for which it is not known whether it is NP-complete or solvable in polynomial time [150]. However, for many special cases (where there are restrictions on the input graphs G and H), the problem can be solved in polynomial time [14, 26, 163, 183, 188]. Moreover, in practice it is often easy to decide that G and H are not isomorphic using heuristics such as (variants of) the Weisfelter-Lehman algorithm [241].

- The second problem is the graph automorphism problem, which asks one to compute (the generators of) the automorphism group of a given graph  $ G $. This problem is in fact polynomial-time equivalent to the graph isomorphism problem [168], but in practice it is often a bit harder.

- The third problem asks to compute a canonical labeling of a given graph  $ G $. Here, two graphs G and H are isomorphic if and only if they have the same canonical labeling. This problem is the hardest of the three problems.

It is important to note that these three problems received a lot of attention in the literature and they can often be solved very efficiently for practical inputs arising from the graph generation algorithms. As a result, these graph generation algorithms often make calls to efficient existing software libraries that solve (some of) these three problems. Among others, we mention nauty [171, 176], Traces [176, 201], bliss [139, 140], conauto [158, 159], nishe [229], saucy [70, 71, 144] and dejavu [4, 5, 6]. Moreover, in this context it is also appropriate to mention GAP [230] and Magma [56], which are software libraries that are useful for many algebraic purposes and SageMath [232], which has built-in support for several graph generators. We note that several of these software libraries also allow us to compute the vertex orbits or the edge orbits of a graph. Here, two vertices (edges) of a graph G are in the same vertex (edge) orbit if and only if there exists an automorphism of G that maps the first vertex (edge) to the second vertex (edge).

#### 2.2.1 Techniques to avoid generating isomorphic graphs

We now discuss five techniques that can be used to avoid generating isomorphic copies of a graph (the interested reader is referred to [32, 151] for a more extensive overview of this large research domain).

One of the simplest techniques is to keep track of a list of generated graphs and every time a new graph is generated, one can compare this graph with every graph that is already in the list. If the new graph is not isomorphic to any of the graphs that are already in the list, this graph is added to the list and otherwise it is discarded. In order to make this idea feasible, one has to be able to efficiently solve the graph isomorphism problem, since this problem has to be solved a linear number of times (in the length of the list) every time a new graph is added. The strength of this idea is that it is very simple and that the graph isomorphism problem is the easiest of the three mentioned problems to solve. The clear disadvantage, however, is that all graphs need to be stored in memory (even after they are written to the output) and this approach does not scale well when there are a lot of graphs involved due to memory limitations. Therefore, this idea is only recommended for situations where there are relatively few graphs and the sizes of the graphs are too large for other techniques to handle.

We are in fact not aware of any well-known publicly available graph generators that use this first technique, because this technique is rarely the best option.

For the second technique, one keeps track of both the generated graphs themselves and also their canonical forms. If these canonical forms are stored in an appropriate data structure such as a balanced binary search tree or a hash table, it is no longer necessary to compare a new element with every element in the data structure (containing $n$ elements), but only with $O(\log(n))$ elements (in the case of a balanced binary search tree) or $O(1)$ elements (while also computing a hash function in the case of a hash table) [149]. For this technique, one needs to solve the third problem repeatedly by computing canonical forms. As with the first technique, the memory disadvantage remains. We remark, however, that for both of these techniques, if a small number of isomorphic graphs can be tolerated, it is also possible to only store a fixed number of graphs or canonical forms in memory.

by simply stopping to add new graphs or use a replacement strategy when the memory capacity is reached. In other words, one can always use less memory at the expense of longer computation times (and this is sometimes desirable, especially in for example a high-performance computing environment as we will briefly discuss later). Due to the simplicity of these two techniques, very little overhead is necessary and these techniques can be very fast in practice if the right conditions are met.

The algorithms described in  $ [88, 102] $ are examples of algorithms that use this technique.

The third technique is the orderly generation of graphs [93, 213], which was introduced independently by Faradžev and Reed. This technique allows one to generate every graph exactly once (both intermediate and final graphs) without generating isomorphic copies and without storing all graphs (or canonical forms) in memory. Therefore, this technique works very well in situations where a lot of graphs have to be generated. The idea of this technique is to define a canonical labeling for every graph in every isomorphism class and only generate the graph with that canonical labeling for every isomorphism class (and no other graphs). Hence, the algorithm will never generate two isomorphic graphs. The canonical labeling should be chosen so that larger canonically labeled graphs can be constructed from smaller canonically labeled graphs. Clearly, the main challenge of designing such an algorithm consists of defining an appropriate canonical labeling such that, given an arbitrary labeling of one of the intermediate graphs, it is not too difficult to check that this labeling is the canonical one. This is highly dependent on the graph class that the algorithm should generate and typically this approach works best for graph classes where it is not too difficult to describe all automorphisms of the graphs (or the subgraphs of those graphs that the algorithm generates). Indeed, if one has an explicit description of all automorphisms of the graph, it suffices to generate all of these automorphisms and check whether the current labeling is the canonical one.

We remark that in some cases it is desirable to allow some isomorphic copies to be generated (by relaxing the canonical labeling constraint and therefore obtaining a computationally cheaper check to verify if a labeling should be allowed or not) and filter the isomorphic copies in a post-processing step. This is typically the case when it is expected that the algorithm will only output a few graphs.

The genreg algorithm [181] and the algorithms described in [31, 111] are examples of algorithms that use this technique.

The fourth technique that we will discuss is the canonical construction path method introduced by McKay [172]. Similarly as before, it is not necessary to store all graphs in memory using this technique. It is meant to be used for algorithms that recursively generate graphs by repeatedly expanding a smaller graph (for example by adding edges one by one) in all possible ways by means of backtracking. We will refer to such an operation as an expansion (e.g., adding one edge) and refer to the reverse operation as a reduction (e.g., removing one edge). In the remainder of this subsection, we will assume that the expansion operation consists of adding one edge to a graph, since this makes the explanation easy to follow, but we remark that the principle works for other expansions as well. There are three distinct situations that may lead to isomorphic copies (see Fig. 2 for the first and second situation and Fig. 3 for the third situation).

In the first situation, there exists a graph G and distinct edges  $ e_{1} $ and  $ e_{2} $ in the complement

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//2187a28d-3a08-4d22-aec6-c7f9e5acd711/markdown_2/imgs/img_in_image_box_326_139_901_567.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A00Z%2F-1%2F%2F670692e5973f37e17d37c59b45b9720341e1de5fd51fd3107523222015d54c88" alt="Image" width="46%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 2: A part of the recursion tree showing the first and the second situation that may lead to isomorphic copies.</div> </div>


of $G$ such that they are in the same edge orbit. Therefore, clearly $G+e_{1}$ will be isomorphic to $G+e_{2}$. This source of isomorphism can be prevented by calculating the edge orbits of the complement of $G$, and only consider one edge for each edge orbit.

In the second situation, however, there exists another graph  $ G' $ (not isomorphic to G) and edges  $ e_1 $ (in the complement of G) and  $ e_3 $ (in the complement of  $ G' $) such that the graph  $ G + e_1 $ was already generated by the backtracking algorithm before and the graphs  $ G + e_1 $ and  $ G' + e_3 $ are isomorphic.

In the third situation, there exists a graph  $ G'' $ and edges  $ e_4 $ and  $ e_5 $ in the complement of  $ G'' $ such that  $ e_4 $ and  $ e_5 $ are not in the same edge orbit of the complement of  $ G'' $, yet the graphs  $ G'' + e_4 $ and  $ G'' + e_5 $ are isomorphic (this is called pseudosimilarity). An example of this is shown in Fig. 3.

The second and third source of isomorphism can be avoided by defining a so-called canonical reduction. This is a reduction that is unique (up to isomorphism) and we will refer to the reverse operation as a canonical expansion. The idea to avoid this source of isomorphism is to only expand a graph by doing canonical expansions. In other words, one only allows expansions such that their reverse operation is a canonical reduction. Note that if  $ G + e_1 $ and  $ G' + e_3 $ are isomorphic and  $ G $ and  $ G' $ are not isomorphic, then only one of the operations that removes  $ e_1 $ or  $ e_3 $ could have been a canonical reduction. Similarly,  $ G'' + e_4 $ and  $ G'' + e_5 $ are isomorphic, but only one of the operations that removes  $ e_4 $ or  $ e_5 $ could have been a canonical reduction. In practice, one can define such a canonical reduction by defining a tuple for each edge of a graph and choosing the edge that leads to the canonical reduction as the edge that is in the same edge orbit as the one that minimizes this tuple (in a lexicographical way). Here, each element of the tuple is the output of a function that can be evaluated for every edge of a graph. These functions are meant to be ordered from cheaply computable first (for example the sum of the degrees

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//2187a28d-3a08-4d22-aec6-c7f9e5acd711/markdown_3/imgs/img_in_image_box_221_111_1001_831.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A01Z%2F-1%2F%2Ff602e67cbe80a714682c6a43c30504c655bb13e95ad634a407dd0d99acb8c6fd" alt="Image" width="63%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 3: A part of the recursion tree showing the third situation that may lead to isomorphic copies.</div> </div>


of the endpoints of the edge) to more expensive to compute last (for example the edge label in the canonical labeling of the graph). Often, this also corresponds to ordering the functions in increasing order of discriminating power. By doing this, one can find the edge with the lexicographically minimal tuple by computing the elements of the tuples one by one, which means that the more expensive functions often do not have to be evaluated if the first few elements of the tuple have a unique minimizing edge. Note that in all cases, it is necessary that the complete tuple has a unique minimizing edge (this is often achieved by having an element in the tuple that represents the edge label in the canonical labeling of the graph). The precise elements in the tuple are often problem-dependent and could exploit extra knowledge concerning the graph class that one is interested in generating.

The geng algorithm from the nauty package [176] and snarkhunter [37, 38] are examples of graph generation algorithms that rely on the fourth technique.

The fifth technique is generation based on the homomorphism principle [119]. This is a conceptually simple, yet powerful technique. Suppose we are interested in generating all graphs in a certain class. The main idea is to relate this class of graphs to a new class of graphs that is more coarse in such a way that any isomorphism between graphs in the first class also gives rise to an isomorphism between graphs in the second class. One then

proceeds by first generating all graphs from the second (coarse) class and secondly one generates all graphs from the first class based on the graphs generated in the first step. Both of these generation steps can be treated independently and use for example one of the previously discussed techniques. For example, suppose we are interested in generating the class of graphs obtained by adding at most one pendant vertex to each vertex of a cubic graph. The homomorphism principle can be naturally applied to this problem: the coarser set of graphs could be taken as the underlying cubic graph (obtained by removing the pendant vertices). As we discussed in Section 2.1, there exist several efficient generators for cubic graphs that one wants to generate during the first step. During the second step, one then has to add the pendant vertices using one's favorite graph generation technique.

The algorithm described in [33] is an example that uses the homomorphism principle.

### 2.3 Further considerations

#### 2.3.1 Efficiency

Since these graph generation algorithms will be executed to generate graphs, the most important aspect is typically the actual running time that these algorithms consume rather than their asymptotic time complexity. This means that implementing these algorithms often involves quite a lot of algorithm engineering and sometimes asymptotically suboptimal algorithms are preferred. Typically, these graph generation algorithms are implemented in an efficient programming language such as C or C++. Moreover, a common practice is to make use of clever data structures such as bitsets (which can help to achieve constant factor improvements), SIMD instructions [94], appropriate compile flags that lead to executables optimized for efficiency and the use of code profilers to identify bottlenecks in the implementation of the algorithms.

Additionally, these graph generation algorithms are often executed at a large scale (e.g., in a high-performance computing environment) and therefore have to be parallelized. For instance, we refer to the papers [103], [7] and [40] in which all computations took around 35, 80 and 125 CPU-years, respectively. For algorithms that use the canonical construction path method or orderly generation of graphs (or the homomorphism principle, depending on which generation technique is used in each of its steps), this can be quite easily achieved by splitting the computation into $m$ parts that should be processed by $m$ independent processes (note that most algorithms discussed in Section 2.1 indeed support this). This can be done by labeling all vertices in the recursion tree at a given recursion level $\ell$ from 0 to $n-1$ (where $n$ is the number of vertices in the recursion tree at level $\ell$) and then let the process that should compute part $i$ only recurse from vertices in the recursion tree whose label is congruent to $i$ modulo $m$. Note that for these techniques the different processes do not need to communicate with each other for this idea to work, whereas parallelization is more cumbersome for algorithms that use other techniques to avoid generating isomorphic copies. We stress that for cases where there are a lot of graphs that have to be generated, the graphs are typically not written to memory (because of the large memory requirement), but instead they are written to the standard output and then immediately read from the standard input by a subsequent program that does some computation on these graphs (for example, checking whether there is a graph that yields a counterexample to a conjecture and writing this graph to the output if this is the case). This idea is very important to be able to use these algorithms at a large scale and is commonly known as piping.

In order to keep the size of the output small, the graphs are typically first converted to

graph6 format or sparse6 format before writing them to the standard output. These formats encode a (specific labeling of a) graph as a short string by properly manipulating the adjacency matrix of a graph (we refer the interested reader to [175] for more details on how these formats work precisely). For example, the Petersen graph can be succinctly represented as the following string in graph6 format: IsP@OKWHG. The graph6 format is intended to be used for all graphs, whereas the sparse6 format is more efficient for sparse graphs.

#### 2.3.2 Correctness

We also would like to draw the reader's attention to the fact that one should take extra care for the correctness of the results when using a computer-assisted graph theory approach. The level of extra care that is required highly depends on the application. If the output of the algorithm is a graph for which the algorithm claims that it has some property P, it is often straightforward to manually verify this without the need for a computer (of course, depending on how intricate P is). If on the other hand the result obtained by the algorithm consists of the claim that some graph does not exist, it is really important to take appropriate measures to ensure the correctness of the claim. First of all, it is always a good idea to formally prove the correctness of the algorithm (i.e., prove that the algorithm indeed generates all graphs from the given class of a given order). Secondly, one should pay extra attention to typical implementation mistakes such as uninitialized variables, memory leaks, overflows and variable shadowing using appropriate tools that can help to automatically detect such mistakes. For example, this can be achieved by compilers using appropriate compile flags and debugging tools such as Valgrind [191]. Thirdly, one should try to check for implementation mistakes by comparing the output of the algorithm with various known results from the literature that were manually obtained by a classical mathematical proof. Fourthly, one should aim at developing independent implementations of slower algorithms that potentially rely on different ideas, but are expected to produce the same output as the faster target algorithm. One should then try to use both algorithms to independently solve reasonably small problem instances and one should of course obtain the same output. Using such an approach, it is often possible to verify millions of cases and by being careful one can be very confident that the results are correct. Finally, if the application allows it, one can try to use a formally-verified theorem-proving system such as Rocq. However, we stress that for several applications where the computations take many CPU-years, it is likely unrealistic to re-run these computations using such a system due to performance limitations.

## 3 Databases containing graphs

In this section, we introduce four databases containing a large number of graphs (see also [231] for an overview of mathematical databases). The key difference between the graph censuses that were discussed in Section 2.1 and databases containing graphs is that the latter also allow users to search for graphs in the database that satisfy certain properties. To achieve this, these databases not only keep track of the graphs themselves, but also of a large list of graph invariants. We note that several of these graph invariants can be computed using software libraries such as nauty [176], SageMath [232], Mathematica [244] and Maple [166], whereas for other invariants it is necessary to write custom code to compute them.

Apart from the search functionality, most of the databases that we will discuss also support other useful features. These features make such databases very accessible, since researchers

using the database do not have to write any code (in fact, we will later discuss in Section 5 an example of how this can lead to new results). The databases are as follows:

- The first database that we will discuss is DiscreteZOO [20]. This is the most recent and conceptually simplest database of the four databases that will be discussed. It currently consists of all vertex-transitive graphs until order 31 [129], cubic vertex-transitive graphs until order 1280 [206] and cubic arc-transitive graphs until order 2048 [57]. For each of these graphs, the database stores 15 boolean invariants indicating whether a graph belongs to a given class or not (arc-transitive, bipartite, Cayley, distance-regular, distance-transitive, edge-transitive, Eulerian, Hamiltonian, Möbius ladder, overfull, partial cube, prism, split, split Praeger-Xu, strongly regular) and 7 numeric invariants (chromatic index, clique number, diameter, girth, order, number of connected components, number of triangles). The search functionality allows users to specify values that the corresponding invariants must have and the results can be sorted based on these invariants.

The second database is PHOEG [74]. It contains all pairwise non-isomorphic graphs on at most 10 vertices and stores for each of these graphs the value of 8 boolean invariants and 47 numeric invariants, many of which come from the domain of chemical graph theory such as the Wiener index [243], the Sombor index [122] or the Randić index [211]. This database allows the users to filter graphs by specifying boolean values for the boolean invariants and lower and upper bounds for the numeric invariants. Subsequently, PHOEG plots these graphs as points in a two-dimensional space where the horizontal axis displays a first invariant and the vertical axis displays a second invariant (and each point can optionally receive a color given by a third invariant). The focus of PHOEG is mostly on extremal graph theory and therefore it also computes and displays the convex hull of this set of points, making it easier to identify graphs that are extremal for one of the invariants and also identify inequalities between the invariants (given by the facets of the polytope). Moreover, all graphs corresponding to the same point can also be simultaneously visualized (using different graph drawing algorithms) and an encoding of these graphs in graph6 format is displayed.

Thirdly, we discuss the Encyclopedia of Graphs [203]. This database contains a very large variety of graph censuses (most of which have been mentioned in Section 2.1) and also a large variety of graph invariants. The precise graph invariants that the database stores may be different for graphs belonging to different censuses (unlike the previous two databases). This also has implications for the search functionality: the database offers an option to search for graphs based on the graph's name, an internally stored Unique Graph Identifier (UGI) or a textual description of the collection in which the graph could be found. Within a fixed census, it is then possible to do a more refined search based on the graph invariants that are stored for the corresponding graph census. Additionally, this database allows users to add comments to graphs (in which one can for example refer to sources in which that particular graph plays an important role), download the graphs and their invariants and view an image of a selected graph.

- Finally, the fourth database that we will discuss is the House of Graphs [34, 62], which is to the best of our knowledge the most widely used database within the graph theory community. One of the ideas behind this database is that some graphs repeatedly appear in various problems (for example as counterexamples to conjectures or as extremal graphs)

and could therefore be considered to be more interesting than others. This database allows users to upload graphs that they find interesting (for example because they appear in a publication) and contains thousands of such graphs coming from various sources. Moreover, users can also add comments to these graphs that usually explain why a graph is interesting and point others to relevant sources, which is often useful to discover (sometimes unexpected) connections between different problems. For each graph, the database currently stores 12 boolean invariants (acyclic, bipartite, claw-free, connected, Eulerian, Hamiltonian, hypohamiltonian, hypotraceable, planar, regular, traceable, twin-free) and 39 numeric invariants, many of which require solving an NP-hard problem. The search functionality that this database offers is the most advanced one out of the four databases. More precisely, users can form equalities or inequalities by combining multiple invariants that the graphs should adhere to. Therefore, this generalizes the search functionalities that the other databases offer with respect to the invariants. Additionally, users can also search for graphs associated with a given textual description (appearing for example in a comment), graphs associated with an internally stored House of Graphs identifier, graphs in which an input graph $H$ appears (or does not appear) as an (induced) subgraph, graphs with a given graph6 representation or the $K$ most recently added graphs.

Search results can be sorted based on the invariants and once a graph is selected, the value of each graph invariant is shown. The graphs (and the values of their invariants) can also be downloaded in multiple formats. Moreover, the database also indicates whether the line graph or the complement of the current graph is already in the database or not. The database also displays multiple visualizations of the graph and users can add their own visualizations as well. We note that there are often multiple sensible ways to visualize a graph and seeing a graph visualized in the correct way can often tell one a lot about the structure one might be looking for.

Apart from these search-related features, the House of Graphs also allows users to draw new graphs (regardless of whether they are already in the database), modify existing visualizations and download them in several formats. Additionally, they also host and keep track of large censuses of graphs (not all of these are included in the searchable database to keep the computations feasible) and publications that interact with the House of Graphs.

## 4 Other algorithmic paradigms

As we have seen in the previous part, graph generation often plays an important role in a computer-assisted graph theory approach. Apart from graph generation, there are also many other algorithmic paradigms that complement graph generation. In this section, we discuss such paradigms and give some detailed examples from the literature.

### 4.1 (Mixed integer) linear programming

Linear programming is concerned with optimizing a linear objective function subject to linear constraints (equalities or inequalities) over a set of real decision variables. Without loss of generality, a linear programming problem with $n$ decision variables and $m$ constraints can be

formulated as the following problem in standard form:

Maximize  $ c^{\top}x $

subject to $Ax \leq b$

Here,  $ \boldsymbol{x} \in \mathbb{R}^n $ is a vector containing the  $ n $ decision variables for which one should find the optimal value and the input for the problem consists of  $ \boldsymbol{c} \in \mathbb{R}^n $ (the vector of objective function coefficients),  $ A \in \mathbb{R}^{m \times n} $ (the matrix of constraint coefficients) and  $ \boldsymbol{b} \in \mathbb{R}^m $ (the right-hand side vector of constraint bounds).

 $$ x\geqslant0 $$ 

Using any computer-assisted graph theory approach requires one to take extra care that the programs do not contain any implementation mistakes since this could lead to incorrect outcomes. For linear programming problems, this problem can be easily solved based on the concept of duality, which we will explain next. This allows one to present a certificate that the optimal solution was indeed found. In other words, this takes away the need for one to trust that the linear programming solver was implemented correctly. More precisely, one can associate a new linear programming problem related to the problem that is formulated in standard form above. This new linear programming problem looks as follows:

 $$ \mathrm{Minimize}\quad\boldsymbol{b}^{\top}\boldsymbol{y} $$ 

 $$ \begin{aligned}subject to\quad A^{\top}\boldsymbol{y}\geq c\\\quad\boldsymbol{y}\geq0\end{aligned} $$ 

Here,  $ \boldsymbol{y} \in \mathbb{R}^m $ is a new vector containing  $ m $ decision variables. This new linear programming problem is referred to as the dual problem, whereas the original problem is referred to as the primal problem. We now introduce the weak duality theorem and strong duality theorem for linear programming.

Theorem 4.1 (Weak duality theorem for linear programming [21]). If  $ \boldsymbol{x} $ is a feasible solution for the primal problem and  $ \boldsymbol{y} $ is a feasible solution for the dual problem, then  $ \boldsymbol{c}^\top \boldsymbol{x} \leq \boldsymbol{b}^\top \boldsymbol{y} $.

Theorem 4.2 (Strong duality theorem for linear programming [21]). If  $ \boldsymbol{x}^* $ is an optimal solution for the primal problem and  $ \boldsymbol{y}^* $ is an optimal solution for the dual problem, then  $ \boldsymbol{c}^\top \boldsymbol{x}^* = \boldsymbol{b}^\top \boldsymbol{y}^* $.

This means that if one claims to have found an optimal solution  $ \boldsymbol{x}^* $ for the primal problem, one can prove this claim by presenting a feasible solution  $ \boldsymbol{y} $ for the dual problem such that  $ \boldsymbol{c}^\top \boldsymbol{x}^* = \boldsymbol{b}^\top \boldsymbol{y} $.

Mixed integer linear programming (MILP) is a notion that is closely related to linear programming. However, in the case of MILP, one can also add constraints that indicate that a certain variable should belong to a certain set of integers. This is often very useful, for example to model that a certain vertex is chosen or not chosen or that a certain edge is present or not present using an indicator variable ( $ x \in \{0,1\} $). Linear programming problems can be solved in polynomial time using the ellipsoid method if all coefficients are rational numbers [146], but the most efficient practical algorithms are based on the simplex algorithm [69] or interior-point methods [142]. MILP on the other hand is a classical NP-hard problem [21], but is often still tractable in practice. Modern (mixed integer) linear programming solvers such as CPLEX [132] and Gurobi [121] are often able to solve problems involving thousands of variables and constraints in a short amount of time to optimality. We refer the interested reader to [21, 55, 245] for a much deeper treatment of this rich area of research.

Several problems in graph theory can be modeled using MILP. We now discuss a recent example of how MILP was used by Wagner [237] for a problem in extremal graph theory. We first introduce some notations. For graphs $G$ and $H$, the Turán number $\text{ex}(G, H)$ refers to the maximum number of edges that a subgraph of $G$ can have without containing $H$ as a subgraph. The complete $r$-partite graph $K_{n_1,n_2,\ldots,n_r}$ is the graph consisting of $r$ independent sets $V_1, V_2, \ldots, V_r$ of sizes $n_1, n_2, \ldots, n_r$, respectively, such that there is an edge between each pair of vertices $u \in V_i$, $v \in V_j$ for which $i \neq j, i, j \in \{1, \ldots, r\}$. For an integer $k$ and a graph $G$, the graph $kG$ represents the disjoint union of $k$ copies of $G$.

The authors in [73] study  $ \operatorname{ex}(K_{n_1,n_2,\ldots,n_r}, k K_s) $. One of their results is a construction from which they derive the following.

Proposition 4.3 ([73]). For all integers $k, n_{1}, n_{2}, n_{3}, n_{4}$ such that $2 \leqslant k \leqslant n_{1} + n_{2}$, we have $\mathrm{ex}(K_{n_{1}, n_{2}, n_{3}, n_{4}}, k K_{3}) \geqslant (n_{1} + n_{2} + n_{3}) n_{4} + (k - 1) n_{3}$.

Wagner [237] used MILP to calculate  $ \text{ex}(K_{n_1,n_2,n_3,n_4}, kK_3) $ exactly for small parameters (together with the corresponding subgraph achieving this number of edges). For a given set of integers  $ n_1, n_2, n_3, n_4, k $, let  $ \mathcal{E} $ consist of all subsets of edges of  $ E(K_{n_1,n_2,n_3,n_4}) $ that induce a copy of  $ kK_3 $. One can now introduce an indicator variable  $ x_e \in \{0,1\} $ for each edge  $ e \in E(K_{n_1,n_2,n_3,n_4}) $ and the value  $ \text{ex}(K_{n_1,n_2,n_3,n_4}, kK_3) $ is then given by the optimum of the following optimization problem:

Maximize

 $$ \sum_{e\in E(K_{n_{1},n_{2},n_{3},n_{4}})}x_{e} $$ 

 $$ \mathrm{subject~to}\quad\sum_{e\in E^{\prime}}x_{e}\leq3k-1,\quad E^{\prime}\in\mathcal{E} $$ 

 $$ x_{e}\in\{0,1\},\quad e\in E(K_{n_{1},n_{2},n_{3},n_{4}}) $$ 

By inspecting the optimal solution for small values and generalizing the pattern, Wagner [237] was able to improve the result in the case where  $ 2 \leq k \leq n_1 = n_2 = n_3 = n_4 $.

Proposition 4.4 ([237]). For all integers  $ 2 \leq k \leq n $, we have  $ \exp(K_{n,n,n,n}, kK_3) \geq 4n^2 + (k-1)n $.

Apart from the previous example where MILP was used, we also mention that linear programming was recently used to automate a part of the discharging method $ ^{1} $ (see [65] for a nice survey on the discharging method). The goal of using this method is to show that every graph G from a certain class of graphs G has to satisfy some property P (where typically G is a class of sparse graphs, for example planar graphs).

More precisely, the method operates by first assigning charges (real numbers) to elements of  $ G \in \mathcal{G} $ (typically the elements are vertices or faces) in such a way that the sum of all charges is negative. Subsequently, one defines a set of discharging rules that allow one to redistribute the charges based on the properties of the elements (e.g., based on the vertex degrees) without affecting the sum of all charges. One then proceeds by defining a set of configurations  $ \mathcal{C} $ and by concluding that each graph  $ G \in \mathcal{G} $ must contain (the precise meaning of contain depends on the specific use case) at least one of the configurations in  $ \mathcal{C} $, because assuming otherwise would result in a situation where the sum of all charges would be non-negative after applying the discharging rules. Finally, one considers a minimal graph  $ G \in \mathcal{G} $ (e.g., minimizing the pair  $ (|V(G)|, |E(G)|) $) that does not satisfy  $ P $ and shows that each configuration in  $ \mathcal{C} $ that appears

in $G$ can be used to reduce $G$ to a smaller graph $G' \in \mathcal{G}$ such that $G'$ also does not satisfy $P$ (such a configuration is called reducible), thereby obtaining a contradiction with the assumption that there exists a (minimal) graph in $\mathcal{G}$ not satisfying $P$.

The authors of [27] recently used linear programming to conclude that either no set of suitable discharging rules exist to prove the desired property (under some assumptions about what the discharging rules can look like) or return a list of configurations such that at least one of them has to be reduced in order to obtain the contradiction discussed in the previous paragraph. Proving that configurations are reducible is something that can either be done manually or by using a heuristic (with the help of a computer). The authors of [27] iteratively use the linear programming approach (with new sets of constraints depending on the configurations) and prove new reducibility results until this iterative process stabilizes. The result from this iterative process is either a full discharging proof, or if one cannot reduce any output configuration, one has to rethink the modeling of the problem. By doing this, they made progress on Wegner's well-known conjecture [240] about the distance 2-chromatic number  $ \chi_2(G) $ of planar graphs G with maximum degree  $ \Delta $ (i.e., the classical chromatic number of the graph obtained by adding an edge between each pair of vertices at distance 2 in  $ G $):

Conjecture 4.5 ([240]). Let G be a planar graph with maximum degree  $ \Delta $. Then, we have:

 $$ \chi_{2}(G)\leq\begin{cases}7&if\Delta=3,\\\Delta+5&if4\leq\Delta\leq7,\\\lfloor\frac{3\Delta}{2}\rfloor+1&if\Delta\geq8.\end{cases} $$ 

More precisely, the authors of [27] improved the best known upper bound for the case  $ \Delta = 4 $:

Theorem 4.6 ([27]). Let G be a planar graph with maximum degree 4. Then, we have \chi_{2}(G) \leqslant 12.

### 4.2 Semidefinite programming and flag algebras

A symmetric matrix  $ M \in \mathbb{R}^{n \times n} $ is called positive semidefinite if for all  $ \boldsymbol{x} \in \mathbb{R}^n $, we have  $ \boldsymbol{x}^\top M \boldsymbol{x} \geq 0 $. Equivalently, a symmetric matrix  $ M \in \mathbb{R}^{n \times n} $ is called positive semidefinite if and only if all of its eigenvalues are nonnegative. This is denoted by  $ M \geq 0 $. Let  $ \mathbb{S}^n $ denote all symmetric matrices in  $ \mathbb{R}^{n \times n} $. Define the inner product of two symmetric matrices  $ A, B \in \mathbb{S}^n $ as  $ \langle A, B \rangle = \sum_{i,j=1}^n A_{i,j} B_{i,j} $. Now a semidefinite programming problem asks one to find a matrix  $ X \in \mathbb{S}^n $ that solves the following problem (given in standard form):

 $$ \begin{aligned}Minimize\quad&\left\langle C,X\right\rangle\\ subject~to\quad&\left\langle A_{i},X\right\rangle=b_{i},\quad i\in\{1,\cdots,m\}\\&X\succeq0\end{aligned} $$ 

Here, the input variables are  $ C, A_1, \ldots, A_m \in \mathbb{S}^n $ and  $ \mathbf{b} = (b_1, \ldots, b_m) \in \mathbb{R}^m $.

Similarly to what we saw for linear programming problems, for semidefinite programming problems it is also possible to associate a new semidefinite programming problem. It is again called a dual problem, whereas the original one is called a primal problem. The dual problem of the primal problem mentioned above looks as follows (where  $ \mathbf{y} = (y_1, \ldots, y_m) \in \mathbb{R}^m $ should be

determined):

 $$ \mathrm{Maximize}\quad\mathbf{b}^{\top}\mathbf{y} $$ 

 $$ \mathrm{subject~to}\quad C-\sum_{i=1}^{m}y_{i}A_{i}\succeq0 $$ 

 $$ \mathbf{y}\in\mathbb{R}^{m} $$ 

Again, we have a weak duality theorem for semidefinite programming.

Theorem 4.7 (Weak duality theorem for semidefinite programming [235]). If $X$ is a feasible solution for the primal problem and $\mathbf{y}$ is a feasible solution for the dual problem, then $\langle C, X \rangle \geq \mathbf{b}^\top \mathbf{y}$.

However, unlike the case of linear programming, for semidefinite programming problems we do not have an analogous strong duality theorem for semidefinite programming (in general). In other words, there exist semidefinite programming problems such that if  $ X^* $ is an optimal solution for the primal problem and  $ \boldsymbol{y}^* $ is an optimal solution for the dual problem, then  $ \langle C, X^* \rangle > \boldsymbol{b}^\top \boldsymbol{y}^* $ (see [235] for more information on the subject). Semidefinite programming has several applications and efficient solvers such as MOSEK [187], SDPA [248] and the CSDP solver from the COIN-OR project [160] exist.

One important application of semidefinite programming in the context of computer-assisted graph theory is flag algebras introduced by Razborov [212]. The flag algebra method is useful for proving bounds for problems in extremal graph theory that deal with subgraph densities. A flag can be thought of as a (typically small) graph with labeled vertices, allowing one to fix a part of a structure. The method allows one to transform a combinatorial problem into algebraic inequalities involving densities of small flags. (We note that it is often necessary to exhaustively generate all small flags and the methods discussed in Section 2.1 are often helpful for this.) The main idea is then to encode these inequalities and the problem-specific constraints into a semidefinite programming problem whose optimum yields a bound on the density of a target subgraph. In this context we also wish to mention Flagmatic [236], which is a very useful software package that automates many steps of the flag algebra method. For a more detailed technical introduction to the theory of flag algebras, we refer the interested reader to [212].

There are plenty of important problems in graph theory in which the flag algebra method was used, for instance see the papers [15, 67, 72, 120, 127, 156, 157, 214]. We now discuss two of these problems. In 1984, Erdős made the following conjecture.

Conjecture 4.8 ([79]). Any triangle-free graph on $n$ vertices contains at most $\left(\frac{n}{5}\right)^{5}$ cycles of length 5.

The balanced blow-up of the 5-cycle  $ C_{5} $ by independent sets (see Fig. 4) achieves this bound (when n is divisible by 5). Erdős also made the following conjecture.

Conjecture 4.9 ([79]). For graphs of order  $ n \geq 5 $, the balanced blow-up of the 5-cycle  $ C_5 $ maximizes the number of 5-cycles in the class of triangle-free graphs on n vertices (here, every vertex in  $ C_5 $ is replaced by an independent set of size  $ \lfloor \frac{n}{5} \rfloor $ or  $ \lfloor \frac{n}{5} \rfloor $ and every edge is replaced by a complete bipartite graph between the corresponding sets).

The authors of [120] and [127] obtained independent proofs of the claim that any triangle-free graph on $n$ vertices contains at most $\left(\frac{n}{5}\right)^5$ cycles of length 5. Let $C_{C_5}(G)$ denote the set of all 5-element subsets of $V(G)$ inducing a copy of $C_5$, let $\mathrm{ex}_{C_5}(n, K_3) = \max\{|C_{C_5}(G)| :$

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//600febdd-53aa-4ff7-81e4-f886542efd2b/markdown_0/imgs/img_in_image_box_400_103_823_543.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A01Z%2F-1%2F%2Ff9223533a7dac43754ac5c0d618d5fd68536674673503517a9625bb971b1f427" alt="Image" width="34%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 4: A triangle-free graph on 20 vertices with exactly  $ \left(\frac{20}{5}\right)^5 = 1024 $ cycles of length 5.</div> </div>


G is triangle-free and $|V(G)| = n\}$, let $\pi_{C_5}(K_3) = \lim_{n \to \infty} \frac{\exp_{C_5}(n, K_3)}{\binom{n}{5}}$ and let $\mathcal{H}$ denote the set of all triangle-free graphs on at most 5 vertices. The crucial inequality derived from flag algebras is of the form $\pi_{C_5}(K_3) \leq f(C_5, \mathcal{H})$. Here, the right-hand side $f(C_5, \mathcal{H})$ is a function derived from the flag algebra method that can be bounded by solving a suitable semidefinite programming problem. Later, the authors of [156] showed that for all $n \geq 10$, the only triangle-free graphs on $n$ vertices maximizing the number of cycles of length 5 are obtained by the balanced blow-up of $C_5$. The remaining cases for $n \leq 9$ were handled by exhaustive enumeration (and it turned out that the Möbius ladder on 8 vertices is another triangle-free graph maximizing the number of 5-cycles).

The second problem involves Ramsey numbers. Ramsey's Theorem [210] implies that for any  $ k $ graphs  $ G_1, G_2, \ldots, G_k $, every edge-coloring using the colors from  $ \{1, \ldots, k\} $ of every large enough clique  $ K_n $ on  $ n $ vertices contains, for some  $ i \in \{1, \ldots, k\} $, a copy of the graph  $ G_i $ in which all edges receive color  $ i $. The Ramsey number  $ R(G_1, \ldots, G_k) $ is the smallest integer  $ n $ for which this property holds. The flag algebra method is designed for finding asymptotic results for very large graphs and therefore one might suspect at first glance that this method is not suitable for determining Ramsey numbers. However, it turns out that this intuition is not correct as shown in the paper by Lidicky and Pfender [157]. More precisely, they derive upper bounds on Ramsey numbers by providing lower bounds for the density of independent sets of size  $ \ell $ in the class of blow-ups of  $ k $-edge-colored cliques that do not contain a copy of the graph  $ G_i $ in which all edges receive color  $ i $ for all  $ i \in \{1, \ldots, k\} $. These density lower bounds can be found based on flag algebras (by solving a suitable semidefinite programming problem). By combining the obtained upper bounds on Ramsey numbers with lower bounds (mostly from existing literature), Lidicky and Pfender [157] showed the following equalities.

Theorem 4.10 ([157]). The following equalities hold:  $ R(K_{4}^{-}, K_{4}^{-}, K_{4}^{-}) = 28 $,  $ R(K_{8}, C_{5}) = 29 $,  $ R(K_{9}, C_{6}) = 41 $,  $ R(Q_{3}, Q_{3}) = 13 $,  $ R(K_{3,5}, K_{1,6}) = 17 $ and  $ R(C_{3}, C_{5}, C_{5}) = 17 $. Here,  $ C_{k} $ denotes the cycle on k vertices,  $ K_{k} $ the clique on k vertices,  $ K_{k_{1},k_{2}} $ the complete bipartite graph with partite sets of size  $ k_{1} $ and  $ k_{2} $,  $ K_{k}^{-} $ the graph obtained by removing a single edge from  $ K_{k} $ and  $ Q_{k} $ the k-dimensional hypercube.

### 4.3 Dynamic programming

Dynamic programming [19] is a very powerful algorithmic paradigm for solving problems that can be reduced to finding appropriate recursion relations. It decomposes a problem into various (sometimes overlapping) subproblems and the key idea is to compute the solutions to all subproblems at most once by storing them in a table and looking them up again when required without recalculating the values.

This paradigm also frequently comes back in the context of computer-assisted graph theory. As we have seen in the previous sections, it is often necessary to efficiently calculate certain graph invariants and dynamic programming is often useful to do this. A textbook example is calculating the size of a maximum independent set in a tree  $ T $. Using dynamic programming, this can be done in linear time. More precisely, for a tree  $ T $, fix any vertex  $ v $ that will serve as the root of the tree. For a vertex  $ u \in V(T) $, let  $ N_i(u) := \{w \in V(T) \mid d(u, w) = i\} $ be the set of all vertices at distance  $ i $ from  $ u $. For every vertex  $ u \in N_i(v) $, let  $ T_u $ be the tree rooted at vertex  $ u $, i.e., the graph induced by  $ \cup_{j=0}^{\infty}(N_j(u) \cap N_{i+j}(v)) $. Now for each vertex  $ u \in V(T) $ and each  $ j \in \{0,1\} $, define  $ f(u, j) $ as the size of a maximum independent set in  $ T_u $ such that vertex  $ u $ is not contained in this set if  $ j = 0 $ and such that vertex  $ u $ is contained in this set if  $ j = 1 $. If  $ u $ has degree at most one, then clearly  $ f(u, j) = j $. Otherwise, for vertex  $ u \in N_i(v) $,  $ f(u, j) $ can be recursively expressed as follows:

 $$ f(u,j)=\left\{\begin{array}{ll}\sum_{w\in N_{1}(u)\cap N_{i+1}(v)}\max(f(w,0),f(w,1)),&j=0,\\1+\sum_{w\in N_{1}(u)\cap N_{i+1}(v)}f(w,0),&j=1.\end{array}\right. $$ 

This is the case because if $u$ is included in an independent set, then by definition none of its neighbors can be included, whereas if $u$ is not included, then its neighbors either could or could not be included. Using this recursive formulation, it is possible to compute $f(u, j)$ ($u \in V(T)$, $j \in \{0,1\}$) in $O(|V(T)|)$ time using dynamic programming. By the definition of $f$, the size of a maximum independent set in $T$ is then given by $\max(f(v, 0), f(v, 1))$. We note that a maximum independent set with this size can then easily be obtained by following the recursion starting from $v$ and each time comparing which of $f(w, 0)$ and $f(w, 1)$ is larger.

Apart from computing graph invariants, dynamic programming can also be useful for the generation of graphs (or as a subroutine thereof, see e.g. [110]). We now discuss a recent example from a paper by Cambie and the author [50] in which one of the problems that is studied concerns finding a graph  $ G $ of largest diameter  $ d $ (i.e.,  $ d = \text{diam}(G) := \max_{u, v \in V(G)} d(u, v) $) among all graphs of order  $ n $, minimum degree  $ \delta $ and chromatic number at most  $ \chi $. More precisely, they are interested in the asymptotic case (where the order  $ n $ goes to infinity) by determining lower and upper bounds for  $ c_{\delta,\chi} $: the smallest rational number such that  $ \text{diam}(G) \leq c_{\delta,\chi} n + O(1) $ for all graphs  $ G $ with order  $ n $, minimum degree  $ \delta $ and chromatic number at most  $ \chi $. It was shown in [50] that determining  $ c_{\delta,\chi} $ can be reduced to finding an optimal gadget that will be used in a gluing-like operation to create graphs of large diameter (in comparison with their order) with minimum degree  $ \delta $ and chromatic number at most  $ \chi $.

This gadget is called a repeatable graph and its definition is chosen in such a way that this gluing-like operation has these properties. We recall the necessary definitions from [50]: consider a graph $G$ and a subset of vertices $N_0 \subset V(G)$. For all $i \geq 1$, define the neighborhoods $N_i := \{v \in V(G) \mid \min_{u \in N_0}(d(u, v)) = i\}$ and let $d$ be the largest integer for which $N_d$ is non-empty. Let $G[S]$ be the graph induced by the vertices in $S$. For integers $\delta$ and $\chi$, we call $G$ repeatable with respect to $\delta$ and $\chi$ if $d \geq 2$ and $G[N_0 \cup N_1] \cong G[N_{d-1} \cup N_d]$ such that the isomorphism maps vertices in $N_0$ to $N_{d-1}$ and vertices in $N_1$ to $N_d$ and $G$ has chromatic number

at most $\chi$ and every vertex in $G$, except for vertices in $N_{0} \cup N_{d}$, has minimum degree at least $\delta$. Fig. 5 shows an example of a repeatable graph with respect to $\delta = 4$ and $\chi = 3$ and the gluing-like operation that was mentioned before.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//600febdd-53aa-4ff7-81e4-f886542efd2b/markdown_2/imgs/img_in_image_box_299_222_923_342.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A03Z%2F-1%2F%2F65a1376492d80c010e10d19b87bd72cb9338bd76c980675fbe35ca610de295ac" alt="Image" width="50%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 5: A repeatable graph with respect to  $ \delta = 4 $ and  $ \chi = 3 $ and a gluing-like operation. The different vertex styles show a proper 3-coloring.</div> </div>


It was shown in [50] that if $G$ is a repeatable graph with respect to $\delta$ and $\chi$ induced by neighborhoods $N_0, N_1, \ldots, N_d$, then $c_{\delta,\chi} \geq \frac{d-1}{|N_0 \cup N_1 \cup \ldots \cup N_{d-2}|}$ (and in fact it is even guaranteed that a repeatable graph must exist for which this inequality becomes an equality). Hence, it is of interest to generate repeatable graphs for which this ratio is large. Consider a proper $\chi$-coloring $c$ of a repeatable graph $G$ with respect to $\delta$ and $\chi$. The following heuristics make this search process easier (for some of these heuristics one can in fact prove that it must hold for every optimal repeatable graph):

• If  $ u, v \in N_{i-1} \cup N_i $ and  $ c(u) \neq c(v) $, then one may assume that  $ uv \in E(G) $,

•  $ d \leq c' $ for some (small) constant  $ c' $,

• for all $i \in \{0, \ldots, d\}$, $|N_i| \leq c''$ for some (small) constant $c'$.

Bearing these heuristics in mind, finding a good repeatable graph naturally lends itself to a dynamic programming approach where one simultaneously searches for a good repeatable graph and a proper $\chi$-coloring $c$ thereof. More precisely, one can define a function $f(s, C_0, C_1, C_{s-1}, C_s)$ to indicate the least order $n$ such that there exists a graph induced by the neighborhoods $N_0, N_1, \ldots, N_{s-1}, N_s$ (where $|N_0 \cup \ldots \cup N_s| = n$) such that the number of colors in each color class of $c$ in $N_i$ is given by $C_i$ ($i \in \{0,1, s-1, s\}$) and every vertex in $N_1 \cup \ldots \cup N_{s-1}$ has degree at least $\delta$. Now $f(s, C_0, C_1, C_{s-1}, C_s)$ can be recursively expressed in terms of $f(s-1, C_0, C_1, C_{s-2}, C_{s-1})$ by iterating over all possibilities for $C_{s-2}$ containing at most $c'$ vertices and adding the appropriate edges as determined by the $\chi$-coloring (the details are described in [50]). By implementing this dynamic programming approach, the following result (among other things) was shown in [50].

Proposition 4.11 ([50]). The following inequality holds:  $ c_{3,16} \geqslant \frac{31}{216} $.

We note that the corresponding repeatable graph has 219 vertices. Further arguments discussed in [50] imply that this yields a counterexample to the following conjecture by Erdős, Pach, Pollack and Tuza [81] in which the upper bound on the chromatic number is replaced by an upper bound on the clique number (in a regime where the conjecture was still open $ ^{2} $):

Conjecture 4.12 ([81]). Let  $ r, \delta \geq 2 $ be fixed integers and let G be a connected graph of order n and minimum degree  $ \delta $.

(i) If G is  $ K_{2r} $-free and  $ \delta $ is a multiple of  $ (r-1)(3r+2) $, then, as  $ n \to \infty $,

 $$ \begin{aligned}diam(G)&\leq\frac{2(r-1)(3r+2)}{(2r^{2}-1)}\cdot\frac{n}{\delta}+O(1)\\=&\left(3-\frac{2}{2r-1}-\frac{1}{(2r-1)(2r^{2}-1)}\right)\frac{n}{\delta}+O(1).\end{aligned} $$ 

(ii) If G is  $ K_{2r+1} $-free and  $ \delta $ is a multiple of 3r-1, then, as  $ n \to \infty $,

 $$ \begin{align*}diam(G)&\leq\frac{3r-1}{r}\cdot\frac{n}{\delta}+O(1)\\&=\left(3-\frac{2}{2r}\right)\frac{n}{\delta}+O(1).\end{align*} $$ 

### 4.4 SAT-based approaches

The satisfiability problem (abbreviated as SAT) asks whether a given Boolean formula can be satisfied by assigning a truth value (true or false) to each variable. It is the first problem for which it was proven that it is NP-complete [143]. Many practical and theoretical problems can be reformulated as SAT problems and this resulted in tremendous research efforts and very effective SAT solvers such as CaDiCaL [22] and Kissat [23]. If a Boolean formula can be satisfied, this can be easily shown by giving a satisfying truth assignment. However, many modern SAT solvers also support proof logging (for example in the DRAT format or a trimmed version thereof based on DRAT-trim [242]). This serves as a proof that a Boolean formula is not satisfiable and can be checked by formally-verified theorem-proving systems such as ACL2, Rocq and Isabelle [66, 153].

We now give two examples of how SAT-based approaches were used in the context of computer-assisted graph theory. The first example is related to Keller's conjecture [145], which at first glance is not immediately related to graph theory. The conjecture states that if the $n$-dimensional Euclidean space is tiled by identical hypercubes, then there are two hypercubes that have an $(n-1)$-dimensional face in common. The conjecture was known to be true for $n \leq 6$ since 1940 [199, 200] and false for $n \geq 8$ since 2002 [165], leaving only the case $n=7$ open. The relationship with graph theory is that the conjecture is false for $n=7$ if and only if at least one of the graphs $G_{7,3}, G_{7,4}$ or $G_{7,6}$ contains a clique of size 128 [28]. Here, $G_{n,s}$ is a Keller graph [64] having vertices $\{0,1,\ldots,2s-1\}^{n}$ and there is an edge between two vertices if and only if they differ in at least two coordinates and they differ by exactly $s$ in at least one coordinate. The authors of [28] showed that none of the three graphs have a clique of size 128 by reducing this problem to a SAT problem and using symmetry-breaking techniques to speed up the search (all the proofs of unsatisfiability combined ended up having a size of 224 gigabytes in the binary DRAT format).

The second example is a SAT-based approach for generating all graphs (up to isomorphism) within certain graph classes. Kirchweger and Szeider [147] recently proposed the SAT Modulo Symmetries framework. An important concept in this framework applied to graph generation is the concept of a partial graph consisting of a set $V$ of vertices and a symmetric function $f(u,v)$ mapping every pair of distinct vertices $u \neq v \in V$ to an element in $\{0,1,2\}$. This function can be thought of as an edge not being present $(f(u,v)=0)$, an edge being present $(f(u,v)=1)$ or an edge being undecided $(f(u,v)=2)$. Hence, graphs are partial graphs in which every pair of

distinct vertices is mapped to either 0 or 1. The property describing the class of graphs to be generated should be encoded as a Boolean formula. The framework then generates the partial graphs using a SAT solver and a symmetry propagator that informs the SAT solver about the lexicographical minimality of the partially generated graphs. In case a partially generated graph is not lexicographically minimal, the Boolean formula for which the SAT solver is trying to find a model is altered to change the search space. Two of the main strengths of this framework are that it leads to a highly extensible graph generator and the framework can also benefit from the proof logging capabilities of the SAT solvers.

### 4.5 Metaheuristics

Metaheuristics [97] offer a set of guidelines to develop heuristic algorithms for combinatorial optimization problems. While metaheuristics typically do not offer any theoretical guarantees, they are the leading paradigm for finding good (not necessarily optimal) solutions for such problems in a short amount of time. Metaheuristics perform a series of operations on solutions in order to find better ones. The nature of these operations gives rise to several different classes of metaheuristics such as constructive metaheuristics, local search-based metaheuristics, population-based metaheuristics and hybrid metaheuristics (see for example the reference work [99]).

We now explain the widely used metaheuristic Variable Neighborhood Search [186] based on the description in [52]. This metaheuristic works with two sets of neighborhood structures  $ N $ and  $ N' $, where  $ N $ will be used in the outer algorithm and  $ N' $ will be used in the inner algorithm (which is called from the outer algorithm). Here, the neighborhoods in  $ N $ are typically large (making exhaustive exploration difficult) and also nested (e.g., the first neighborhood  $ N_1 $ contains all graphs obtained from removing exactly one edge from a graph  $ G $, the second neighborhood  $ N_2 $ contains all graphs obtained from removing exactly two edges from a graph  $ G $ and so on). The neighborhoods in  $ N' $ on the other hand are typically small enough to make complete enumeration feasible. The inner algorithm (shown in Algorithm 1) tries to improve an incumbent solution by consecutively looking at the best neighbor of the incumbent solution in the neighborhood  $ N'_k $ (for increasing  $ k $) until a local optimum is reached and no improvement can be found. The outer algorithm (shown in Algorithm 2) tries to improve an incumbent solution by consecutively looking at a random neighbor in neighborhood  $ N_k $ (for increasing  $ k $). It then calls the inner algorithm starting from this random neighbor. If the new solution improves the incumbent solution, it is replaced and the search is restarted. This process is repeated until a stopping criterion is met (e.g., the time limit is reached).

A prominent example in computer-assisted graph theory that uses a metaheuristic (more precisely, the metaheuristic Variable Neighborhood Search) is the AutoGraphiX system [52]. This system is mainly used in extremal graph theory applications where one tries to find a graph from a given class that minimizes or maximizes a graph invariant. This is done by posing the problem as an unconstrained combinatorial optimization problem (all constraints are moved to the objective function to be optimized by introducing suitable penalty functions for the constraints). The system then tries to find an extremal graph by applying the Variable Neighborhood Search metaheuristic to this unconstrained combinatorial optimization problem. It implements a few standard graph operations as neighborhood structures such as removing an edge, adding an edge and swapping an edge and a non-edge. Apart from finding extremal graphs, the system can also be used to find counterexamples to conjectures of the form  $ A(G) \leq B(G) $ (where  $ A(G) $ and  $ B(G) $ are graph invariants). It can do this by trying to find a graph that

Algorithm 1 variableNeighborhoodLocalSearch(Solution x, Integer k_{max}, Set of k_{max} neighborhood structures N')

1: k ← 1
2: improved ← false
3: while  $ k \leq k'_{max} $ do
4:     x'' ← bestSolutionFrom( $ N_k'(x') $)
5:     if x'' is better than x' then
6:         x' ← x''
7:         improved ← true
8:     end if
9:     k ← k + 1
10:     if k > k'_{max} and improved = true then
11:         k ← 1
12:         improved ← false
13:     end if
14: end while
15: return x'

Algorithm 2 variableNeighborhoodSearch(Integer k_{max}, Set of k_{max} neighborhood structures N, Integer k'_{max}, Set of k'_{max} neighborhood structures N')

1: x ← getInitialSolution()
2: while Stopping criterion not met do
3:     k ← 1
4:     while k ≤ k_{max} do
5:         x' ← randomSolutionFrom( $ N_k(x) $)
6:         x'' ← variableNeighborhoodLocalSearch( $ x' $, k'_{max}, N')
7:         if x'' is better than x then
8:             x ← x''
9:                 k ← 1
10:                 else
11:                     k ← k + 1
12:                     end if
13:     end while
14: end while
15: return x

maximizes  $ A(G) - B(G) $ or it can be used to formulate new conjectures of this form. This system was later also updated to the AutoGraphiX2 system [9] in which several modifications were made (e.g., by using a different local search strategy in the inner algorithm) and to the AutoGraphiX3 system [51] (which, for example, supports multi-objective optimization). Among others, these systems have been used to disprove conjectures of the automated conjecture making system Graffiti [90, 125] and study extremal graph theory problems involving the largest eigenvalue of the adjacency matrix of a graph [8], the algebraic connectivity [18] and the irregularity [126].

Another example in which metaheuristics were effectively used is the paper by Exoo [84] in which he used the metaheuristics Simulated Annealing [148] and Tabu Search [98] to prove the following bound on the classical two-color Ramsey number  $ R(4,6) $:

Proposition 4.13 ([84]). The following inequality holds:  $ R(4,6) \geqslant 36 $.

Using the notation of Section 4.2, we have  $ R(K_4, K_6) \geq 36 $. This is proven by finding a graph on 35 vertices that does not contain  $ K_4 $ as a subgraph nor an independent set of size 6. A straightforward choice to model this as a combinatorial optimization problem would be to try to find a graph on 35 vertices that minimizes the number of subgraphs isomorphic to  $ K_4 $ plus the number of subgraphs isomorphic to  $ 6K_1 $. However, this paper illustrates that sometimes it is worth using a surrogate function as objective function: a function that does not directly measure the objective that one is interested in, but rather a slight variation, thereby driving the search away from known parts of the search space. For the  $ R(4,6) $ case, this was achieved in one of the approaches discussed in [84] by adding a term to the objective function such that one tries to maximize the number of induced copies of the four-vertex path  $ P_4 $.

### 4.6 Approaches based on machine learning

Given that machine learning has been widely adopted in almost all scientific disciplines, it is not surprising to see that it also has applications in computer-assisted graph theory. One popular paradigm in machine learning is reinforcement learning [226]. In this paradigm, an algorithm is able to interact with an environment by taking actions from a given set called the action space. Each time an action is taken, the state of the environment changes and after taking sufficiently many actions, a reward is received. The goal for the algorithm is to learn which actions should be taken given the state of the environment in order to maximize the cumulative reward. Hence, the performance of the algorithm improves over time.

An example of a reinforcement learning algorithm is the deep cross-entropy method. This algorithm was used in [238] to find counterexamples to several open conjectures in graph theory. The deep cross-entropy method uses a neural network that receives as input a state and outputs a probability distribution representing the likelihood of each possible action to be taken in the current state. Here, a graph on $n$ vertices can be encoded as a string consisting of $\frac{n(n-1)}{2}$ characters that can be 0 or 1. Each character corresponds to a pair of distinct vertices for which an edge is not present (0) or present (1). In the case of [238], the goal is to predict each of the $\frac{n(n-1)}{2}$ characters one by one such that the graph corresponding to the final encoding represents a counterexample to a conjecture. This is achieved by giving as input to the neural network a state that represents the first $k-1$ characters that were already predicted and a vector representing that the neural network currently has to predict character $k$. The output should represent a probability distribution that character $k$ should become a 0 or 1 (i.e., an action represents the decision to be made for character $k$). After all $\frac{n(n-1)}{2}$ characters have been predicted by sampling from the probability distributions, the neural network receives feedback by means of a reward function. This reward function should reflect how close the graph from the output is to being a counterexample. The algorithm operates by repeatedly generating $N$ graphs using the current weights of the neural network and then selecting the top $x\%$ of these graphs (where $N$ and $x$ are parameters) and updating the weights of the neural network in such a way that these graphs are more likely to be generated in the future. Therefore, the algorithm gradually improves over time and can effectively learn to generate graphs that are (close to being) counterexamples. The interested reader is referred to [155] for a deeper treatment of neural networks and the deep cross-entropy method.

We now discuss a conjecture by Aouchiche and Hansen [10] that was disproved in this way. Let $G$ be a graph with vertices $\{v_1, v_2, \ldots, v_n\}$, let $C$ be its distance matrix (i.e., $C_{i,j}$ is equal

to the distance  $ d(v_i, v_j) $ between  $ v_i $ and  $ v_j $ in  $ G $) and let  $ \hat{\sigma}_1 \geqslant \hat{\sigma}_2 \geqslant \ldots \geqslant \hat{\sigma}_n $ be the eigenvalues of this distance matrix  $ C $. Let the proximity  $ \pi(G) = \frac{1}{n-1} \cdot \min_{v \in V(G)} \sum_{w \in V(G)} d(v, w) $ and let  $ D = \max_{v, w \in V(G)} d(v, w) $ be the diameter of  $ G $. Aouchiche and Hansen [10] made the following conjecture:

Conjecture 4.14 ([10]). Let $G$ be a connected graph on $n \geq 4$ vertices with diameter $D$, proximity $\pi(G)$ and eigenvalues of the distance matrix $\partial_1 \geq \partial_2 \geq \ldots \geq \partial_n$. Then:

 $$ \begin{array}{r}{\pi(G)+\partial_{\lfloor\frac{2D}{3}\rfloor}>0.}\end{array} $$ 

This suggests to use $\pi(G) + \widehat{c}_{[2D]}$ as reward function (or -1 multiplied by this expression, depending on the precise implementation). After running the deep cross-entropy method for a few days using $n = 30$ and the previously mentioned reward function, Wagner [238] reports that the best graph that was found (see Fig. 6) has $\pi(G) + \widehat{c}_{[2D]}$ $\approx 0.4$. While this graph is not directly a counterexample, its structure gives a good idea of what a potential counterexample could look like.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//f97ba61b-a0cc-490c-bfba-b491e8a9a00c/markdown_3/imgs/img_in_image_box_191_575_1032_814.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A02Z%2F-1%2F%2F60497f7f0ec0e2ad529763d35547668d30e1acbc81164ba90a7e99738b6e0774" alt="Image" width="68%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 6: A graph  $ G $ on 30 vertices for which  $ \pi(G) + \partial_{\lfloor\frac{2D}{3}\rfloor} \approx 0.4 $.</div> </div>


Wagner [238] showed that this intuition is indeed correct: by taking a path on 13 vertices and appending 190 pendant vertices to the vertex at distance 4 from one end on this path, one obtains a counterexample to Conjecture 4.14.

In this subsection, we also feel compelled to draw the reader's attention to the recent successes of large language models. These are neural networks that receive text-based input and also output text. This text can for example represent natural language or code in a programming language. Although we are not aware of any breakthrough results in graph theory being achieved by these models, they have led to new discoveries in disciplines similar to graph theory such as combinatorics (and in fact many other areas of mathematics) and we believe that it is just a matter of time before such models also lead to important new results in graph theory. We now give two examples of combinatorial results.

The cap set problem [118] is concerned with finding the largest set of vectors in  $ \mathbb{Z}_3^n $ such that no three vectors sum to zero. The authors of [216] proposed FunSearch: a procedure that combines evolutionary computation and large language models to write increasingly better code. Among other things, FunSearch generated code that outputs a set of 512 vectors in  $ \mathbb{Z}_3^8 $ such that no three vectors sum to zero, thereby improving the previously best known lower bound. Similarly, the authors of [193] proposed AlphaEvolve, which substantially enhances FunSearch in several ways. For example, AlphaEvolve can generate code from any programming language whereas FunSearch is focused on Python. AlphaEvolve generated code that was able to output a step function that led to an improved upper bound for Erdős's minimum overlap problem [78].

## 5 New results by elementary means using computer-assisted graph theory

One aim of this survey is to promote the use of computer-assisted graph theory since we feel that it is currently underused in the literature. While we discussed several advanced techniques in the previous part of the survey, we now conclude by demonstrating that some gaps in the literature can be filled quite easily using a computer-assisted graph theory approach. All results in this section were obtained by very elementary means, requiring minimal effort, thanks to the common practice of researchers in computer-assisted graph theory to make their programs publicly available. This allows other researchers to benefit from advanced tools that often require years to develop and refine. $ ^{3} $

### 5.1 Small independence number of triangle-free graphs with given maximum degree

In this subsection, we are interested in the question how small the independence number  $ \alpha(G) $ (i.e., the size of a maximum independent set in  $ G $) can be for a triangle-free graph  $ G $ with maximum degree  $ \Delta $ compared to the order of  $ G $. More precisely, we are interested in determining the following:

 $$ i(\Delta):=\operatorname*{i n f}\Big\{\frac{\alpha(G)}{n}\mid G{\mathrm{~i s~a~t r i a n g l e-f r e e~g r a p h~o n~}}n{\mathrm{~v e r t i c e s~w i t h~m a x i m u m~d e g r e e~a t~m o s t~}}\Delta\Big\}. $$ 

This quantity has received much attention in the literature. Staton [224] proved that  $ i(3) \geq \frac{5}{14} \approx 0.357 $, Jones [138] proved that  $ i(4) \geq \frac{4}{13} \approx 0.307 $ and Shearer [220] proved that  $ i(5) \geq \frac{593}{2210} \approx 0.268 $. For  $ i(3) $ and  $ i(4) $ it is known that these bounds are best possible due to the graphs shown in Fig. 7, whereas for  $ i(5) $ the best upper bound is  $ i(5) \leq \frac{6}{20} = 0.3 $ due to Pirot and Sereni [202] (the corresponding graph is shown on the left of Fig. 8).

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//e3593e20-5629-4479-b87b-c7a52e2b98ef/markdown_0/imgs/img_in_image_box_244_946_979_1302.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A01Z%2F-1%2F%2Faa54761e7790908a13aff03463641dad6927072257e75426794ff3f078c7151b" alt="Image" width="60%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 7: Two graphs showing that  $ i(3) \leq \frac{5}{14} \approx 0.357 $ (left) and  $ i(4) \leq \frac{4}{13} \approx 0.307 $ (right). The circles indicate a maximum independent set.</div> </div>


However, it turns out that it is quite easy to achieve a better upper bound for  $ i(5) $ using the database House of Graphs [62] by searching for triangle-free graphs  $ G $ on  $ n $ vertices of maximum degree 5 for which  $ \frac{\alpha(G)}{n} < 0.3 $. More precisely, there exists a minimal Ramsey graph [110] that was uploaded to the House of Graphs in 2012 (see the right side of Fig. 8 or https://houseofgraphs.org/graphs/6540) from which it follows that  $ i(5) \leq \frac{8}{28} \approx 0.286 $. This perfectly illustrates the idea behind this database that many graphs that are important for one problem are also important for other problems.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//e3593e20-5629-4479-b87b-c7a52e2b98ef/markdown_1/imgs/img_in_image_box_240_345_985_709.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A01Z%2F-1%2F%2Fd1a6e7ebfc56c74f8449e11f3ad4f7b650acd6c59b6d6515cc56cc622a3086a2" alt="Image" width="60%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 8: Two graphs showing that  $ i(5) \leq \frac{6}{20} = 0.3 $ (left) and  $ i(5) \leq \frac{8}{28} \approx 0.286 $ (right). The circles indicate a maximum independent set.</div> </div>


### 5.2 Planar graphical degree sequences

A sequence of $n$ integers $\mathbf{d} = (d_1, d_2, \ldots, d_n)$ is called graphical if there exists a graph having degree sequence $\mathbf{d}$. Likewise, a graphical sequence $\mathbf{d}$ is called planar graphical if there exists a planar graph having degree sequence $\mathbf{d}$ (recall that we only deal with simple graphs). We will always assume that $d_1 \geq d_2 \geq \ldots \geq d_n$ and will use the shorthand notation $a^bc^d \ldots$ for a sequence consisting of $b$ repetitions of $a$, followed by $d$ repetitions of $c$ and so on. The Erdős–Gallai theorem [80] states that $\mathbf{d}$ is graphical if and only if $\sum_{i=1}^n d_i$ is even and for every $k \in \{1, 2, \ldots, n\}$ we have $\sum_{i=1}^k d_i \leq k(k-1) + \sum_{i=k+1}^n \min(d_i, k)$. The complete characterization of which degree sequences are planar graphical is harder than for graphical sequences and there are many partial results, but no complete characterization yet.

Due to Euler's theorem, we have  $ \sum_{i=1}^{n} d_{i} \leqslant 6n - 12 $ for any planar graphical sequence. We call a planar graphical sequence maximal if  $ \sum_{i=1}^{n} d_{i} = 6n - 12 $ and we call it a k-sequence if  $ d_{1} - d_{n} = k $. Schmeichel and Hakimi [218] established the following result:

Theorem 5.1 ([218]). Every graphical non-maximal 2-sequence is planar graphical except for  $ 4^{5}2^{1}, 5^{11}3^{1}, 5^{5}3^{3}, 7^{1}5^{15}, 6^{n-7}4^{7} $ for n > 7, and possibly the following cases:  $ 5^{13}3^{1}, 7^{1}5^{17}, 7^{3}5^{17} $.

Hence, this leaves 3 unresolved cases and Schmeichel and Hakimi made the following conjecture [218]:

Conjecture 5.2 ([218]). The sequences  $ 5^{13}3^{1} $,  $ 7^{1}5^{17} $ and  $ 7^{3}5^{17} $ are not planar graphical.

Fanelli [92] was later able to show that the sequences  $ 5^{13}3^{1} $ and  $ 7^{1}5^{17} $ are indeed not planar graphical, but was unable to solve the last missing case  $ 7^{3}5^{17} $. Up until now, this last case remained open (see for example [16]).

Using the graph generator plantri [42, 43, 44, 234], however, it is quite easy to show that  $ 7^{3}5^{17} $ is not planar graphical, thereby proving the last missing case of the Schmeichel-Hakimi conjecture. More precisely, generating all planar graphs on 20 vertices would likely be too slow, but if there exists a planar graph G with degree sequence  $ 7^{3}5^{17} $, then there exists a planar triangulation  $ G' $ on 20 vertices such that G can be obtained by removing an edge from  $ G'' $ (since  $ 3 \cdot 7 + 17 \cdot 5 = 106 = 6 \cdot 20 - 14 $). Generating the planar triangulations using plantri, removing one edge in all possible ways and then checking the degree sequences yields the result in a matter of minutes.

#### Acknowledgements

The author is supported by a Postdoctoral Fellowship of the Research Foundation Flanders (FWO) with grant number 1222524N. The author is grateful to Jan Goedgebeur and Brendan D. McKay for several discussions and suggestions that led to an improved presentation of this survey.

## References

[1] S. N. Afzaly. Generation of graph classes with efficient isomorph rejection. PhD thesis, 2016.

[2] R. E. Aldred, B. D. McKay, and N. C. Wormald. Small hypohamiltonian graphs. Journal of Combinatorial Mathematics and Combinatorial Computing, 23:143–152, 1997.

[3] I. Althöfer, J. K. Haugland, K. Scherer, F. Schneider, and N. Van Cleemput. Alternating plane graphs. Ars Mathematica Contemporanea, 8(2):337–363, 2015.

[4] M. Anders and P. Schweitzer. Engineering a fast probabilistic isomorphism test. In 2021 Proceedings of the Workshop on Algorithm Engineering and Experiments (ALENEX), pages 73–84. SIAM, 2021.

[5] M. Anders and P. Schweitzer. Parallel Computation of Combinatorial Symmetries. In P. Mutzel, R. Pagh, and G. Herman, editors, 29th Annual European Symposium on Algorithms (ESA 2021), volume 204 of Leibniz International Proceedings in Informatics (LIPIcs), pages 6:1–6:18, Dagstuhl, Germany, 2021. Schloss Dagstuhl – Leibniz-Zentrum für Informatik.

[6] M. Anders and P. Schweitzer. Search Problems in Trees with Symmetries: Near Optimal Traversal Strategies for Individualization-Refinement Algorithms. In N. Bansal, E. Merelli, and J. Worrell, editors, 48th International Colloquium on Automata, Languages, and Programming (ICALP 2021), volume 198 of Leibniz International Proceedings in Informatics (LIPIcs), pages 16:1–16:21, Dagstuhl, Germany, 2021. Schloss Dagstuhl – Leibniz-Zentrum für Informatik.

[7] V. Angeltveit and B. D. McKay.  $ R(5,5) \leq 46 $. arXiv preprint arXiv:2409.15709, 2024.

[8] M. Aouchiche, F. K. Bell, D. Cvetković, P. Hansen, P. Rowlinson, S. K. Simić, and D. Stevanović. Variable neighborhood search for extremal graphs. 16. Some conjectures related to the largest eigenvalue of a graph. European Journal of Operational Research, 191(3):661–676, 2008.

[9] M. Aouchiche, J.-M. Bonnefoy, A. Fidahoussen, G. Caporossi, P. Hansen, L. Hiesse, J. Lacheré, and A. Monhait. Variable neighborhood search for extremal graphs 14: the AutoGraphiX 2 system. In Global optimization: from theory to implementation, pages 281–310. Springer, 2006.

[10] M. Aouchiche and P. Hansen. Proximity, remoteness and distance eigenvalues of a graph. Discrete Applied Mathematics, 213:17–25, 2016.

[11] K. Appel and W. Haken. Every planar map is four colorable. Part I: Discharging. Illinois Journal of Mathematics, 21(3):429–490, 1977.

[12] K. Appel and W. Haken. Every planar map is four colorable, volume 98. American Mathematical Society, 1989.

[13] K. Appel, W. Haken, and J. Koch. Every planar map is four colorable. Part II: Reducibility. Illinois Journal of Mathematics, 21(3):491–567, 1977.

[14] L. Babai, D. Y. Grigoryev, and D. M. Mount. Isomorphism of graphs with bounded eigenvalue multiplicity. In Proceedings of the fourteenth annual ACM Symposium on Theory of Computing, pages 310–324, 1982.

[15] J. Balogh, P. Hu, B. Lidicky, F. Pfender, J. Volec, and M. Young. Rainbow triangles in three-colored graphs. Journal of Combinatorial Theory, Series B, 126:83–113, 2017.

[16] A. Bar-Noy, T. Böhnlein, D. Peleg, Y. Ran, and D. Rawitz. Sparse graphic degree sequences have planar realizations. In 49th International Symposium on Mathematical Foundations of Computer Science (MFCS 2024), pages 18:1–18:17. Schloss Dagstuhl-Leibniz-Zentrum für Informatik, 2024.

[17] A.-L. Barabási. Network science. Philosophical Transactions of the Royal Society A: Mathematical, Physical and Engineering Sciences, 371(1987):20120375, 2013.

[18] S. Belhaiza, N. M. M. de Abreu, P. Hansen, and C. S. Oliveira. Variable neighborhood search for extremal graphs. XI. Bounds on algebraic connectivity. In Graph Theory and Combinatorial Optimization, pages 1–16. Springer, 2005.

[19] R. Bellman. The theory of dynamic programming. Bulletin of the American Mathematical Society, 60(6):503–515, 1954.

[20] K. Berčič and J. Vidali. DiscreteZOO: A Fingerprint Database of Discrete Objects. Mathematics in Computer Science, 14(3):559–575, 2020. Available at https://discretezoo.xyz/.

[21] D. Bertsimas and J. N. Tsitsiklis. Introduction to Linear Optimization. Athena Scientific, 1997.

[22] A. Biere. CaDiCaL, Lingeling, Plingeling, Treengeling and YalSAT Entering the SAT competition 2018. Proceedings of SAT Competition - Solver and Benchmark Descriptions, pages 13–14, 2018.

[23] A. Biere, K. Fazekas, M. Fleury, and M. Heisinger. CaDiCaL, Kissat, Paracooba, Plingeling and Treengeling Entering the SAT competition 2020. Proceedings of SAT Competition Solver and Benchmark Descriptions, pages 51–53, 2020.

[24] A. Birkinshaw, P. W. Fowler, J. Goedgebeur, and J. Jooken. On graphs isomorphic with their conduction graph. MATCH Commun. Math. Comput. Chem., 93:379–413, 2025.

[25] J. R. Blair and B. Peyton. An introduction to chordal graphs and clique trees. In Graph Theory and Sparse Matrix Computation, pages 1–29. Springer, 1993.

[26] H. L. Bodlaender. Polynomial algorithms for graph isomorphism and chromatic index on partial k-trees. Journal of Algorithms, 11(4):631–643, 1990.

[27] N. Bousquet, Q. Deschamps, L. de Meyer, and T. Pierron. Square coloring planar graphs with automatic discharging. SIAM Journal on Discrete Mathematics, 38(1):504–528, 2024.

[28] J. Brakensiek, M. J. H. Heule, J. Mackey, and D. Narváez. The resolution of Keller's conjecture. Journal of Automated Reasoning, 66(3):277–300, 2022.

[29] S. Brandt, G. Brinkmann, and T. Harmuth. All Ramsey numbers  $ R(K_{3}, G) $ for connected graphs of order 9. Electronic Journal of Combinatorics, 5:R7, 1998.

[30] S. Brandt, G. Brinkmann, and T. Harmuth. The generation of maximal triangle-free graphs. Graphs and Combinatorics, 16:149–157, 2000.

[31] G. Brinkmann. Fast generation of cubic graphs. Journal of Graph Theory, 23(2):139–149, 1996.

[32] G. Brinkmann. Isomorphism rejection in structure generation programs. Discrete Mathematical Chemistry, DIMACS Series in Discrete Mathematics and Theoretical Computer Science, 51:25–38, 2000.

[33] G. Brinkmann. Generating maps on oriented surfaces using the homomorphism principle. Discrete & Computational Geometry, pages 1–11, 2025.

[34] G. Brinkmann, K. Coolsæt, J. Goedgebeur, and H. Mélot. House of Graphs: a database of interesting graphs. Discrete Applied Mathematics, 161(1-2):311–314, 2013. Available at https://houseofgraphs.org/.

[35] G. Brinkmann and A. W. Dress. A constructive enumeration of fullerenes. Journal of Algorithms, 23(2):345–358, 1997.

[36] G. Brinkmann, O. D. Friedrichs, S. Lisken, A. Peeters, and N. Van Cleemput. CaGe – a virtual environment for studying some special classes of plane graphs – an update. MATCH Commun. Math. Comput. Chem, 63(3):533–552, 2010.

[37] G. Brinkmann, J. Goedgebeur, J. Hägglund, and K. Markström. Generation and properties of snarks. Journal of Combinatorial Theory, Series B, 103(4):468–488, 2013.

[38] G. Brinkmann, J. Goedgebeur, and B. D. McKay. Generation of cubic graphs. Discrete Mathematics & Theoretical Computer Science, 13(2), 2011.

[39] G. Brinkmann, J. Goedgebeur, and B. D. McKay. The generation of fullerenes. Journal of Chemical Information and Modeling, 52(11):2910–2918, 2012.

[40] G. Brinkmann, J. Goedgebeur, and B. D. McKay. The minimality of the Georges-Kelmans graph. Mathematics of Computation, 91(335):1483–1500, 2022.

[41] G. Brinkmann, J. Goedgebeur, and J. C. Schlage-Puchta. Ramsey numbers  $ R(K_{3}, G) $ for graphs of order 10. Electronic Journal of Combinatorics, 19:P36, 2012.

[42] G. Brinkmann, S. Greenberg, C. Greenhill, B. D. McKay, R. Thomas, and P. Wollan. Generation of simple quadrangulations of the sphere. Discrete Mathematics, 305(1-3):33–54, 2005.

[43] G. Brinkmann and B. D. McKay. Construction of planar triangulations with minimum degree 5. Discrete Mathematics, 301(2-3):147–163, 2005.

[44] G. Brinkmann and B. D. McKay. Fast generation of planar graphs. MATCH Commun. Math. Comput. Chem., pages 323–357, 2007.

[45] G. Brinkmann, B. D. McKay, and C. Saager. The smallest cubic graphs of girth nine. Combinatorics, Probability and Computing, 4(4):317–329, 1995.

[46] G. Brinkmann and N. Van Cleemput. Classification and generation of nanocones. Discrete Applied Mathematics, 159(15):1528–1539, 2011.

[47] A. E. Brouwer. Dataset of strongly regular graphs. URL: https://aeb.win.tue.nl/graphs/srg/srgtab.html (accessed 2025-08-08).

[48] A. E. Brouwer and H. Van Maldeghem. Strongly regular graphs, volume 182. Cambridge University Press, 2022.

[49] S. Cambie and J. Jooken. Counterexamples to conjectures on the occupancy fraction of graphs. Mathematics of Computation, 2025. To appear.

[50] S. Cambie and J. Jooken. Sharp results for the Erdős, Pach, Pollack and Tuza problem. arXiv preprint arXiv:2502.08626, 2025.

[51] G. Caporossi. Variable neighborhood search for extremal vertices: The AutoGraphiX-III system. Computers & Operations Research, 78:431–438, 2017.

[52] G. Caporossi and P. Hansen. Variable neighborhood search for extremal graphs: 1 The AutoGraphiX system. Discrete Mathematics, 212:29–44, 2000.

[53] K. Cattell, F. Ruskey, J. Sawada, M. Serra, and C. R. Miers. Fast algorithms to generate necklaces, unlabeled necklaces, and irreducible polynomials over GF(2). Journal of Algorithms, 37(2):267–282, 2000.

[54] M. Chudnovsky, N. Robertson, P. Seymour, and R. Thomas. The strong perfect graph theorem. Annals of Mathematics, pages 51–229, 2006.

[55] V. Chvátal. Linear programming. Macmillan, 1983.

[56] Computational Algebra Group, University of Sydney. Magma Computational Algebra System. URL: https://magma.maths.usyd.edu.au/magma/ (accessed 2025-08-08).

[57] M. Conder. Combinatorial data. URL: https://www.math.auckland.ac.nz/~conder/ (accessed 2025-08-08).

[58] M. Conder and P. Dobcsanyi. Trivalent symmetric graphs on up to 768 vertices. Journal of Combinatorial Mathematics and Combinatorial Computing, 40:41–64, 2002.

[59] M. Conder, A. Malnič, D. Marušič, and P. Potočnik. A census of semisymmetric cubic graphs on up to 768 vertices. Journal of Algebraic Combinatorics, 23:255–294, 2006.

[60] M. Conder and P. Potočnik. Edge-transitive cubic graphs: Cataloguing and Enumeration. arXiv preprint arXiv:2502.02250, 2025.

[61] K. Coolsaeet, J. Degraer, and E. Spence. The strongly regular (45, 12, 3, 3) graphs. Electronic Journal of Combinatorics, 13:R32, 2006.

[62] K. Coolsæt, S. D'hondt, and J. Goedgebeur. House of Graphs 2.0: A database of interesting graphs and more. Discrete Appl. Math., 325:97–107, 2023. Available at https://houseofgraphs.org/.

[63] K. Coolsaet, P. W. Fowler, and J. Goedgebeur. Generation and properties of of nut graphs. MATCH Commun. Math. Comput. Chem., pages 423–444, 2018.

[64] K. Corrádi and S. Szabó. A combinatorial approach for Keller's conjecture. Periodica Mathematica Hungarica, 21(2):95–100, 1990.

[65] D. W. Cranston and D. B. West. An introduction to the discharging method via graph coloring. Discrete Mathematics, 340(4):766–793, 2017.

[66] L. Cruz-Filipe, M. J. H. Heule, W. A. Hunt Jr, M. Kaufmann, and P. Schneider-Kamp. Efficient certified RAT verification. In International Conference on Automated Deduction, pages 220–236. Springer, 2017.

[67] J. Cummings, D. Král�, F. Pfender, K. Sperfeld, A. Treglown, and M. Young. Monochromatic triangles in three-coloured graphs. Journal of Combinatorial Theory, Series B, 103(4):489–503, 2013.

[68] É. Czabarka, I. Singgih, and L. A. Székely. Counterexamples to a conjecture of Erdős, Pach, Pollack and Tuza. Journal of Combinatorial Theory, Series B, 151:38–45, 2021.

[69] G. B. Dantzig. Linear programming and extensions. 2016.

[70] P. T. Darga, M. H. Liffiton, K. A. Sakallah, and I. L. Markov. Exploiting structure in symmetry detection for CNF. In Proceedings of the 41st Annual Design Automation Conference, pages 530–534, 2004.

[71] P. T. Darga, K. A. Sakallah, and I. L. Markov. Faster symmetry discovery using sparsity of symmetries. In Proceedings of the 45th annual Design Automation Conference, pages 149–154, 2008.

[72] S. Das, H. Huang, J. Ma, H. Naves, and B. Sudakov. A problem of Erdős on the minimum number of k-cliques. Journal of Combinatorial Theory, Series B, 103(3):344–373, 2013.

[73] J. De Silva, K. Heysse, A. Kapilow, A. Schenfisch, and M. Young. Turán numbers of vertex-disjoint cliques in r-partite graphs. Discrete Mathematics, 341(2):492–496, 2018.

[74] G. Devillez, P. Hauweele, and H. Mélot. PHOEG helps to obtain extremal graphs. In Operations Research Proceedings 2018: Selected Papers of the Annual International Conference of the German Operations Research Society (GOR), Brussels, Belgium, September 12-14, 2018, page 251. Springer Nature, 2019. Available at https://phoeg.umons.ac.be/phoeg.

[75] R. Diestel. Graph Theory. Springer-Verslag, 6th edition, 2025. Electronic edition available at http://diestel-graph-theory.com/.

[76] M. J. Dinneen and P. R. Hafner. New results for the degree/diameter problem. Networks, 24(7):359–367, 1994.

[77] T. Ekim, M. Shalom, and M. A. Yirik. Generation of weighted trees, block trees and block graphs. arXiv preprint arXiv:2401.09764, 2024.

[78] P. Erdős. Some remarks on number theory. Riveon Lematematiką, 9:45–48, 1955.

[79] P. Erdős. On some problems in graph theory, combinatorial analysis and combinatorial number theory. In Graph Theory and Combinatorics, Proc. Conf. Hon. P. Erdős, Cambridge, 1983, pages 1–17, 1984.

[80] P. Erdős and T. Gallai. Graphs with prescribed degrees of vertices. Matematikai Lapok, 11:264–274, 1960.

[81] P. Erdős, J. Pach, R. Pollack, and Z. Tuza. Radius, diameter, and minimum degree. Journal of Combinatorial Theory, Series B, 47(1):73–79, 1989.

[82] G. Exoo. A family of graphs and the degree/diameter problem. Journal of Graph Theory, 37(2):118–124, 2001.

[83] G. Exoo. Voltage graphs, group presentations and cages. Electronic Journal of Combinatorics, 11(1):N2, 2004.

[84] G. Exoo. On the Ramsey number  $ R(4,6) $. Electronic Journal of Combinatorics, 19:P66, 2012.

[85] G. Exoo and R. Jajcay. Dynamic cage survey. Electronic Journal of Combinatorics, DS16–Jul, 2012.

[86] G. Exoo, T. Kolokolnikov, J. Janssen, and T. Salamon. Attainable bounds for algebraic connectivity and maximally connected regular graphs. Journal of Graph Theory, 107(3):522–549, 2024.

[87] G. Exoo, B. D. McKay, W. Myrvold, and J. Nadon. Computational determination of (3,11) and (4,7) cages. Journal of Discrete Algorithms, 9(2):166–169, 2011.

[88] L. C. Eze, R. Jajcay, and J. Jooken. On  $ (k,g) $-graphs without  $ (g+1) $-cycles. Applied Mathematics and Computation, 508:129645, 2026.

[89] I. Fabrici, T. Madaras, M. Timková, N. Van Cleemput, and C. T. Zamfirescu. Non-hamiltonian graphs in which every edge-contracted subgraph is hamiltonian. Applied Mathematics and Computation, 392:125714, 2021.

[90] S. Fajtlowicz. On conjectures of Graffiti. In Annals of Discrete Mathematics, volume 38, pages 113–118. Elsevier, 1988.

[91] G. Fan and A. Raspaud. Fulkerson's conjecture and circuit covers. Journal of Combinatorial Theory, Series B, 61(1):133–138, 1994.

[92] S. Fanelli. An unresolved conjecture on nonmaximal planar graphical sequences. Discrete Mathematics, 36(1):109–112, 1981.

[93] I. A. Faradžev. Generation of nonisomorphic graphs with a given degree sequence. Algorithmic Studies in Combinatorics, pages 11–19, 1978.

[94] F. Franchetti, S. Kral, J. Lorenz, and C. W. Ueberhuber. Efficient utilization of SIMD extensions. Proceedings of the IEEE, 93(2):409–425, 2005.

[95] D. R. Fulkerson. Blocking and anti-blocking pairs of polyhedra. Mathematical Programming, 1:168–194, 1971.

[96] I. García-Marco and K. Knauer. Coloring minimal Cayley graphs. European Journal of Combinatorics, 125:104108, 2025.

[97] F. W. Glover. Future paths for integer programming and links to artificial intelligence. Computers & Operations Research, 13(5):533–549, 1986.

[98] F. W. Glover. Tabu search-part I. ORSA Journal on computing, 1(3):190–206, 1989.

[99] F. W. Glover and G. A. Kochenberger. Handbook of metaheuristics, volume 57. Springer Science & Business Media, 2003.

[100] W. Goddard, M. A. Henning, and O. R. Oellermann. Bipartite Ramsey numbers and Zarankiewicz numbers. Discrete Mathematics, 219(1-3):85–95, 2000.

[101] J. Goedgebeur. On minimal triangle-free 6-chromatic graphs. Journal of Graph Theory, 93(1):34–48, 2020.

[102] J. Goedgebeur and J. Jooken. Exhaustive generation of edge-girth-regular graphs. Experimental Mathematics, pages 1–13, 2025.

[103] J. Goedgebeur, J. Jooken, O.-H. S. Lo, B. Seamone, and C. T. Zamfirescu. Few hamiltonian cycles in graphs with one or two vertex degrees. Mathematics of Computation, 93(350):3059–3082, 2024.

[104] J. Goedgebeur, J. Jooken, K. Okrasa, P. Rzązewski, and O. Schaudt. Minimal Obstructions to  $ C_{5} $-Coloring in Hereditary Graph Classes. In R. Králović and A. Kučera, editors, 49th International Symposium on Mathematical Foundations of Computer Science (MFCS 2024), volume 306 of Leibniz International Proceedings in Informatics (LIPIcs), pages 55:1–55:15, Dagstuhl, Germany, 2024. Schloss Dagstuhl – Leibniz-Zentrum für Informatik.

[105] J. Goedgebeur, J. Jooken, and T. Van den Eede. Computational methods for finding bi-regular cages. arXiv preprint arXiv:2411.17351, 2024.

[106] J. Goedgebeur and B. D. McKay. Recursive generation of IPR fullerenes. Journal of Mathematical Chemistry, 53(8):1702–1724, 2015.

[107] J. Goedgebeur, B. Meersman, and C. T. Zamfirescu. Graphs with few hamiltonian cycles. Mathematics of Computation, 89(322):965–991, 2020.

[108] J. Goedgebeur, A. Neyt, and C. T. Zamfirescu. Structural and computational results on platypus graphs. Applied Mathematics and Computation, 386:125491, 2020.

[109] J. Goedgebeur, K. Noguchi, J. Renders, and C. T. Zamfirescu. HIST-critical graphs and Malkevitch's conjecture. arXiv preprint arXiv:2401.04554, 2024.

[110] J. Goedgebeur and S. P. Radziszowski. New computational upper bounds for Ramsey numbers  $ R(3,k) $. Electronic Journal of Combinatorics, 20:P30, 2013.

[111] J. Goedgebeur and J. Renders. Generation of cycle permutation graphs and permutation snarks. In International Conference on Current Trends in Theory and Practice of Computer Science, pages 333–346. Springer, 2025.

[112] J. Goedgebeur, J. Renders, G. Wiener, and C. T. Zamfirescu.  $ K_{2} $-hamiltonian graphs: II. Journal of Graph Theory, 105(4):580–611, 2024.

[113] J. Goedgebeur, J. Renders, and C. T. Zamfirescu. Generation and new infinite families of  $ K_{2} $-hypohamiltonian graphs. Discrete Mathematics, 347(7):113981, 2024.

[114] J. Goedgebeur and O. Schaudt. Exhaustive generation of k-critical H-free graphs. Journal of Graph Theory, 87(2):188–207, 2018.

[115] J. Goedgebeur and C. T. Zamfirescu. Improved bounds for hypohamiltonian graphs. Ars Mathematica Contemporanea, 13:235–257, 2017.

[116] G. Gonthier. The four colour theorem: Engineering of a formal proof. In Asian Symposium on Computer Mathematics, pages 333–333. Springer, 2007.

[117] C. Greenhill. Generating graphs randomly. Surveys in Combinatorics, pages 133–186, 2021.

[118] J. Grochow. New applications of the polynomial method: the cap set conjecture and beyond. Bulletin of the American Mathematical Society, 56(1):29–64, 2019.

[119] R. Grund, A. Kerber, and R. Laue. MOLGEN - ein Computeralgebrasystem für die Konstruktion molekularer Graphen. MATCH Commun. Math. Comput. Chem., 27:87–131, 1992.

[120] A. Grzesik. On the maximum number of five-cycles in a triangle-free graph. Journal of Combinatorial Theory, Series B, 102(5):1061–1066, 2012.

[121] Gurobi Optimization, LLC. Gurobi Optimizer Reference Manual, 2024. Version 11.0.

[122] I. Gutman. Geometric approach to degree-based topological indices: Sombor indices. MATCH Commun. Math. Comput. Chem, 86(1):11–16, 2021.

[123] W. H. Haemers and E. Spence. The pseudo-geometric graphs for generalized quadrangles of order  $ (3,t) $. European Journal of Combinatorics, 22(6):839–845, 2001.

[124] W. H. Haemers and E. Spence. Enumeration of cospectral graphs. European Journal of Combinatorics, 25(2):199–211, 2004.

[125] P. Hansen and G. Caporossi. AutoGraphiX: An Automated System for Finding Conjectures in Graph Theory. Electronic Notes in Discrete Mathematics, 5:158–161, 2000.

[126] P. Hansen and H. Mélot. Variable neighborhood search for extremal graphs. 9. Bounding the irregularity of a graph. DIMACS Series in Discrete Mathematics and Theoretical Computer Science, 69:253, 2005.

[127] H. Hatami, J. Hladký, D. Král', S. Norine, and A. Razborov. On the number of pentagons in triangle-free graphs. Journal of Combinatorial Theory, Series A, 120(3):722–732, 2013.

[128] C. T. Hoàng, B. Moore, D. Recoskie, J. Sawada, and M. Vatshelle. Constructions of k-critical  $ P_{5} $-free graphs. Discrete Applied Mathematics, 182:91–98, 2015.

[129] D. Holt and G. Royle. A census of small transitive groups and vertex-transitive graphs. Journal of Symbolic Computation, 101:51–60, 2020.

[130] House of Graphs. Overview of graph generators and censuses. URL: https://houseofgraphs.org/meta-directory (accessed 2025-08-08).

[131] A. Huck. Reducible configurations for the cycle double cover conjecture. Discrete Applied Mathematics, 99(1-3):71–90, 2000.

[132] IBM Corporation. IBM ILOG CPLEX Optimization Studio, 2023. Version 22.1.

[133] F. Ihringer. Dataset of strongly regular graphs. URL: https://math.ihringer.org/srgs.php (accessed 2025-08-08).

[134] R. Isaacs. Infinite families of nontrivial trivalent graphs which are not Tait colorable. The American Mathematical Monthly, 82(3):221–239, 1975.

[135] F. Jaeger. Nowhere-zero flow problems. In Selected topics in graph theory, 3, pages 71–95. Academic Press, San Diego, CA, 1988.

[136] R. Jajcay, J. Jooken, and I. Porupsánszki. On vertex-girth-regular graphs: (Non-)existence, bounds and enumeration. arXiv preprint arXiv:2408.14557, 2024.

[137] Á. A. Jones, F. Protti, and R. R. Del-Vecchio. Cograph generation with linear delay. Theoretical Computer Science, 713:1–10, 2018.

[138] K. F. Jones. Independence in graphs with maximum degree four. Journal of Combinatorial Theory, Series B, 37(3):254–269, 1984.

[139] T. Junttila and P. Kaski. Engineering an efficient canonical labeling tool for large and sparse graphs. In 2007 Proceedings of the Ninth Workshop on Algorithm Engineering and Experiments (ALENEX), pages 135–149. SIAM, 2007.

[140] T. Junttila and P. Kaski. Conflict propagation and component recursion for canonical labeling. In International Conference on Theory and Practice of Algorithms in (Computer) Systems, pages 151–162. Springer, 2011.

[141] F. Kardoš. A Computer-Assisted Proof of the Barnette-Goodey Conjecture: Not Only Fullerene Graphs Are Hamiltonian. SIAM Journal on Discrete Mathematics, 34(1):62–100, 2020.

[142] N. Karmarkar. A new polynomial-time algorithm for linear programming. In Proceedings of the sixteenth annual ACM Symposium on Theory of Computing, pages 302–311, 1984.

[143] R. M. Karp. Reducibility among combinatorial problems, pages 85–103. New York: Plenum, 1972.

[144] H. Katebi, K. A. Sakallah, and I. L. Markov. Symmetry and satisfiability: An update. In International Conference on Theory and Applications of Satisfiability Testing, pages 113–127. Springer, 2010.

[145] O.-H. Keller. Über die lückenlose Erfüllung des Raumes mit Würfeln. Journal für die reine und angewandte Mathematik, 163:231–248, 1930.

[146] L. G. Khachiyan. Polynomial algorithms in linear programming. USSR Computational Mathematics and Mathematical Physics, 20(1):53–72, 1980.

[147] M. Kirchweger and S. Szeider. SAT Modulo Symmetries for Graph Generation and Enumeration. ACM Transactions on Computational Logic, 25(3):1–30, 2024.

[148] S. Kirkpatrick, C. D. Gelatt Jr, and M. P. Vecchi. Optimization by simulated annealing. Science, 220(4598):671–680, 1983.

[149] D. E. Knuth. The Art of Computer Programming, volume 3. Pearson Education, 1997.

[150] J. Kobler, U. Schöning, and J. Torán. The graph isomorphism problem: its structural complexity. Springer Science & Business Media, 2012.

[151] D. L. Kreher and D. R. Stinson. Combinatorial algorithms: generation, enumeration, and search. ACM SIGACT News, 30(1):33–35, 1999.

[152] H. W. Kroto, J. R. Heath, S. C. O'Brien, R. F. Curl, and R. E. Smalley.  $ C_{60} $: Buckminsterfullerene. Nature, 318(6042):162–163, 1985.

[153] O. Kullmann. On a generalization of extended resolution. Discrete Applied Mathematics, 96:149–176, 1999.

[154] C. W. H. Lam, L. Thiel, and S. Swiercz. The non-existence of finite projective planes of order 10. Canadian Journal of Mathematics, 41(6):1117–1123, 1989.

[155] M. Lapan. Deep Reinforcement Learning Hands-On: Apply modern RL methods to practical problems of chatbots, robotics, discrete optimization, web automation, and more. Packt Publishing Ltd, 2020.

[156] B. Lidický and F. Pfender. Pentagons in triangle-free graphs. European Journal of Combinatorics, 74:85–89, 2018.

[157] B. Lidicky and F. Pfender. Semidefinite programming and Ramsey numbers. SIAM Journal on Discrete Mathematics, 35(4):2328–2344, 2021.

[158] J. L. López-Presa, L. N. Chiroque, and A. Fernández Anta. Novel techniques for automorphism group computation. In International Symposium on Experimental Algorithms, pages 296–307. Springer, 2013.

[159] J. L. López-Presa and A. Fernández Anta. Fast algorithm for graph isomorphism testing. In International Symposium on Experimental Algorithms, pages 221–232. Springer, 2009.

[160] R. Lougee-Heimer. The Common Optimization INterface for Operations Research: Promoting open-source software in the operations research community. IBM Journal of Research and Development, 47(1):57–66, 2003.

[161] L. Lovász. A characterization of perfect graphs. Journal of Combinatorial Theory, Series B, 13(2):95–98, 1972.

[162] E. Loz and J. Širáň. New record graphs in the degree-diameter problem. Australasian Journal of Combinatorics, 41:63, 2008.

[163] E. M. Luks. Isomorphism of graphs of bounded valence can be tested in polynomial time. Journal of Computer and System Sciences, 25(1):42–65, 1982.

[164] E. Máčajová and G. Mazzuocco, Reduction of the Berge-Fulkerson conjecture to cyclically 5-edge-connected snarks. Proceedings of the American Mathematical Society, 148(11):4643–4652, 2020.

[165] J. Mackey. A cube tiling of dimension eight with no facesharing. Discrete & Computational Geometry, 28(2):275–279, 2002.

[166] Maplesoft, a division of Waterloo Maple Inc. Maple. Waterloo, Ontario.

[167] L. R. Matheson and R. E. Tarjan. Dominating sets in planar graphs. European Journal of Combinatorics, 17(6):565–568, 1996.

[168] R. Mathon. A note on the graph isomorphism counting problem. Information Processing Letters, 8(3):131–136, 1979.

[169] D. Mayhew and G. F. Royle. Matroids with nine elements. Journal of Combinatorial Theory, Series B, 98(2):415–431, 2008.

[170] B. D. McKay. Combinatorial data. URL: https://users.cecs.anu.edu.au/~bdm/data/(accessed 2025-08-08).

[171] B. D. McKay. Practical graph isomorphism. Congressus Numerantium, 30:45–87, 1981.

[172] B. D. McKay. Isomorph-free exhaustive generation. Journal of Algorithms, 26(2):306–324, 1998.

[173] B. D. McKay, A. Meynert, and W. Myrvold. Small Latin squares, quasigroups, and loops. Journal of Combinatorial Designs, 15(2):98–119, 2007.

[174] B. D. McKay, W. Myrvold, and J. Nadon. Fast backtracking principles applied to find new cages. In Symposium on Discrete Algorithms (SODA), pages 188–191, 1998.

[175] B. D. McKay and A. Piperno. nauty user guide. URL: https://users.cecs.anu.edu.au/~bdm/nauty/ (accessed 2025-08-08).

[176] B. D. McKay and A. Piperno. Practical graph isomorphism, II. Journal of Symbolic Computation, 60:94–112, 2014.

[177] B. D. McKay and E. Spence. Classification of regular two-graphs on 36 and 38 vertices. Australasian Journal of Combinatorics, 24:293–300, 2001.

[178] B. D. McKay and I. M. Wanless. On the number of Latin squares. Annals of Combinatorics, 9(3):335–344, 2005.

[179] B. D. McKay, M. A. Yirik, and C. Steinbeck. Surge: a fast open-source chemical graph generator. Journal of Cheminformatics, 14(1):24, 2022.

[180] M. Meringer. Regular graphs page. URL: https://www.mathe2.uni-bayreuth.de/markus/reggraphs.html (accessed 2025-08-08).

[181] M. Meringer. Fast generation of regular graphs and construction of cages. Journal of Graph Theory, 30(2):137–146, 1999.

[182] R. Merris. Split graphs. European Journal of Combinatorics, 24(4):413–430, 2003.

[183] G. Miller. Isomorphism testing for graphs of bounded genus. In Proceedings of the twelfth annual ACM Symposium on Theory of Computing, pages 225–235, 1980.

[184] M. Miller and J. Širán. Moore graphs and beyond: A survey of the degree/diameter problem. Electronic Journal of Combinatorics, DS14–May, 2012.

[185] M. Minchenko and I. M. Wanless. Quartic integral Cayley graphs. Ars Mathematica Contemporanea, 8(2), 2015.

[186] N. Mladenović and P. Hansen. Variable neighborhood search. Computers & Operations Research, 24:1097–1100, 1997.

[187] MOSEK ApS. The MOSEK optimization toolbox for Python manual. Version 10.0, 2022. https://docs.mosek.com/.

[188] M. Muzychuk. A solution of the isomorphism problem for circulant graphs. Proceedings of the London Mathematical Society, 88(1):1-41, 2004.

[189] W. Myrvold and J. Woodcock. A large set of torus obstructions and how they were discovered. Electronic Journal of Combinatorics, 25:P1.16, 2018.

[190] J. Nešetril and P. O. De Mendez. Structural properties of sparse graphs. In Building Bridges: Between Mathematics and Computer Science, pages 369–426. Springer, 2008.

[191] N. Nethercote and J. Seward. Valgrind: a framework for heavyweight dynamic binary instrumentation. ACM SIGPLAN Notices, 42(6):89–100, 2007.

[192] T. Nishizeki and N. Chiba. Planar graphs: Theory and Algorithms, volume 32. Elsevier, 1988.

[193] A. Novikov, N. Vü, M. Eisenberger, E. Dupont, P.-S. Huang, A. Z. Wagner, S. Shirobokov, B. Kozlovskii, F. J. Ruiz, A. Mehrabian, M. P. Kumar, A. See, S. Chaudhuri, G. Holland, A. Davies, S. Nowozin, P. Kohli, and M. Balog. AlphaEvolve: A coding agent for scientific and algorithmic discovery. arXiv preprint arXiv:2506.13131, 2025.

[194] OEIS Foundation Inc. Entry A000088 in The On-Line Encyclopedia of Integer Sequences. https://oeis.org/A000088, 2025. Published electronically.

[195] OEIS Foundation Inc. Entry A000109 in The On-Line Encyclopedia of Integer Sequences. https://oeis.org/A000109, 2025. Published electronically.

[196] OEIS Foundation Inc. Entry A000944 in The On-Line Encyclopedia of Integer Sequences. https://oeis.org/A000944, 2025. Published electronically.

[197] OEIS Foundation Inc. Entry A007022 in The On-Line Encyclopedia of Integer Sequences. https://oeis.org/A007022, 2025. Published electronically.

[198] T. Penttila, G. F. Royle, and M. K. Simpson. Hyperovals in the known projective planes of order 16. Journal of Combinatorial Designs, 4(1):59–65, 1996.

[199] O. Perron. Über lückenlose Ausfüllung des n-dimensionalen Raumes durch kongruente Würfel. Mathematische Zeitschrift, 46(1):1–26, 1940.

[200] O. Perron. Über lückenlose Ausfüllung des n-dimensionalen Raumes durch kongruente Würfel. II. Mathematische Zeitschrift, 46(1):161–180, 1940.

[201] A. Piperno. Search space contraction in canonical labeling of graphs. arXiv preprint arXiv:0804.4881, 2008.

[202] F. Pirot and J.-S. Sereni. Fractional chromatic number, maximum degree, and girth. SIAM Journal on Discrete Mathematics, 35(4):2815–2843, 2021.

[203] T. Pisanski, D. Marušič, P. Potočnik, A. Orbanić, B. Horvat, and P. Lukšič. The Encyclopedia of Graphs. URL: http://atlas.gregas.eu (accessed 2025-08-08).

[204] P. Potočnik. Dataset of highly symmetric objects. URL: http://graphsym.net (accessed 2025-08-08).

[205] P. Potočnik. A list of 4-valent 2-arc-transitive graphs and finite faithful amalgams of index (4, 2). European Journal of Combinatorics, 30(5):1323–1336, 2009.

[206] P. Potočnik, P. Spiga, and G. Verret. Cubic vertex-transitive graphs on up to 1280 vertices. Journal of Symbolic Computation, 50:465–477, 2013.

[207] P. Potočnik, P. Spiga, and G. Verret. Bounding the order of the vertex-stabiliser in 3-valent vertex-transitive and 4-valent arc-transitive graphs. Journal of Combinatorial Theory, Series B, 111:148–180, 2015.

[208] P. Potočnik and S. E. Wilson. Recipes for edge-transitive tetravalent graphs. The Art of Discrete and Applied Mathematics, 3(1):#P1.08, 2020.

[209] S. Radziszowski. Small Ramsey numbers. Electronic Journal of Combinatorics, DS1–Jan, 2012.

[210] F. P. Ramsey. On a Problem of Formal Logic. Proceedings of the London Mathematical Society, S2-30(1):264, 1930.

[211] M. Randié. Characterization of molecular branching. Journal of the American Chemical Society, 97(23):6609–6615, 1975.

[212] A. A. Razborov. Flag algebras. The Journal of Symbolic Logic, 72(4):1239–1282, 2007.

[213] R. C. Read. Every one a winner or how to avoid isomorphism search when cataloguing combinatorial configurations. In Annals of Discrete Mathematics, volume 2, pages 107–120. Elsevier, 1978.

[214] C. Reiher. The clique density theorem. Annals of Mathematics, pages 683–707, 2016.

[215] N. Robertson, D. Sanders, P. Seymour, and R. Thomas. The Four-Colour Theorem. Journal of Combinatorial Theory, Series B, 70(1):2–44, 1997.

[216] B. Romera-Paredes, M. Barekatain, A. Novikov, M. Balog, M. P. Kumar, E. Dupont, F. J. R. Ruiz, J. S. Ellenberg, P. Wang, O. Fawzi, P. Kohli, and A. Fawzi. Mathematical discoveries from program search with large language models. Nature, 625(7995):468–475, 2024.

[217] R. A. Rossi and N. K. Ahmed. The network data repository with interactive graph analytics and visualization. In Twenty-Ninth Conference on Artificial Intelligence (AAAI-15), 2015.

[218] E. F. Schmeichel and S. L. Hakimi. On planar graphical degree sequences. SIAM Journal on Applied Mathematics, 32(3):598–609, 1977.

[219] P. D. Seymour. Sums of circuits. In Graph theory and related topics (Proc. Conf., Univ. Waterloo, Waterloo, Ont., 1977), pages 341–355. Academic Press, New York-London, 1979.

[220] J. B. Shearer. A note on the independence number of triangle-free graphs, II. Journal of Combinatorial Theory, Series B, 53(2):300–307, 1991.

[221] J. Sheehan. The multiplicity of hamiltonian circuits in a graph. Recent advances in graph theory (Proc. Second Czechoslovak Sympos., Prague, 1974), Academia, Prague, pages 477–480, 1975.

[222] E. Spence. Combinatorial data. URL: https://www.maths.gla.ac.uk/~es/ (accessed 2025-08-08).

[223] E. Spence. The strongly regular (40, 12, 2, 4) graphs. Electronic Journal of Combinatorics, 7:R22, 2000.

[224] W. Staton. Some Ramsey-type numbers and the independence ratio. Transactions of the American Mathematical Society, 256:353–370, 1979.

[225] T. Sulanke. Generating maps on surfaces. Discrete & Computational Geometry, 57(2):335–356, 2017.

[226] R. S. Sutton and A. G. Barto. Reinforcement learning: An introduction, volume 1. MIT press Cambridge, 1998.

[227] G. Szekeres. Polyhedral decompositions of cubic graphs. Bulletin of the Australian Mathematical Society, 8:367–387, 1973.

[228] P. Taylor. Halin graphs. URL: https://cheddarmonk.org/maths/halin_graphs/ (accessed 2025-08-08).

[229] G. Tener and N. Deo. Efficient isomorphism of Miyazaki graphs. In 39th Southeastern International Conference on Combinatorics, Graph Theory, and Computing, 2008.

[230] The GAP Group. Groups, Algorithms, and Programming. URL: http://www.gap-system.org (accessed 2025-08-08).

[231] The MathBases Developers. An index of mathematical databases. URL: https://mathbases.org/ (accessed 2025-08-08).

[232] The Sage Developers. Sagemath, the Sage Mathematics Software System (version 9.5). URL: https://www.sagemath.org (accessed 2025-08-08).

[233] W. T. Tutte. A contribution to the theory of chromatic polynomials. Canadian Journal of Mathematics, 6:80–91, 1954.

[234] H. Van den Camp and B. D. McKay. Generating plane quadrangulations and symmetry-preserving operations on maps. Discrete Mathematics & Theoretical Computer Science, 26(Discrete Algorithms), 2024.

[235] L. Vandenberghe and S. Boyd. Semidefinite programming. SIAM Review, 38(1):49–95, 1996.

[236] E. Vaughan. Flagmatic 2.0, 2012. https://github.com/emil79/flagmatic.

[237] A. Z. Wagner. Refuting conjectures in extremal combinatorics via linear programming. Journal of Combinatorial Theory, Series A, 169:105130, 2020.

[238] A. Z. Wagner. Constructions in combinatorics via neural networks. arXiv preprint arXiv:2104.14516, 2021.

[239] I. M. Wanless. Combinatorial data. URL: https://users.monash.edu.au/~iwanless/data/ (accessed 2025-08-08).

[240] G. Wegner. Graphs with given diameter and a coloring problem. Technical report, 1977.

[241] B. Weisfeiler and A. A. Lehman. A reduction of a graph to a canonical form and an algebra arising during this reduction. Nauchno-Technicheskaya Informatsiya, 2(9):12–16, 1968.

[242] N. Wetzler, M. J. H. Heule, and W. A. Hunt Jr. DRAT-trim: Efficient checking and trimming using expressive clausal proofs. In International Conference on Theory and Applications of Satisfiability Testing, pages 422–429. Springer, 2014.

[243] H. Wiener. Structural Determination of Paraffin Boiling Points. Journal of the American Chemical Society, 69(1):17–20, 1947.

[244] Wolfram Research, Inc. Mathematica, Version 14.2. URL: https://www.wolfram.com/mathematica (accessed 2025-08-08). Champaign, IL, 2024.

[245] L. A. Wolsey. Integer programming. John Wiley & Sons, 2020.

[246] W. Xia, J. Jooken, J. Goedgebeur, and S. Huang. Critical ( $ P_{5} $, dart)-free graphs. Discrete Applied Mathematics, 366:44–52, 2025.

[247] W. Xia, J. Jooken, J. Goedgebeur, and S. Huang. Some results on critical  $ (P_{5}, H) $-free graphs. Theoretical Computer Science, 1051:115411, 2025.

[248] M. Yamashita, K. Fujisawa, K. Nakata, M. Nakata, M. Fukuda, K. Kobayashi, and K. Goto. A high-performance software package for semidefinite programs: SDP $ ^{A} $ 7, 2010.

[249] K. Yamazaki, M. Qian, and R. Uehara. Efficient enumeration of non-isomorphic distance-hereditary graphs and Ptolemaic graphs. In WALCOM: Algorithms and Computation: 15th International Conference and Workshops, WALCOM 2021, Yangon, Myanmar, February 28–March 2, 2021, Proceedings 15, pages 284–295. Springer, 2021.

[250] K. Yamazaki, T. Saitoh, M. Kiyomi, and R. Uehara. Enumeration of nonisomorphic interval graphs and nonisomorphic permutation graphs. Theoretical Computer Science, 806:310–322, 2020.

