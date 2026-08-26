# The Four Color Theorem with Linearly Many Reducible  Configurations and Near-Linear Time Coloring 

Yuta Inoue*Ken-ichi Kawarabayashi†

Atsuyuki Miyashita†Bojan Mohars 

Carsten ThomassenI 

Mikkel Thorup 

May 8, 2026

## Abstract 

We give a near-linear time 4-coloring algorithm for planar graphs, improving on the previous quadratic time algorithm by Robertson et al. from 1996. Such an algorithm cannot be achieved by the known proofs of the Four Color Theorem (4CT). Technically speaking, we show the following significant generalization of the 4CT: every planar triangulation contains linearly many pairwise non-touching reducible configurations or pairwise non-crossing obstructing cycles of length at most 5 (which all allow for making effective 4-coloring reductions).
The known proofs of the 4CT only show the existence of a single reducible configuration or obstructing cycle in the above statement. The existence is proved using the discharging method based on combinatorial curvature. It identifies reducible configurations in parts where the local neighborhood has positive combinatorial curvature. Our result significantly strengthens the known proofs of 4CT, showing that we can also find reductions in large "flat" parts where the curvature is zero, and moreover, we can make reductions almost anywhere in a given planar graph. This also opens possibilities for extensions to higher surfaces since we can find such flat parts in any large-width triangulation of any fixed surface.
From a computational perspective, the old proofs allowed us to apply induction on a problem that is smaller by some additive constant. The inductive step took linear time, resulting in a quadratic total time. With our linear number of reducible configurations or obstructing cycles, we can reduce the problem size by a constant factor. Our inductive step takes O(n log n) time, yielding a 4-coloring in O(n log n) total time.
In order to effi ciently handle a linear number of reducible configurations, we need them to have certain robustness that could also be useful in other applications. All our reducible configurations are what is known as D-reducible.


## 1 Introduction 

The celebrated Four Color Theorem (4CT) was conjectured by Francis Guthrie in 1852 (see [Mad97,Tai80] for some of the early history), and remained open for more than 100 years, until Appel and Haken found a proof [AH77, AHK77] in 1976. The theorem states that every planar map or graph with no loops can be colored with four colors. So 4-coloring is always possible, but how do we 4-color a concrete planar graph? There is no easy answer. In fact, historically, it is so complicated that it has led to many proposed counter-examples to 4CT.



Robertson, Sanders, Seymour, and Thomas [RSST97, RSST96] found a simpler proof and proved in 1997 that a 4-coloring can be found in quadratic time. Here we show how to 4-color planar graphs in near-linear time:

#### Theorem 1.1. We can 4-color a planar graph of order n in O(nlogn) time

All known proofs of the 4CT are based on finding a so-called reducible configuration or an obstructing cycle1. These both allow us to reduce the planar graph (by an additive constant size) so that it can be colored inductively.



The proofs of the 4CT only show the existence of a single reducible configuration or obstructing cycle in the above statement. The existence proof is based on the notion of combinatorial curvature, which is defined at each vertex v as the value $\kappa(v)=6-d(v)$ . Euler's formula implies that the average curvature is strictly positive. The so-called discharging method "smooths out" the curvature by redistributing the curvature locally, and it is designed so that a vicinity of each vertex whose curvature is positive after the redistribution contains a reducible configuration.



In this paper, we show that every planar triangulation contains not only one, but linearly many pairwise non-touching reducible configurations or non-crossing obstructing cycles. The main insight is that reducible configurations or obstructing cycles also appear in large "flat" parts where the smoothed curvature is identically zero. This is the most significant novel contribution of this paper, with several nontrivial implications. An interesting aspect of this is that such large flat parts can be found on largewidth triangulations of any fixed surface, which provides a way to use our results much beyond planar graphs.



From a computational perspective, as described in [RSST96], the old proofs allowed us to apply induction on a problem that is smaller by some additive constant. The inductive step took linear time,using so-called Kempe changes [Kem79], resulting in quadratic total time. With our linear number of reducible configurations or obstructing cycles, we can reduce the problem size by a constant factor. With a joint use of Kempe chains, for graphs of order n, our inductive step takes O(n log n) time, yielding 4-coloring in O(n log n) total time.



In order to eff ciently handle a linear number of reducible configurations, we need them to be of a special, simple form called D-reducible. To find a linear number of D-reducible configurations in any planar graph, we use more configurations than previous papers that only needed to find one reducible configuration. Appel and Haken [AH89] used 1482 reducible configurations. Robertson, Seymour, Sanders, and Thomas [RSST97] got down to 633. These papers used arbitrary reducibility, but Steinberger [Ste10]proved that it suffi ces to consider D-reducible configurations; however, he then used a list of 2822 Dreducible configurations. Here we want something much stronger. We do not just want to find one, but rather a linear number of D-reducible configurations, which forces us to handle the flat case. For this,we use a list of more than 8200 D-reducible configurations, including those from Steinbeger's list. As we shall discuss later, only computers will perform the local case studies involving all these configurations.

Since we are simultaneously working on a linear number of reducible configurations and obstructing cycles, one might wonder whether our O(n log n) 4-coloring could be made faster on a parallel computer.However, Chechik and Mukhtar [CM19] have shown that we need Ω(n) rounds in the local model to 4-color planar graphs, so the scope for improvement using parallelism is limited. This implies that the Kempe chains used in the inductive step cannot be efficiently parallelized in this model.

Computer checks in proofs. All (correct2) proofs of the 4CT use computers to check concrete, welldefined, finite cases that would be unrealistic for humans to check reliably. We have also used computers.Our proof relies on statements of the form: if we run a certain C++ program with a given input, e.g., the D-reducible configurations, then it yields a certain output. The C++ code is made available on GitHub so that any (skeptical) reader can run the code on their own computer.



We note that our proof is not a formal proof, as in Gonthier [Gon08] for the 4CT. Rather, our proof is intended for human readers, aiming to explain why planar graphs have a linear number of D-reducible configurations, and why this yields a near-linear four-coloring algorithm. To explain the computer checks involved, the main body of the paper provides an algorithmic description of the computer checks,with pointers to the corresponding pseudo-code in an appendix. From each pseudo-code, we then have pointers to the corresponding C++ code. The top-level description for all our GitHub repositories is available at this link https://github.com/near-linear-4ct. A human can thus follow and verify all the connections3.



Our use of computer checks is pragmatic. We use a computer when the code performing a case analysis is simpler to understand and follow than the analysis by hand. With a computer, we can thus focus on designing the analysis (its code) rather than on tedious details.



More specifically, we use computers, not only to check that configurations are D-reducible (as previous papers did), but also more systematically in the analysis showing that local neighborhoods with certain charging always have one of our 8000+ D-reducible configurations (so no human needs to look at them;it is only the computer program that needs access to a file containing them). For a computer check, we need to prove that it suffi ces to consider certain neighborhoods of limited size and limited degrees, but this still leaves us with more than 2100 neighborhoods to consider. To enable the computer to handle them, we design the analysis to adaptively group the neighborhoods. The grouping has to be so fine that each group can be analyzed eficiently. At the same time, it has to be so coarse that there are not too many groups for the computer to handle. The algorithms behind this adaptive analysis are described in the body of the paper. We also provide both pseudo-code and C++ code. Using a powerful computer with 256 cores, we could run all the computer checks within a couple of hours.

A curious aspect of using computers to model all possible neighborhoods is that it is convenient to modify the usual dart representation of combinatorial embeddings [MT01] to include a terminal object from category theory. This aligns well with the common use of category theory in formal program specification [BW95].



Preliminaries. We shall use the following standard definitions and notation. For a vertex-set $U\subseteq$ V (G), we denote by G[U] the subgraph of G induced by U. By $d_{G}(v)$ or simply d(v) if G is clear from the context, we denote the degree of the vertex v in G. A plane graph is a graph with a fixed embedding in the plane. In a 2-connected plane graph, every face boundary is a cycle. The outer face, that is the unbounded face, is bounded by the outer cycle. Every other face is called an inner face and is bounded by an inner facial cycle. For further reading on topological graph theory, we refer the reader to the monograph [MT01].



We also assume the following algorithmic understanding. Given a planar graph, we can embed it in the plane in linear time, as proved by Hopcroft and Tarjan [HT74]. This orders the edges around each vertex. Moreover, since the graph is planar, we can order the vertices so that each vertex has at most 5 succeeding neighbors (recursively remove a vertex of degree at most 5, as guaranteed by Euler's formula). If each vertex remembers its succeeding neighbors (those removed later), we can test if two vertices are neighbors in constant time. We can then also triangulate a plane graph, ensuring that no loops or parallel edges are introduced. The triangulation can only make coloring harder, so we may assume that our input is a planar triangulation supporting constant time neighbor queries.

## 2 Classic 4CT (high level description)

By a planar trianqulation (or just trianqulation) we mean a (simple) graph embedded in the 2-sphere, all of whose faces are triangles. The 4CT says that any planar graph can be 4-colored, but since triangulation can only make coloring harder, it suffices to consider planar triangulations.

We say a cycle C is obstructing if it is of length at most 4 with at least one vertex on each side, or of length 5, with at least 2 vertices on each side. We say a triangulation G is internally 6-connected if it has no obstructing cycles. This implies that G is a 5-connected triangulation and every separating set of cardinality 5 induces a 5-cycle surrounding a vertex of degree 5. Birkhoff proved in [Bir13] that a minimal counterexample to 4CT is an internally 6-connected triangulation.

### 2.1 Reducible configurations 

A key concept from the classic proof of the 4CT [AH89, RSST97] is that of a reducible configuration.A reducible configuration is a locally defined configuration for which we can say that if it is present in a triangulation, then it cannot be a minimal counterexample to 4CT. To define reducible configurations formally, we first need to define configurations.



Sometimes we view a triangulation as embedded in the plane, and we may or may not treat one of the faces as the outer face. A near-triangulation is a connected graph embedded in the plane such that all facial cycles, except the outer cycle, are triangles. This includes the trivial near-triangulations consisting of a single edge or vertex.



By a k-coloring of a graph G we mean a coloring of V(G) with colors 1,2, . .. , k such that each pair of neighbors gets different colors. Not all colors need to be present. If we just say coloring, we mean 4-coloring, unless otherwise stated. Given a 4-coloring of G, a Kempe chain is a connected component of the subgraph induced by the vertices of colors a, b where a,b are distinct colors in {1,2,3,4}. Two color pairs {a, b} and {c, d} are complementary if $\{a,b,c,d\}=\{1,2,3,4\}$ . A Kempe change is a series of such color changes that result in new 4-colorings, switching colors a and b on some ab-colored Kempe chains, followed by switching of two complementary colors c and d at some of the cd-colored Kempe chains. With this definition, when we consider sequences of Kempe changes, no two consecutive Kempe changes use the same or complementary pair of colors. If we only switch colors in one Kempe chain, we call that Kempe change a single Kempe change. This approach was pioneered by Kempe in [Kem79]and has been used in all later correct proofs of 4CT.



Let us first recall the basic definitions of configurations and reducibility, as formally introduced in [AS78]. We want to have the same definitions as in [AS78, RSST97, Ste10] since we will use some of their reducibility results. By a confiquration we mean a pair (Z,δ), where Z is a near-triangulation and $\delta:V(Z)\to$ N is the degree function satisfying the following conditions:

(Z1) If $v\in V{\big(}Z{\big)}$ is a vertex that is not on the outer face of Z, then $\delta(v)=d_{Z}(v)$ 

(Z2) If $v\in V{\big(}Z{\big)}$ is on the outer face of Z, then $\delta(v)-d_{Z}(v)>0$ 

(Z3) If $v\in V(Z)$ is on the outer face of Z and is a cut-vertex of Z,then v is contained in precisely two blocks of Z, and $\delta(v)=d_{Z}(v)+2$ . We only allow one cut-vertex in a configuration.

We will usually assume that δ is given implicitly, and we will just speak about a configuration Z.We say that a plane triangulation G contains the configuration (Z,δ) if the following holds:

(Z4) Z is (isomorphic to) a subgraph of G, every triangular (non-outer) face of Z is also a face in G,and all triangular faces of Z have the same orientation in G.



(Z5) The degree of each vertex v ∈ V(Z) in G is equal to $\delta(v)$ ,that is $d_{G}(v)=\delta(v)$ . Moreover, if v is a cut-vertex, then the two edges in G but not in Z are non-consecutive in the clockwise ordering.(Informally, they go to different sides of the cut-vertex.)



We say that Z, or the configuration (Z, δ), is induced in G if Z is an induced subgraph of G,that is, two vertices in Z are Z-neighbors if and only if they are G-neighbors. We note that if Z is not induced, it must be because some boundary vertices of Z are connected by an edge in G that is not in Z.

Observe that the condition in (Z4) that facial triangles in Z (except the outer facial triangle in case Z is a triangulation) are facial triangles in G imply that facial triangles in Z are not obstructing 

cycles in G. Internally 6-connected triangulations do not have obstructing cycles. However, we shall later consider arbitrary triangulations that may have obstructing cycles, including the possibility of separating triangles.



We will sometimes say that a configuration $(Z,\delta)$ is contained in a certain subgraph H of G. By this we mean that (Z,δ) is contained in G with Z embedded in H. Likewise, if we say that the subgraph H has an obstructing cycle, we mean that a cycle in H is obstructing in G.

If (Z, δ) is a configuration, the free completion of (Z, δ) is the near-triangulation $\hat{Z}$ obtained from Z by adding a cycle R disjoint from Z and joining vertices on the outer face of Z to R in such a way that R becomes the outer face of the near-triangulation $\hat{Z}$ and such that $\hat{Z}$ contains (Z,δ). The length of the cycle R is precisely 



$$|R|=\sum_{v\in V(Z)}(\delta(v)-d_{Z}(v))-t=\sum_{v\in V(Z)}\delta(v)-2|E(Z)|-t,$$

wheret is the length of the outer facial walk of Z. The cycle $R=R(Z)$ is called the rinq of the free completion. We will sometimes refer to the free completion $\hat{Z}$ as the extended configuration of Z. By the remark made after (Z5), there is no ambiguity about how to construct $\hat{Z}$ even if Z contains cut-vertices.See Figure 1 for an example.



<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//78dbc76c-46b9-4b90-bb8a-bfe08e9282be/markdown_0/imgs/img_in_image_box_314_589_872_767.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A18%3A42Z%2F-1%2F%2F0f9973646a757e3e38be2f5340ce6922339e621e9de5e8355f240d65b17c1f28" alt="Image" width="46%" /></div>


<div style="text-align: center;">Figure 1: A D-reducible configuration (Z, δ) with a cut-vertex and its free completion.</div>


When presenting configurations, as in Figure 1, we use Heesch's notation [Hee69] shown in Figure 2.


<div style="text-align: center;"><html><body><table border="1"><tr><td></td><td></td></tr><tr><td>Shape Degree</td><td>● 5</td></tr><tr><td>· o 6 7</td><td>□ △ 8 9</td></tr></table></body></html></div>


<div style="text-align: center;">Figure 2: Shapes used to designate vertices of specific degrees.</div>


Suppose that G contains an induced configuration (Z, δ). Since Z is induced in G, the triangulation G contains the free completion of Z, possibly with some vertices and edges on R that may be identified in G. We note that there are no further requirements for the ring and the graph outside the ring. For example, the ring could be self-intersecting, corresponding to cut-vertices in $G-V(Z)$ 1. Every 4-coloring φ0 of $G-V(Z)$ induces a 4-coloring of the ring R in the free completion. If this 4-coloring can be extended to a 4-coloring $\phi_{1}$ of $\hat{Z}$ , then the combination of $\phi_{0}$ and $\phi_{1}$ gives a 4-coloring of G. In the proof of 4CT, special configurations are shown to be reducible. This happens if any 4-coloring φ0 can be changed (by using a sequence of Kempe changes in $G-V(Z))$ so that the resulting coloring extends from R to Z. The precise definition and the process related to Kempe changes will be described next.

We say that a coloring φ of R is 0-extendible (or just extendible) to Z if it can be extended to a coloring of Z. For each intger $i>0$ we say that φ is i-extendible to Z if it is either (i − 1)-extendible or the following holds: If $G^{\prime}$ is an arbitrary plane graph containing the ring R as a facial cycle and $\phi_{0}$ is any 4-coloring of $G^{\prime}$ extending φ, then there is a Kempe change of $\phi_{0}$ such that the resulting 4-coloring on R after making the Kempe change is an $(i-1)$ )-extendible 4-coloring of R. We define the reducibility level (or just level) of φ as the minimum i such that φ is i-extendible. A Kempe change in $G-V(Z)$ is called an improving Kempe change if it changes the coloring of R to a lower level.

We say that the configuration (Z, δ) is $\mathrm{D}^{i}\text{-}\mathit{r e d u c i b l e}$ if every 4-coloring of its ring is i-extendible,and D-reducible means D-reducible for some finite i. It is easy to see [AS78, Fra22] that a minimum counterexample to 4CT cannot contain D-reducible configurations.



Exercising the definition, we consider the cases of a single vertex of degree 3 and 4.

###### Lemma 2.1. A single vertex of degree 3 or 4 is D-reducible. It is -extendible if the degree is 3 and 1-extendible if the degree is 4. 

Proof. If the vertex has degree 3, we can remove it, color the remaining graph, and then put it back,assigning a color not used in its ring. If the vertex v has degree 4, we also remove it and color the rest.If the ring has at most three colors, we are done as above. Otherwise, we need a Kempe change. Let $v_{0},\ldots,v_{3}$ be the ring vertices in the order they appear around v. Look at the Kempe chain A of v0induced by the colors of $v_{0}$ and $v_{2}$ .If A does not include $v_{2}$ , we simply perform the Kempe change on A. Otherwise, A connects $v_{0}$ and $v_{2}$ , but this implies that we can do a Kempe change on $v_{1}$ so that it gets the same color as $v_{3}$ . In each case, the modified coloring can be extended to v. The proof for the degree-4 case goes back to Kempe [Kem79].□

As mentioned earlier, if the triangulation is internally 6-connected, then we cannot have vertices of degree 3 and 4. However, the example is illustrative and our fast algorithm, which works on any triangulation, will use the fact that these cases are D-reducible.



We now discuss a more general notion of reducibility, called C-reducibility. It was introduced by Franklin [Fra22] and used in [AH89] and [RSST97]; see also [AS78]. Suppose that $X\subseteq E({\widehat{Z}})\backslash E(R)$ is a fixed non-empty edge-set such that the graph $\hat{Z}/X$ obtained from Z by contracting all edges of X is loopless. If every 4-coloring of R that arises from some 4-coloring of $\hat{Z}/X$ is i-extendible, for some finite i, then we say that Z is Ci-reducible with respect to the reducer X. We note that when we say that the coloring of R is i-extendible, it still means that by using at most i Kempe changes in $G-V(Z)$ (not in $G/X)$ , we can get a coloring that is extendible to Z. Some subtleties exist. In [RSST97], it is assumed that no triangle in $\hat{Z}$ contains more than one edge of X and also that $|X|\leqslant4$ . However, we only need that $G/X$ cannot introduce any loop unless there is an obstructing cycle in G with all vertices in $\hat{Z}$ , and that any coloring of $\hat{Z}/X$ induces a coloring of R.



Let us consider three examples illustrated in Figure 3. Birkhof [Bir13] proved that the configuration consisting of two adjacent triangles with all four vertices of degree 5 is D-reducible (see Figure 3(a)).Based on this result, this configuration is known as the Birkhof diamond. More generally, if we increase the degrees of the middle vertices to 6, the resulting configuration is C-reducible. In this case, the reducer X has four edges that are indicated in Figure 3(b) as bold half-edges leaving the configuration. Franklin [Fra22] proved that the configuration consisting of a vertex of degree 6 surrounded by six vertices of degree 6 is C-reducible (see Figure 3(c)). This case uses a reducer that identifies all 6 vertices of degree 4 on the ring into a single vertex.



<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//3e922139-3d6e-42ec-ad6c-c919977a0284/markdown_0/imgs/img_in_image_box_299_1063_884_1263.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A17%3A46Z%2F-1%2F%2Fb9b1abd4eb8e04fcf771537ff2a5c3b446428f917ab7c109cca52797e7dd43f2" alt="Image" width="49%" /></div>


<div style="text-align: center;">Figure 3: (a) Birkhof diamond, (b) diamond with increased degrees, (c) Franklin's 6-regular configuration. </div>


Computer check of D-reducibility. We note that checking the reducibility of a configuration Z is typically done by a computer that will compute the extendibility of every possible 4-coloring of the ring R (there are nearly $3^{|R|\widetilde{-1}}$ options). Our program to check for reducibility is very similar to the one from [RSST97].



First, the program identifies which 4-colorings of R are 0-extendible. Next, for rounds i = 1,2,. . .,we go through all unclassified 4-colorings. For each such 4-coloring, we check if there must exist an improvinq Kempe chanqe resulting in an (i − 1)-extendible 4-coloring of the ring. The computer proof that such an improving Kempe change exists uses arguments similar to those in the proof in Lemma 2.1that a degree-4 vertex is D1-reducible. The only reasoning we need is that if $v_{1},\ldots,v_{\ell}$ is the walk along the ring, whose interior has been removed, and if {a, b} and {c,d} are pairs of complementary colors and there is an ab-Kempe chain from v1 to vj, then there cannnot be a cd-Kempe chain from a vertex in $\{v_{2},\ldots,v_{j-1}\}$ to a vertex in $\{v_{j+1},\ldots,v_{\ell}\}$ . We thus have to consider all possible configurations and 4-colorings of G\Z, including cases where a vertex is repeated in R, and hence a cut-vertex in $G-V(Z)$ 

We terminate after round i if it completes the classification of all 4-colorings; in that case, Z is D-reducible. We also terminate after round i if it finds no new i-extendible coloring. In this case, we know that Z is not D-reducible.



The pseudo-code for checking D-reducibility is found in Algorithm A.1.1.

### 2.2 4CT in quadratic time 

All known proofs of the 4CT show that any internally 6-connected triangulation has a reducible configuration, contradicting the minimality of a hypothetical counterexample. The reducible configurations are all of constant size, since they all belong to some specific finite set. Steinberger [Ste10] has even proved that we can always find a D-reducible configuration [Ste10], hence the C-reducible configurations can be avoided.



Aquadratic algorithm. In [RSST96], the authors derive a quadratic-time 4-coloring algorithm.Recall that a planar triangulation G is internally 6-connected if and only if it has no obstructing cycles,that is, a separating 3- or 4-cycle, or a 5-cycle with at least two vertices on both sides.

The above-mentioned proofs of 4CT imply that for an arbitrary triangulation, we can find either an obstructing cycle or a reducible configuration, and this can be done in linear time.

If we find a reducible configuration Z, we reduce it and color the rest by induction. This gives a coloring of the ring R. If it is an i-extendible configuration, then we may have to perform up to i improving Kempe changes before we can extend the coloring to the original Z.

Note that to tell if a Kempe chain is improving, we need to know the level of all colorings of the ring R. This is only a constant amount of information, since we only have a constant number of reducible configurations of constant size.



Also note that we only know that an improving Kempe change exists, but which one works depends on the graph and the coloring outside the ring. Recall that a Kempe change is characterized by two complementary pairs {a, b} and $\{c,d\}$ of colors and a subset of ab- and cd-colored Kempe chains on which the two colors are swapped. The swapping only affects the coloring of the ring if the Kempe chain intersects the ring. This means that there are fewer than $3\cdot2^{|R|}=\bar{O(1)}$ relevant Kempe changes to check, and we apply the first improving one we find. All this can be implemented in linear total time.

[RSST96] also shows how we can benefit from obstructing cycles. The general conclusion is that we can reduce the problem size by an additive constant in linear time, so the overall algorithm is quadratic.

The main bottleneck in the above approach is the Kempe changes. We note that the interaction between different Kempe chains can be very complicated. For example, if we first perform a Kempe change using colors 1 and 2 and their complementary pair 3 and 4, then it affects the 13, 14, 23, and 24-colored Kempe chains. So, the result of multiple Kempe changes can be quite chaotic. It seems hopeless to update the information about Kempe chains in sublinear time.

## 3 Our results (high level description)

Previous proofs and algorithms for 4CT only guarantee a single reducible configuration. We will show here that we can always find a linear number of reducible configurations if the triangulation is internally 6-connected. In general, we find either a linear number of reducible configurations or a linear number of obstructing cycles (or both). To make algorithmic use of the many reducible configurations, we will need them to be D-reducible.



<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//4c16bdc0-7850-4a98-b029-784d02221cd0/markdown_0/imgs/img_in_image_box_470_147_717_293.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A21%3A46Z%2F-1%2F%2Ffc782a770195ac3f2cf6e8aafcd52c56fd68446b5b5bb16722fde51e8ba69faa" alt="Image" width="20%" /></div>


<div style="text-align: center;">Figure 4: The configuration in D for the 6-regular case.</div>


To get a linear number of reducible configurations, we do need some 6-regular reducible configuration since the graph could have all vertices of degree 6 except for 12 of degree 5. The classic 6-regular configuration is Franklin's from Figure 3 (c), but it is not D-reducible. However, we discovered the larger D-reducible 6-regular configuration in Figure 4, which is the only 6-regular configuration we use.

We will need a special property of configurations that will enable us to use the following fact.

##### Lemma 3.1. Let (Z, δ) be a configuration. Suppose it satisfies the following conditions:

(i) The diameter of Z is at most 4.

(ii) If u and w are vertices at Z-distance 4, then there is a length-4 path P joining them in Z such that either P is not contained in the outer face boundary of Z, or $P=(u,v_{1},v_{2},v_{3},w)$ is contained in the outer face boundary of $Z,$ , and then one of the three vertices v is not a cut-vertex of Z and has external degree $\delta(v_{i})-d_{Z}(v_{i})\geqslant2$ 



If (Z,δ) is contained in G and G does not contain an obstructing cycle whose vertices are all in Z, then (Z, δ) is induced in G.



Proof. If(Z,δ) is contained in G but not induced, it is because G has an edge not in Z but joining vertices u and w from Z. Then u and w must be on the boundary of Z since only boundary vertices can have incident edges not in Z. By (i), we have a shortest path P of length at most 4 between u and w,and if it is of length 4, we can assume it satisfies (ii). Now P and the edge uw form a cycle C, which we want to prove is obstructing.



We now walk clockwise from u to w along the outer face boundary of Z. Since the edge uw is not in Z, we must meet a vertex v between u and w. By (Z2) and (Z5), v must have a neighbor $v^{\prime}$ to the left and outside Z (because the edges leaving to the left cannot all be chords). Clearly, v also has a neighbor $v^{\prime\prime}$ to the right and outside Z. So, if C has length at most 4, then it is obstructing.

Now suppose C is of length 5. Then we need to find two vertices on either side of C. Again, we walk clockwise around the boundary of Z from u to w. If this walk is not just following P, then it is easy to find a vertex $v^{\prime}$ in the interior of C and a vertex $v^{\prime\prime}$ in the exterior of C. Condition (ii) implies that $v^{\prime}$ ,respectively $v^{\prime\prime}$ , is not the only such vertex. If the walk follows P, then again, condition (ii) implies that the interior, respectively exterior, of C has at least two vertices. Therefore, C is an obstructing 5-cycle.□

Note that the condition in (ii) is needed for the conclusion that Z is induced. Indeed, if for all $i=1,2,3$ , vi is a cut-vertex or $\delta(v_{i})-d_{Z}(v_{i})=1$ ,then u,v may be neighbors such that $P+u v$ is the cycle of neighbors around a single degree-5 vertex outside Z.



All reducible configurations used in this paper also satisfy (i) and (ii) of Lemma 3.1 (se item (D0) in Lemma 3.2). This property, which is needed for our proof, has not been addressed explicitly in previous proofs of the 4CT. We have verified by computer that the conditions of Lemma 3.1 are satisfied not only for all reducible configurations used in this paper, but also for all reducible configurations used by Robertson et al. in [RSST97] and by Steinberger in [Ste10], so their proofs still stand.

The D-reducible configurations that we shall use are from a set D that has 8202 elements. Two of them are the single vertices of degree 3 or 4 from Lemma 2.1 that are relevant when we consider arbitrary triangulations. All other configurations in D use only vertices of degree at least 5. These 8200configurations are collected in our GitHub repository 4. The set D contains the set of all D-reducible configurations used by Steinberger in [Ste10]. We will use $\mathcal{D}_{0}$ to denote this subset of configurations.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//8327e2ef-953c-47b7-8612-6ec153ffe7cc/markdown_0/imgs/img_in_image_box_459_138_728_300.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A16%3A59Z%2F-1%2F%2F9cfe26660d9f1588cb0d04ffdfbe6e6e921f68d56d20c61f4eabbb5f760b4824" alt="Image" width="22%" /></div>


<div style="text-align: center;">Figure 5: The configuration in D whose radius is 3 (but the diameter is still 4).</div>


The important characteristics of the configurations in D are summarized in the following lemma.

Lemma 3.2. The set D consists of 8202 D-reducible configurations. It includes the D-reducible configurations consisting of a single vertex of degree 3 or 4 (cf. Lemma 2.1), the "flat" case and includes Steinberger's set $\mathcal{D}_{0}\subset\mathcal{D}$ of configurations from [Ste10]. Each configuration $D\in{\mathcal{D}}$ has the following properties:

(D0) D satisfies conditions (i) and (i) of Lemma 3.1; in particular,it has diameter at most 4.

(D1) With a single exception, D has radius at most 2. We distinguish a vertex of eccentricity 2, which we call the center vertex or just center. The center is the only vertex in D that can be of degree qreater than 8, in which case it is between 9 and 12. The exceptional confiquration in D which has radius 3 and degrees 5 and 7 is shown in Figure 5. It is one of our configurations to handle the flat case.



(D2) D has at most 19 vertices and its ring size is at most 18.

(D3) Every 4-coloring of the ring of the free completion of D is 25-extendible.

In order to make use of multiple reducible configurations in a triangulation, we want them to be non-touching in the sense that they are disjoint and the graph has no edge joining them.5 This implies that their rings cannot cross.



Our main theorem is the following.

Theorem 3.3. There is a linear-time algorithm that, given any triangulation, finds one of the following:

• A linear number of non-touching induced reducible configurations from D.

• A linear number of non-crossing obstructing cycles. The obstructing cycles are chordless, and every obstructing cycle has a public and a private part. The public part consists of at most two vertices,which must be consecutive. The rest is private. Different obstructing cycles may intersect in their public parts, but their private parts are non-touching (recall that vertices in private parts have degree at most 8).



The condition that the private parts of different obstructing cycles are non-touching may seem a bit cumbersome, but the point will be that if we identify two vertices at distance 2 in some obstructing cycle, then one of them is private, and then this cannot create a chord for any other obstructing cycle.

### 3.1 Sketch of O(n log n) recursion 

To obtain an O(n log n) 4-coloring algorithm for a planar triangulation G of order n, it sufices that we can construct in O(n logn) time a planar triangulation H that is smaller by a constant factor, color H recursively, and use this coloring to color G in $O(n\log n)$ additional time.

Given G, we first apply Theorem 3.3, and then we make a recursion depending on which of the two outcomes we get. The most interesting case is the first one.



D-reducible configurations. Suppose we get $\Omega(n)$ non-touching D-reducible configurations. In the quadratic-time algorithm, we would just handle one of them in linear time, but here we will handle all of them in O(n log n) time. Below, we first show this using randomization.

More specifically, our first obvious step is to remove all the reducible configurations from the graph.This removes Ω(n) vertices. Next, using new auxiliary edges, we triangulate all the faces inside their now empty rings. Then, recursively, we color the resulting reduced triangulation, which has a constant factor fewer vertices.



Having colored the reduced triangulation recursively, we restore the original triangulation exactly as it was, removing the auxiliary edges and putting back all the reducible configurations. However, we keep the recursive coloring, which is now a 4-coloring of all vertices outside the reducible configurations.We note that the reducible configurations, while non-colored, have all their rings colored. This follows because they are non-touching, implying that the ring of one reducible configuration does not intersect any other reducible configuration.



We will now start doing Kempe changes on the colored vertices. If the ring R of a non-colored configuration Z gets a 0-extendible coloring,then we extend this 4-coloring of R to Z, and then Z is no longer among the non-colored configurations (strictly speaking, it is $(Z,d_{G})$ that is the reducible configuration).



In general, if the coloring of a ring is i-extendible, then we may have to do i improving Kempe changes to make it 0-extendible. We know from Lemma 3.2 that all colorings of the rings of our reducible configurations are 25-extendible. Each Kempe change may affect most of the graph, so we cannot afford to do this for one configuration at a time. However, we claim that random Kempe changes are expected to be improving for a constant fraction of the non-colored configurations, and this leads to the following very simple algorithm.



While there is a non-colored configuration, we repeat the following two steps:

1. Make a random Kempe change. First, we randomly decide which two complementary pairs {a, b}and $\{c,d\}$ of colors will be used by the Kempe chains, that is, the Kempe chains considered are the ab- and cd-colored components. These partition all colored vertices. Next, for every ab-colored and every cd-colored component, we toss a coin to decide whether to swap the colors on it in the random Kempe change.



2. For all non-colored components Z whose ring coloring became 0-extendible, we extend the coloring to Z.



We claim that this algorithm terminates after O(log n) iterations with high probability. To prove this,we consider an arbitrary non-colored configuration Z, and argue that its ring coloring will become 0extendible within $O(\log n)$ rounds with high probability. The result then follows by a union bound.

Consider the iterations from the perspective of any given reducible configuration Z with ring R. If Z is non-colored, it wants a sequence of at most 25 improving Kempe changes. As discussed in the quadratic algorithm, an improving Kempe change requires the right choice of complementary color pairs {a,b} and {c,d}. There is a 1/3 chance that a random choice is right since the pairs are determined just by the pairing of color 1. Now the improvement only depends on the color change (color swap or no-swap) of the disjoint ab and cd-colored components (Kempe chains) intersecting the ring R, of which there are at most $|R|\leqslant18$ . A random Kempe change is thus improving for Z with probability at least ${\textstyle{\frac{1}{3}}\cdot2^{-18}}$ . We need at most 25 such consecutive improvements for Z for the ring to become O-extendible.The probability of this success for Z is at least $p=1/(3\cdot2^{18})^{25}=\Omega(1)$ 



The above fails for Z if we make a Kempe change that is non-improving for Z before R becomes 0-extendible, but if it fails, we still have a coloring of R, and any coloring of R is 25-extendible. Thus,we just try again for the next at most 25 random Kempe changes. The probability that we fail f times is at most $(1-p)^{f}<e^{-p f}$ ,so Z fails_$2p^{-1}$ ln n times with probability at most $1/n^{2}$ ; otherwise Z succeeded within $50p^{-1}$ ln n iterations. A union bound then implies that all configurations succeed within $50p^{-1}$ ln n iterations with probability at least $1-1/n$ 



Using the method of conditional expectations, we are going to derandomize the above Kempe changes in Section 12.



Why do we insist on D-reducible configurations? It is important to note that the above approach would not work for general C-reducible configurations Z with reducer X, e.g., the graph in Figure 3 (b).

We could, as above, reduce all of them, removing Z and contracting X, and color the graph inductively. However, X is only used to control this initial coloring of the ring R to make sure that the coloring is i-extendable, that is, with ring R empty inside, and no contracted X, there are i improving Kempe chains, leading to an extendable coloring of the ring.



However, for most of these C-reducible configurations, the Kempe chains may not be improving, and even worse, they could very easily lead to colorings that are not extendable for Z (i.e., not possible to color Z with this ring coloring). Then there is no way to complete the coloring process. With ring R empty inside, if there are i improving Kempe chains, then they lead to an extendable coloring of the ring,but we may never obtain such chains because the contracted graph inside the ring may prevent them.

One could imagine another way of working with C-reducible configurations Z, where we kept the contractions of the reducer while doing Kempe changes. However, there are many important cases where there are no improving Kempe changes, e.g., the classic C-reducible Birkhof diamond in Figure 3 (b).

Obstructing cycles. Finally, we have the case of a linear number of pairwise non-crossing obstructing cycles. In this case, we apply the techniques from RSST96 to handle a single obstructing cycle;these techniques can be extended to a component hierarchy in which components are separated by obstructing cycles. To achieve an effi cient reduction using such a hierarchy, it is crucial that the obstructing cycles are non-crossing and have non-touching private parts as described in Theorem 3.3. With a linear number of obstructing cycles, we can reduce the problem size by a constant factor in linear time. A full description of this case is found in Section 13.



Bottleneck: the number of Kempe chains. Let us mention one important challenge. One Kempe change may take linear time, because even a single Kempe chain may be of linear order. One important thing to note is that the previous algorithm [RSST96] requires O(1) Kempe changes to reduce the graph size by a constant size. This explains why the previous algorithm takes $O(n^{2})$ time. The correctness of the algorithm requires the proof of the 4CT.



In contrast, we do only O(log n) Kempe chains to reduce the graph size by a constant factor. This is our main challenge, because one Kempe chain may take linear time, and in order to achieve our near-linear time algorithm, a linear number of reducible configurations to make reductions by a constant factor is definitely necessary (which is our main technical contribution).



There is a linear-time algorithm for 5-coloring planar graphs [CNS81]; however, the method presented there does not involve any Kempe chain/change. In contrast, for 4-coloring, we definitely need Kempe chains/changes, or we would need a completely new proof of 4CT.



## 4 Discharging to find a reducible configuration in classic 4CT 

Let G be a triangulation in the plane. We start by assigning to each vertx $v\in V(G)$ ,the value 

$$T_{0}(v):=10(6-d(v)),$$

which we call the initial charge at v. It follows from Euler's formula (see Lemma 4.3 below) that 

$$\sum_{v\in V(G)}T_{0}(v)=120.$$

Now we redistribute the charge among the vertices applying discharging rules. We use the same set of rules as in [Ste10]. As mentioned in the introduction, the initial charge $T_{0}(v)$ can be viewed as a discrete curvature measure. The discharging process is a way to "smooth $ out''$ the curvature locally around each vertex, and the rules are chosen in such a way that we obtain a reducible configuration or an obstructing cycle whenever the final charge is positive.



Discharging rules are formally defined as follows.

Definition 4.1. A rule is six-tuple $R=(G(R),\delta_{R}^{-},\delta_{R}^{+},s(R),t(R),r(R))$ ,so that 

(i)$G(R)=(V(R),E(R))$ is a near-triangulation, and for each $v\in V(R),G(R)-v$ is connected.

(ii)$\delta_{R}^{-}\colon V(R)\to\mathbb{N},\:\delta_{R}^{+}\colon V(R)\to\mathbb{N}\cup\{\infty\}$ ,such that $5\leqslant\delta_{R}^{-}(v)\leqslant\delta_{R}^{+}(v)$ for each $v\in V(R)$ 

(iii)$s(R),t(R)\in V(R)$ are distinct adjacent vertices.

(iv) r(R) is a positive integer.

A configuration (Z, δ) obeys the rule R if Z is isomorphic to G(R) and every pair $(v_{Z},v_{R})\in V(Z)\times$ $V(G(R))$ |of corresponding vertices under the isomorphism satisfies $\delta_{R}^{-}(v_{R})\leqslant d(v_{Z})\leqslant\delta_{R}^{+}(v_{R})$ 

The graph G(R) of the rule R is a near-triangulation in which each vertex v is given a range of possible degrees, the interval $[\delta_{R}^{-}(v),\delta_{R}^{+}(v)]$ . The value $r(R)$ represents the amount of charge that is sent from the vertex $s(R)$ to its neighbor $t(R)$ 1. We have $r(R)=1\mathrm{o r}r(R)=2$ for all our rules. We describe the degree range $[\delta_{R}^{-},\delta_{R}^{+}]$ in drawings (for example in Figure 6) as follows: There are three cases. When $\delta_{R}^{-}(v)=\delta_{R}^{+}(v)$ , we draw v such that it has the shape for $\delta_{R}^{-}(v)$ shown in Figure 2. Secondly,when $5=\delta_{R}^{-}\big(\overset{\leftrightarrow}{v}\big)<\delta_{R}^{+}\big(\overset{\leftrightarrow}{v}\big)$ , we draw v such that it has the shape for the integer $\delta_{R}^{+}(v)$ shown in Figure 2.Moreover, we add a minus sign close to v. Finally, when $\delta_{R}^{-}(v)<\delta_{R}^{+}(v)=\infty$ , we draw v such that it has the shape for $\delta_{R}^{-}(v)$ and we add a plus sign close to v. The edge $s(\overset{\cdot}{R})t(R)$ Iis indicated by an arrow. All our rules in Figure 6 have one of these three types of degree ranges.



In this paper, we use the set R of 43 rules shown in Figure 6. If R is a rule, then the rule $R^{\prime}$ obtained from R by a reflection in the line containing edge $s(R)t(R)$ is considered a different rule unless it is isomorphic to R. Thus, Figure 6 shows 84 rules since precisely two, the first and fourth last, are symmetric under the reflection. These 84 rules are collected in our GitHub repository6 This set is exactly the same as the set of rules used in [Ste10], except that our 12th and 13th rules are considered as a single rule in [Ste10]. We also note that Steinberger only applied the rules to internally 6-connected graphs,whereas we consider arbitrary triangulations, where they are not necessarily induced. However, we recall that we insist that facial triangles in the rules must be matched to facial triangles in the graph.

An edge with an arrow represents the direction in which a charge moves. Thus, s(R) (resp., t(R)) is the tail (the head) of the edge with an arrow. The number of arrows in the figure represents $r(R)$ 

We calculate the amount of charge sent along an edge st in G by checking which rules can be used on this edge. We apply a rule R when a configuration Z, which obeys R, is contained in G such that the edge st $\in E(G)$ corresponds to the edge $s(R)t(R)$ +of the rule. We say that the rule R is applied at the edge st. Note that each rule $R\in\mathcal{R}$ . can potentially be applied at the edge st in two symmetric ways.

Definition 4.2. (a) For adjacent vertices $u,v\in V(G)$ 1, we define $\phi(u,v)$ | as the sum of the values $r(R)$ over all rules $R\in\mathcal{R}$ . that are applied with $s(R)=u$ and $t(R)=v$ . This is the charge sent from u to v.(b) For a vertex $u\in V(G)$ , we set 



$$T(u):=T_{0}(u)+\sum_{v\sim u}(\phi(v,u)-\phi(u,v)).$$

The value $T(u)$ is called the final charge at u.

We note that it is easy to process all discharging rules and compute the final charge in linear time.The point is that for each edge in the graph, there is only a constant number of ways that we can possibly apply the discharging rules from Figure 6 to the edge.



The discharging method uses the following easy observation.

Lemma 4.3.$\textstyle\sum_{u\in V(G)}T(u)=120$ 

Proof. By applying any discharging rule, the total sum of all charges remains the same. Thus,$\begin{array}{r}{\sum_{u\in V(G)}T(u)=\sum_{u\in V(G)}10(6-d(u))}\end{array}$ i.Ifn is thenumberof verticesof G,then Euler's formulafor the triangulation G implies that $\begin{array}{r}{\frac{1}{2}\sum_{u\in V(G)}d(u)=|E(G)|=3n-6}\end{array}$ , and thus we have:

$$\sum_{u\in V(G)}T(u)=\sum_{u\in V(G)}10(6-d(u))=60n-10\sum_{u\in V(G)}d(u)=60n-20(3n-6)=120.$$

□

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//f32eac46-8b90-45cc-b1b3-0e027c37548b/markdown_0/imgs/img_in_image_box_154_322_939_1209.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A17%3A43Z%2F-1%2F%2F14e9a4e6f2d59c0976b655c251ed8daf7460dabf953ad983bb2c499e10895131" alt="Image" width="65%" /></div>


<div style="text-align: center;">Figure 6: The set R of discharging rules (R1)–(R43) used in this paper. All but R(1) and R(40) are asymmetric around the discharging edge, and for each non-symmetric rule, the symmetric version is viewed as a different discharging rule sending its own charge. </div>


Lemma 4.3 implies that there is a vertex u with $T(u)>0$ . Previous proofs of 4CT show that for any vertex u with $T(u)>0$ , there is a reducible configuration in the vicinity of ${u.}^{8}$ This vields a contradiction to the assumption that we have a minimum counterexample. However, we need much more for our main result of having a linear number of reducible configurations (see Theorem 3.3).

Definition 4.4. Let v be a vertex in G and let the ball $B_{k}(v)$ be the subqraph of G induced by the set of vertices at distance at most k from v. We call $B_{1}(v)$ + the wheel with center v, and $B_{2}(v)$ the cartwheel with center v.



As our discharging rules are exactly the same as those in [Ste10], we have the following result from [Ste10].



Theorem 4.5. Suppose that G is an internally 6-connected triangulation that contains a vertex v with final charge $T(v)>0$ . Then one of the D-reducible configurations in Steinberger's [Ste10] set $\mathcal{D}_{0}\subset\mathcal{D}$ is contained in the cartwheel $B_{2}(v)$ as an induced subgraph.



This result implies 4CT, since a minimal counterexample is known to be internally 6-connected (see [RSST97, RSST96]). However, there may only be a constant number of vertices with positive charge, SO this does not help us find a linear number of reducible configurations.



## 5 Extending unavoidability to the flat case 

The classic proof of the 4CT tells us that we can find a reducible configuration in the cartwheel (that is, within the second neighborhood $B_{2}(v))$ |around any positively charged vertex. However, a planar triangulation may have only a few vertices of positive charge. In fact, almost all the vertices may have final charge zero, and we refer to this as the flat case. To motivate this terminology, observe that in a large piece of the flat hexagonal tiling, all the vertices would have final charge zero. For example, this occurs with all triangulations that are dual to the class of fullerenes. Those have 12 vertices of degree 5and all others of degree 6. Positive final charge will only be found in a neighborhood around the deree-5vertices. In this case, the only other reducible configuration we will find there is a configuration in Figure 4.



However, the general flat case is much more complicated. We need thousands of additional reducible configurations to cover all cases. Formally, we say that a vertex v is fat if its final charge is zero, that is,$T(v)=0$ . In the flat case, we may need to look at a larger neighborhood. We say that the ball $B_{k}(v)$ 一is flat if all vertices in $B_{k}(v)$ are flat.



One of our main insights comes from analyzing large,flat balls. We will prove the following nontrivial generalization of Theorem 4.5.



Theorem 5.1. Suppose that G is an internally 6-connected triangulation that contains a vertex v such that $B_{12}(v)$ is flat. Then $B_{14}(v)$ contains a reducible confiquration contained in D as an induced subqraph.

Note above that to find the reducible configuration in the flat case, we have to go much beyond the cartwheel $B_{2}(v)$ considered in the classic Theorem 4.5.



Theorem 5.1 above is our main structural graph theoretic insight, but more is needed for an efficient coloring algorithm.



## 6 Triangulations and obstructing cycles 

The input to our coloring algorithm is an arbitrary triangulation that need not be internally 6-connected.For our results, we want a local view of internal 6-connectivity. Recall that a planar triangulation G is internally 6-connected if it has no obstructing cycles. In this section, we state lemmas and theorems,deferring most proofs to later sections. The main goal here is to communicate our new understanding.

Both reducible configurations and obstructing cycles help us make progress towards a 4-coloring. For the known quadratic 4-coloring algorithm [RSST96], it suffices to find one reducible configuration or 

one obstructing cycle, but in order to prove Theorem 3.3, we need to find a linear number of reducible configurations or obstructing cycles.



We will achieve this locally by finding a linear number of non-touching neighborhoods of constant size, each of which contains either a reducible configuration or an obstructing cycle. First, we need the following property of our discharging rules.



Lemma 6.1. For any triangulation G and $v\in V(G)$ , we have final charge $T(v)\;\leqslant\;60-2\cdot d_{G}(v)$ Consequent ly,$T(v)\leqslant54$ and if $d_{G}(v)\geqslant31$ ,then $T(v)\leqslant-{\textstyle\frac{2}{31}}d_{G}(v)$ 



The proof of this lemma is deferred to Section 7. The final charge of a vertex is thus linearly decreasing with the degree. The constants (e.g., 54, 31) in Lemma 6.1 are not important. The existence of an upper bound on the final charge and the degree of a vertex whose final charge is possibly positive or zero is important because we only consider neighborhoods of vertices with non-negative final charge, and now we know they have bounded degree.



### 6.1 Local neighborhoods of constant size 

Wewill carefullydefine a constant-size local neighborhood around v with $T(v)\geqslant0$ that contains a reducible configuration or an obstructing cycle and such that each local neighborhood can interfere with only a constant number of other local neighborhoods. By interference between local neighborhoods, we mean that their reducible configurations are touching or that their obstructing cycles are crossing.

Our local neighborhoods are defined in terms of (extended) degree-bounded balls:

Definition 6.2. Let v0 be a vertex in G. The k-local neighborhood around v0 has the following elements:

• The degree-bounded ball $B_{k}^{8}(v_{0})$  of the center vertex v0 is the subqraph of G induced by the set of vertices $V_{1}\subseteq V(G)$ such that for every $v_{1}\in V_{1}$ , there is a path P between v0 and $v_{1}$ of length at most k, and the degrees of the vertices of P except for the center v0 are at most 8.

• The set of boundary vertices V2 consists of the vertices $v\neq v_{0}$ of deqree at least 9 such that for every $v\in V_{2}$ , there is a path P between v0 and v of lenqth at most k and all the internal vertices of P are of degree at most 8. We define $\bar{B}_{k}^{8}(v_{0})=G[V_{1}\cup V_{2}]$ callinq it the extended degree-bounded ball around vo.



 We say an obstructing cycle C is k-local (or just local if k is clear from the context)$\mathit{i f}C\subseteq\bar{B}_{k}^{8}(v_{0})$ has at most two vertices outside (the non-extended)$B_{k}^{8}(v_{0})$ |, and if two, they have to be consecutive on C. Therefore, C has an edge uw, called the public part of C, such that $C-u-w$ is a path contained in $B_{k}^{8}(v_{0})$ (the private part of C).



We shall use the distinctions in Theorem 6.7 (i) and (ii) but not in (ii), where we assume that all vertices in $B_{12}(v)$ have degree at most 8, and then $\widehat{B_{12}^{8}(v)}\stackrel{\frown}{=}\bar{B}_{12}^{8}(v)=\widehat{B_{12}(v)}$ 

If $d(v_{0})$ and k are bounded above by a constant, then this leads to neighborhoods of constant size.

Lemma 6.3. For every $k\geqslant0$ , we have $|\bar{B}_{k}^{8}(v_{0})|<5^{k}d(v_{0})$ 

Proof. For $j\geqslant1$ , let $S_{j}=V(B_{j}^{8})\backslash V(B_{j-1}^{8})$ and $\bar{S}_{j}=V(\bar{B}_{j}^{8})\backslash V(\bar{B}_{j-1}^{8})$ , where all sets are considered around $v_{0}$ . We claim that for every $j\geqslant2,\;|S_j|\leqslant|\bar{S}_j|\leqslant5|S_{j-1}|$ . For each $v\in\bar{S}_{j}$ , pick one of its neighbors in $S_{j-1}$ ,say u. Note that u has a neighbor w ∈$S_{j-2}$ and has two more neighbors u1, u2 that are in the two triangles containing the edge uw. Clearly, u1, u2 belong to $\bar{B}_{j-1}$ and hence are not in $\bar{S}_{j}$ Consequently, since $d(u)\leqslant8$ , u has at most 5 neighbors in $\bar{S}_{j}$ . This easily implies that $|\bar{S}_j|\leqslant5|\stackrel{s}{S_{j-1}}|$ and hence $|\dot{\bar{S}}_{j}|\leqslant5^{j-1}\overset{\frown}{d(v_{0})}$ 



Let us now consider the cardinality of $V(\bar{B}_{k}^{8})$ 1. The claim of the lemma is easy for $k\leqslant1$ , so we may assume that $k\geqslant2$ and proceed with induction. Since $V(\bar{B}_{k}^{8})=\bar{S}_{k}\cup V(\bar{B}_{k-1}^{8})$ 1,the induction hypothesis and the claim derived above give that $|\bar{B}_{k}^{8}|\leqslant|\bar{S}_{k}|+|\bar{B}_{k-1}^{8}|\overset{\sim}{\underset{}{}\leqslant}5^{k-1}d(v_{0})+\overset{\sim}{5^{k-1}}d(v_{0})<5^{k}d(v_{0})$ □

Definition 6.2 may seem overly complicated, so below we justify this definition, which will be used in the main technical result, Theorem 6.7.



By inspection of the discharging rules (see Section 7), we will prove:

Lemma 6.4. Let v be a vertex in G and vu any incident edge. The amount of charge,$\phi(v,u)$ and $\phi(u,v)$ sent along this edge is completely determined by the graph structure of the extended degree-bounded ball $\bar{B}_{2}^{8}(v)$ 1. Since all discharging over edges incident to v is determined by $\bar{B}_{2}^{8}(v)$ , it follows that $\bar{B}_{2}^{8}(v)$ also determines the final charge T(v).



Our discharging rules thus act within the extended degree-bounded ball $\bar{B}_{2}^{8}(v)$ , and many of the rules are affected by high-degree boundary vertices, so these are important for the final charge of v.

However, if we wanted local neighborhoods to have disjoint extended degree-bounded balls, we would face the issue that a linear number of them could intersect at a single high-degree vertex. We therefore want to claim that it suffices that the non-extended degree-bounded balls are non-touching.

It suffices to consider obstructing cycles that are 2-local. More precisely, in Section 11, we will prove:

Lemma 6.5. For any v, if $\bar{B}_{2}^{8}(v)$ has no 2-local obstructinq cycle and no reducible confiquration from $\mathcal{D},^{9}$ then $\bar{B}_{2}^{8}(v)$ has no obstructing cycle.



Recall that $\bar{B}_{2}^{8}(v)$ not having an obstructing cycle and not having vertices of degree 3 or 4 (both D-reducible) makes it locally equivalent to being internally 6-connected. The big advantage of working with local obstructing cycles is:

Lemma 6.6.$\mathit{I f}\:\bar{B}_{k_{0}}^{8}(v_{0})$ has a k0-local obstructing cycle $C_{0}$ , and $\bar{B}_{k_{1}}^{8}(v_{1})$ has a $k_{1}$ -local obstructing cycle $C_{1}$ and if $B_{k_{0}}^{8}(v_{0})$ and $B_{k_{1}}^{8}(v_{1})$  do not touch, then $C_{0}$ and $C_{1}$ are non-crossing. Moreover, they can only intersect in the public parts, while their private parts do not touch.



Proof. By definition, the private parts of $C_{0}$ and $C_{1}$ are contained in $B_{k_{0}}^{8}(v_{0})$ and $B_{k_{1}}^{8}(v_{1})$ , respectively.Since these degree-bounded balls do not touch, neither can the private parts of the cycles. Therefore,$C_{0}\cap C_{1}$ is contained in a single edge (the public part of one of them). Two such cycles cannot cross in the plane.



### 6.2 Main technical result 

With the above understanding of the local neighborhood, we can now state the generalization of Theorems 4.5 and 5.1, which we want to prove in the rest of the paper:

Theorem 6.7. Let G be a triangulation and $v\in V(G)$ 1. Suppose that $B_{2}^{8}(v)$ contains no vertices of degree less than 5.



(i) If v has positive final charge,$T(v)>0$ , and $\bar{B}_{2}^{8}(v)$ contains no local obstructinq cycles, then $B_{2}^{8}(v)$ 一contains a reducible confiquration in $\mathcal{D}.^{10})$ 1.



(ii) If $d(v)\geqslant9$ and $T(v)=0$ ,and $\bar{B}_{2}^{8}(v)$ contains no local obstructing cycles, then $B_{2}^{8}(v)$ contains a reducible configuration from D.



(iii) If $d(v)\leqslant8$ , and all vertices in $B_{12}(v)$ have deqree at most 8, and have final charqe 0, then either (1)$B_{12}(v)$ contains an obstructing cycle, or 



(2)$B_{12}(v)$ contains a reducible confiquration in D.

If we exclude both, obstructing cycles and vertices of degree less than 5, then $\bar{B}_{2}^{8}(v)$ is locally internally 6-connected (meaning that $\bar{B}_{2}^{8}(v)$ is a configuration in some other internally 6-connected triangulation.)Thus, Theorem 6.7 (i) is just a more specific version of Theorem 4.5 from [Ste10]. We use the same discharging rules, and the proof is the same as in [Ste10]. In addition, we have rerun the computer-based proof from [Ste10] to show that when it finds a reducible configuration in $B_{2}(v)$ with a vertex of degree more than 8,then this vertex is the ball center v.



Theorem 6.7 (ii) and (ii) are the fundamental new contributions of this paper, with (ii) being by far the hardest. Note that they imply Theorem 5.1, which assumes no obstructing cycles. To see this,consider a vertex v such that all vertices in $B_{12}(v)$ have final charge zero. If v has degree at least 9, then the statement follows immediately from Theorem 6.7 (ii). Suppose instead that v has degree at most 8.If all vertices in $B_{12}(v)$ also have degree at most 8, then Theorem 6.7 (iii) applies. Otherwise, we have 

some zero-charge vertex $v^{\prime}$ in $B_{12}(v)$ having degree at least 9, and then Theorem 6.7 (ii) applied at the vertex $v^{\prime}$ is used. Note that the resulting configuration is contained in $B_{14}(v)$ 

We note that for case (iii), the number of possible configurations for $\bar{B}_{12}^{8}$ is enormous. We have at most $8\cdot5^{12}$ vertices, including up to $8\cdot5^{11}$ boundary vertices, and for each of these we must choose a degree between 5 and 9, for a total of.$5^{11\cdot5^{12}}$ options. This is far beyond what a computer can handle.so our proof requires a careful combination of human reasoning and computational power.

### 6.3 Finding a linear number of reducible configurations or obstructing cycles 

We want to find a linear number of reducible configurations or obstructing cycles so as to prove Theorem 3.3, assuming all the results claimed above. First, we show the following.

Lemma 6.8. In each of the cases in Theorem 6.7, we can find in constant time one of the reducible configurations or obstructing cycles that can be used in Theorem 3.3.



Proof. First, we look for a k-local obstructing cycle in $\bar{B}_{k}^{8}(v)$ where $k=2$ in (i) and (ii), and $k=12$ in (iii). We note that case (iii) is a bit simpler in that $B_{12}^{8}(\stackrel{\sim}{v)}\stackrel{\sim}{=}\bar{B}_{12}^{8}(v)=B_{12}(v)$ , but our argument works even if this is not the case. The cycle has to be local, which means that it can be found by starting from some vertex in $u\in B_{k}^{8}(v)$ and following a path of length at most 2 inside $B_{k}^{8}(v)$ to some vertex $w\in B_{k}^{8}(v)$ 1. Finally, we add arbitrary edges $u u^{\prime}$ and ww′ incident with u and w. Here $u^{\prime}$ and $w^{\prime}$ (cid:12)may both be high degree vertices from $\bar{B}_{k}^{8}(v)$ . Finally, we check, in constant time, if $u^{\prime}$ and $w^{\prime}$ are neighbors.Since all the branching is done via vertices of degree at most 8 and $B_{k}^{8}(v)$ has constant size, we find any local obstructing cycle in constant time. If we find one, we return the shortest one, which we claim is chord-free. More precisely, if we had an obstructing cycle C with a chord,then the chord would split it into two shorter cycles of length at most 4. One of these would, on the inside, have one of the vertices that were inside C, implying that it is a shorter obstructing cycle. If our chordless local obstructing cycles come from local neighborhoods with non-touching private parts in degree-bounded balls as in Lemma 6.6, then they will satisfy all the requirements for obstructing cycles in Theorem 3.3.

We may now assume that there is no k-local obstructing cycle in $\bar{B}_{k}^{8}(v)$ ,but by Lemma 6.5, this also implies that there is no obstructing cycle in $B_{k}^{8}(v)$ 1. Since $B_{k}^{8}(v)$ has constant size, we can easily, in constant time, check if it contains one of the constantly many reducible configurations D from our finite set D described in Lemma 3.2. The configurations from D all satisfy the conditions of Lemma 3.1, so we conclude that D is also induced, as stated in Theorem 3.3.



□

Accounting.We now show that Theorem 6.7 and Lemma 6.1 implya linear number of reducible configurations or obstructing cycles that are sufficiently far apart, as detailed in Theorem 3.3.

First, we consider the case where we have a linear number of vertices v satisfying the final-charge condition in (i) or (ii) of Theorem 6.7, that is, either v has positive final charge or v has final charge zero and degree at least 9. Theorem 6.7 states that we can find a local obstructing cycle in $\bar{B}_{2}^{8}(v)$ or a reducible configuration from D in $B_{2}^{8}(v)$ 



Let U be the set of vertices satisfying the final-charge condition in (i) or (ii). Iteratively, we will construct a subset $U^{*}$ of vertices v with non-touching non-extended $B_{2}^{8}(v)$ 1. We also reduce U iteratively.We construct $U^{*}$ such that the reducible configurations inside diferent $B_{2}^{8}(v)$ 1,$v\in U^{*}$ ,will be nontouching, and by Lemma 6.6, local obstructing cycles are non-crossing.



The construction of $U^{*}$ and the reduction of U are as follows: If the current U is non-empty, we move an arbitrary vertex v from U to $U^{*}$ and remove all vertices in $\bar{B}_{5}^{8}(v)\cap U$ from U.

By Lemma 6.1, the maximum degree (c $d(u)$ among all vertices u ∈ U is at most 30, and this implies that the maximum number of vertices in $\bar{B}_{5}^{8}(v)\cap U$ is at most $2\cdot30\cdot5^{5}=O(1)$ ,so if U is of linear size, then so is (b $U^{*}$ . Each vertex in $U^{*}$ gives a reducible configuration or an obstructing cycle in its cartwheel. Therefore, we get a linear number of non-crossing obstructing cycles or a linear number of pairwise non-touching reducible configurations (if U is of linear size).



We may thus assume that there is only a sublinear number of vertices with positive final charge or with final charge zero and degree greater than 8. We still let U denote the set of these vertices, SO $|U|=o(n)$ . We claim that the set W of vertices satisfying the final-charge condition in (iii) in Theorem 6.7 must be linear in size.



For our analysis, it is useful to define $V^{-}=\{v\in V(G)\mid T(v)<0\}$ and $V^{+}=\{v\in V(G)\mid T(v)>0\}$ We note that $U=V^{+}\cup\{v\in V(G)\mid T(v)=0$ and $d(v)\geqslant9\}$ . The set W is the set of vertices w that satisfy the final-charge condition in (iii) of Theorem 6.7, that is, W is the set of vertices such that all vertices in $B_{12}(w)$ have degree at most 8 and final charge 0. This means that W must be the set of vertices that are not in $B_{12}^{8}(v)$ for any v ∈$V^{-}\cup U$ . By Lemma 6.3,$|B_{12}^{8}(v)|<d(v)\cdot5^{12}=O(d(v))$ I, so we conclude that $\begin{array}{r}{|W|=n-O\bigl(\sum_{v\in V^{-}\cup V^{+}}d(v)\bigr)}\end{array}$ 



By Lemma 6.1, the maximum degree in $V^{+}$ is at most 30, so trivially $\begin{array}{r}{\sum_{v\in V^{+}}d(v)=O(|V^{+}|)}\end{array}$ 1. The challenge is to limit the total degree of the negatively charged vertices.



#### Lemma 6.9. ∑veV − d(v) = O(|V +|)

Proof. By Lemma 6.1, the maximum charge is at most 54, so $\textstyle\sum_{v\in V^{+}}T(v)\leqslant54|V^{+}|$ . By Lemma 4.3,the total charge is 120, so the positive charges dominate the negative charges, that is.$\textstyle-\sum_{v\in V^{-}}T(v)<$ $\textstyle\sum_{v\in V^{+}}T(v)$ .Since $T(v)\leqslant-1$ for $v\in V^{-}$ ,we know $-T(v)\geqslant1$ For $d(v)\leqslant30$ 1, we trivially have $d(v)\leqslant30\leqslant-31T(v)$ 1. Finally, by Lemma 6.1 (with $d(v)\geqslant31)$ , we have $T(v)\leqslant60-2d(v)$ for all vertices. Thus, if v has a negative charge, then this implies that $T(v)\leqslant-2d(v)/31$ .. We conclude that 

$$\sum_{v\in V^{-}}d(v)\leqslant-\sum_{v\in V^{-}}31T(v)<31\sum_{v\in V^{+}}T(v)\leqslant31\cdot54\cdot|V^{+}|.$$

□

$$\begin{array}{r}{\sum_{v\in V^{-}\cup V^{+}}d(v)=O(\left|V^{+}\right|)}\end{array} .Since $$

$$V^{+}\subseteq U $$

$$|U|=o(n) ,it $$

$$|W|=n-o(n) 1. Now, for each v ∈ W, since it satisfies the final-charge condition in Theorm $$

$$B_{12}(v) have degree at most 8. We get one of two possibilities: (1)$$

Like we did for U, we now want to identify a subset $W^{*}\subseteq W$ such that the non-extended $B_{12}^{8}(v)$ ,for $v\in W^{*}$ , are non-touching. This is done as follows. While W is non-empty, we move an arbitrary vertex w from W to $W^{*}$ and remove $\bar{B}_{25}^{8}(w)$ from W. Each time, by Lemma 6.3, we remove at most 8.525vertices from W, so we end up with $\widehat{|W^{*}|}=\Omega(|W|)=\Omega(n)$ 1, and the vertices w in $W^{*}$ have non-touching 

$B_{12}^{8}(v)$ 



$$\bar{B}_{12}^{8}\dot{(}v)$$

$$\overset{\cdot}{(2)}{}^{\cdot}B_{12}^{8}(v)$$

We now apply Theorem 6.7 (iii) to all vertices in $W^{*}$ , getting one of the outcomes (1) and (2). By Lemma 6.6, the obstructing local cycles from (1) are non-crossing, and it also follows that the D-reducible configurations from (2) are non-touching.



This completes the proof of Theorem 3.3 assuming our Theorem 6.7 and Lemma 6.1, both of which are yet to be proved.



Organization of the rest of the paper. In Sections 7–8, we prove our main technical result, Theorem 6.7. We will make it clear that some parts of the proof require a computer to check a finite number of cases. In the appendix, we provide details of the pseudo-code, so it can be verified that it does the claimed test.



In Sections 9–11, we discuss how to combine intersecting near-triangulations and corresponding configurations in order to make effective computational tasks when dealing with multiple configurations containing the same edge in the unavoidability part of the proof. Finally, Sections 12 and 13 give details about derandomization of our main computational tasks leading to the near-linear 4-coloring algorithm.

## 7 Discharging 

We will now consider discharging over edges and their impact on the final charge. First, we consider an arbitrary triangulation with no restrictions on obstructing cycles or reducible configurations.

Lemma 7.1. Consider an arbitrary trianqulation G and let uv be any oriented edge. Then $\phi(u,v)\leqslant8$ Moreover, if $\phi(u,v)=8$ ,then $\bar{B}_{2}^{8}(u)\cap\bar{B}_{2}^{8}(v)$ contains the graph in Figure 7, where u and v are the marked vertices.



Sketch of computer-assisted proof. The proof uses a computer to check how the discharging rules from Figure 6 can be combined so as to send maximal charge from u to v. For an upper-bound, we only need 

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//2e1fd69b-f1ce-4aed-85a7-901f3fa15be8/markdown_0/imgs/img_in_image_box_528_145_638_314.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A19%3A00Z%2F-1%2F%2F033ff5ca66daf17789ed46574c41e8017f92b26d9c297bbbed6565aca047ca50" alt="Image" width="9%" /></div>


<div style="text-align: center;">Figure 7: A vertex u sends charge eight to v using the first four rules, each with two orientations except the first one which by itself sends charge 2. The Birkhof diamond configuration is easily spotted in this case. </div>


to consider rules sending charge from u to v (ignoring that there could also be charge sent from v to u).More details on how we can combine the rules will be provided in Section 9. It appears that there is precisely one possibility with the maximum discharge of 8. That case is shown in Figure 7.□

We can now prove the statement of Lemma 6.1.

Lemma 6.1 For any triangulation G and $v\in V(G)$ ,we have $T(v)\leqslant60-2\cdot d_G(v)$ 1. Consequently,$T(v)\leqslant54$ and if $d_{G}(v)\geqslant31$ ,then $T(v)\leqslant-{\textstyle\frac{2}{31}}d_{G}(v)$ 



Proof. Let $u_{i}(0\leqslant i<d_{G}(v))$ be the neighbors of v listed in the clockwise order of the embedding of a given triangulation G. By Lemma 7.1,$\textstyle\sum\phi(u_{i},v)\leqslant8\cdot d_{G}(v)$ . As we start with $T_{0}(v)=10(6-d_{G}(v))$ ,it follows that $T(v)\leqslant10\cdot(6-d_{G}(v))+8\cdot d_{G}(v)=60-2d_{G}(v)\leqslant54$ :since $d_{G}(v)\geqslant3$ for all $v\in V(G)$ It is also easy to conclude that if $d_{G}(v)\geqslant31$ ,then $T(v)\leqslant-{\textstyle\frac{2}{31}}d_{G}(v)$ ：$T(v)\leqslant-{\textstyle\frac{2}{31}}d_{G}(v)$ 



Next, we prove the statement of Lemma 6.4.

Lemma 6.4 Let v be a vertex in G and vu any incident edge. The amount of charge $\phi(v,u)$ and $\phi(u,v)$ sent along this edge is completely determined by the graph structure in the extended degree-bounded ball $\bar{B}_{2}^{8}(v)$ . Since all discharging rules over edges incident to v are determined, this also determines the final charge $T(v)$ 



Proof. We consider rules sending charge from u to v. Inspecting every rule from Figure 6, we see that every vertex can be reached by a path in the near-triangulations of length at most two from u (v,resp.) and where the internal vertex, if any, is of degree at most 8. Those rules are thus contained in $\bar{B}_{2}^{8}(\vec{v})\cap\bar{B}_{2}^{8}(u)$ 1.



We can obtain a stronger bound on the discharge over an edge if we rule out local obstructing cycles and reducible configurations.



Lemma 7.2. Let uv be an oriented edqe in G. Suppose that $B_{2}^{8}(v)$  has no obstructinq cycle and no reducible confiqurations from D. Then $\phi(u,v)\leqslant5$ . Moreover, if $\phi(u,v)=5$ then $\bar{B}_{2}^{8}(v)$ contains one of the qraphs shown in Fiqure 8 (where uv is marked with an arrow pointinq from u toward v).

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//2e1fd69b-f1ce-4aed-85a7-901f3fa15be8/markdown_0/imgs/img_in_image_box_162_1175_971_1382.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A19%3A01Z%2F-1%2F%2F85fbae9c5d1357a1b24be2073f24c44aa41d507616f19f2956d9aef718e427fc" alt="Image" width="67%" /></div>


<div style="text-align: center;">Figure 8: The cases where a vertex sends charge five even with no local obstructing cycles and no reducible configurations in $\bar{B}_{2}^{8}(u)\cap\bar{B}_{2}^{8}(v)$  </div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//54a6e0be-664a-4b5c-a866-f936302cd37a/markdown_0/imgs/img_in_image_box_521_144_665_255.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A17%3A55Z%2F-1%2F%2Fe90aaa86b1caab981bf3fc62083a4a991f59d5c3cfc20682e9b6e6ca2b9bb8da" alt="Image" width="12%" /></div>


<div style="text-align: center;">Figure 9: The D-reducible configuration from D used in the proof of Lemma 7.3.</div>


Sketch of computer-assisted proof. First, we make the simple observation that every rule R in R satisfies $\delta_{R}^{+}(s(R))\leqslant8$ , so a vertex of degree at least nine sends no charge. Thus, we can assume $d(u)\leqslant8$ and u ∈$B_{2}^{8}(v)$ 



Applying Lemma 6.4 to both u and v, we get that the charge sent over uv in both directions is determined by $\bar{B}_{2}^{8}(v)\cap\bar{B}_{2}^{8}(u)$ 1. Since $\bar{B}_{2}^{8}(v)$ has no local obstructing cycle, we know that there is no obstructing cycle in $B_{2}^{8}(v)$ 



Now, as in the proof of Lemma 7.1, we get a computer to check how we can combine the discharging rules from Figure 6 using a simple branching program. However, this time we give up a combination if it implies that $B_{2}^{8}(v)$ contains either an obstructing cycle or a reducible configuration from D. This is seen in Figure 7 where the combined rules sending charge 8 contain the Birkhoff diamond, which is a reducible configuration in D 



The computer found that the maximum discharge is 5. The maximizing configurations with no reducible configurations from D are collected in Figure 8.□

Using our stronger discharging bound, we can now handle vertices of degree down to 12.

Lemma 7.3. Suppose that v is a vertex in G of degree at least 12 and with final charge $T(v)\geqslant0$ . Then $B_{2}^{8}(v)$ contains an obstructing cycle or a reducible configuration from D.

Proof. For the proof by contradiction, suppose that there are no obstructing cycles and no reducible configurations as claimed. By Lemma 7.2, for each vertex u,$T(u)\leqslant10\cdot(6-d_G(u))+5\cdot d_G(u)$ $60\mathrm{~-~}5\cdot d_{G}(u)$ The only possibility is a vertex v such that $d_{G}(v)=12$ and $\phi(u_{i},v)=5$ for all its neighbors ui $(0\leqslant i<12)$ ,where $u_{0},\ldots,u_{11}$ are listed in clockwise order around v. From Figure 8, we immediately get that if ui sends charge 5 to v, then one of its neighbors, say,$u_{i+1}$ , has degree 5. But if $u_{i+1}$ has degree 5 and sends charge 5 to v, then, again by Figure 8, its neighbor $u_{i}$ has degree 5. Thus we conclude that all neighbors $u_{0},\ldots,u_{11}$ of v have degree 5, but then we see that the configuration in D shown in Figure 9 is contained in $B_{1}^{8}(v)\subseteq B_{2}^{8}(v)$ , a contradiction.



## 8 Reducible configurations around low-degree vertices 

Cartwheel enumeration. Our basic use of computers is for the following cartwheel enumeration: for a center vertex v of prescribed bounded degree d(v) and final charge $T(v)\geqslant0$ , assuming there are no local obstructing cycles, enumerate all possible configurations of $\bar{B}_{2}^{8}(v)$ Iwhere v gets the prescribed final charge and where no reducible configuration from D is found in $B_{2}^{8}(v)$ .We note here that by Lemma 6.4,$\bar{B}_{2}^{8}(v)$  determines the final charge of v. For the center v, the maximal degree we consider here is 11(for larger degrees we have Lemma 7.3), and for other vertices in $\bar{B}_{2}^{8}(v)$ it does not matter if the degree is 9 or larger, so it suffices to consider degrees up to 9. Thus we only have to consider a finite number of extended degree bounded cartwheels, but the number is large: even if we exploit that the minimum degree is 5,the number of such cartwheels is bigger than $2^{100}$ '.For each of these cartwheels, we have more than 8200 reducible configurations in D to look after, so the number of combinations is far to large for any computer to handle. We therefore have to design an analysis that identifies large groups of cartwheels that can be efficiently checked together. The cartwheel enumeration algorithm is described in Section 11.



For the classic 4CT proof, it suffices to consider 2-local neighborhoods (c.f. Theorem 4.5), but here we need to consider much larger neighborhoods (up to 12-local in Theorem 6.7 (iii)), and to do so, we rely on human reasoning.



Lemma 8.1. Let v be a vertex in G such that there are no local obstructing cycles in $\bar{B}_{2}^{8}(v)$ 1. Suppose that one of the followinq holds:

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//291f39d3-7283-493a-81f5-f67fd6dee407/markdown_0/imgs/img_in_image_box_352_138_838_388.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A18%3A06Z%2F-1%2F%2Fb0d8c030752ce5a67f64d86e6752ccc746dc837f96111f1db601132d92d6e7d2" alt="Image" width="40%" /></div>


<div style="text-align: center;">Figure 10: D-reducible configurations from D used in the proof of Lemma 8.2.</div>


$$\mathit{1.}\quad9\leqslant d_{G}(v)\leqslant11\quad{a n d}\quad T(v)\geqslant0,$$

$$2.\ 7\leqslant d_{G}(v)\leqslant8\ \mathit{and}\ T(v)>0,\ or $$

3.$7\leqslant d_{G}(v)\leqslant8$ and $T(v)=0$ and all neighbors of v have degree at most 6.

Then the degree-bounded ball $B_{2}^{8}(v)$ contains a D-reducible confiquration from D. Forthecases where $T(v)>0$ , we only need configurations from $\mathcal{D}_{0}$ 



Sketch of computer-assisted proof. The proof just does the above cartwheel enumeration to check that there are no counterexamples □

We are now ready to prove the first two cases of Theorem 6.7.

Theorem 6.7. Let G be a trianqulation and $v\in V(G)$ 1. Suppose that $B_{2}^{8}(v)$ contains no vertices of degree less than 5.



(i) If v has positive final charge,$T(v)>0$ ,and $\bar{B}_{2}^{8}(v)$ contains no local obstructing cycles, then $B_{2}^{8}(v)$ |contains a reducible configuration in $\mathcal{D}_{0}\subset\mathcal{D}$ 



(ii) If $d(v)\geqslant9$ and $T(v)=0$ ,and $\bar{B}_{2}^{8}(v)$ contains no local obstructing cycles, then $B_{2}^{8}(v)$ contains a reducible configuration from D.



Proof. First, we note that (ii) follows directly from Lemma 7.3 and Case 1 of Lemma 8.1.

To get (i), we also need Case 2 of Lemma 8.1, but we are still missing the case where v has degree at most 6 and positive final charge. However, this cannot happen, for if v has degree 5 or 6, then it has final charge 0 as proved in [Ste10], where exactly the same discharging rules as here are used.

We now begin examining vertices, whose final charge is 0, starting from a simple low-degree case that we can handle by hand 



Lemma 8.2. Suppose that v is a vertex in G such that all vertices at distance at most 2 from v are of degree at most 6. Then $B_{2}(v)$ ,!has an obstructing cycle or a reducible configuration from D.

Proof. A vertex of degree at most 4 is by itself a D-reducible configuration in D, so we can assume that all vertices in $B_{2}(v)$ are of degree five and six. Then a configuration in Figure 10 is contained in the degree-bounded ball $B_{2}^{8}(v)$ , except if v has degree five and is surrounded by neighbors of degree exactly six. If this is the case, then any one of the neighbors of v and all its neighbors constitutes one of the configurations in Figure 10, which is in D.□

The goal of the rest of this section is to prove Theorem 6.7 (iii), which assumes that all vertices in $B_{12}(v)$ have degree at most 8 and that $B_{12}(v)$ contains no obstructing cycles. This implies that for each vertex $u\in B_{10}(v)$ ,we have $B_{2}^{8}(u)=\bar{B}_{2}^{8}(u)\stackrel{\frown}{=}B_{2}(u)$ 



When dealing with a vertex v of degree 7 or 8 and final charge 0, we will not always be ableto find obstructing cycles or reducible configurations in its cartwheel $B_{2}(v)$ 1. Instead we have to consider combinations of neighboring cartwheels as illustrated in Figure 11.



<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//0d5dc104-9537-4b6d-bbc2-5363f733a1d2/markdown_0/imgs/img_in_image_box_286_142_901_315.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A18%3A43Z%2F-1%2F%2F48a6c49e024de107b19493386fa909a9438b1ac39ac783878ebc3cb9a1bf8ec9" alt="Image" width="51%" /></div>


<div style="text-align: center;">Figure 11: An example combining two cartwheels, neither of which contains a reducible configuration,but where the combination contains one; namely Birkhoff's diamond. </div>


A vertex of degree 8. We now require some key technical lemmas, whose proofs are again computerassisted. The first lemma applies whenever we have a vertex v of degree 8, and all vertices in $B_{1}(v)$ have final charge 0 and all vertices in $B_{3}(v)$ have degree at most 8.



Lemma 8.3. Let v be a deqree-8 vertex and suppose that all vertices in $B_{3}(v)$ have degree at most 8.Let $V_{0}$ be a vertex-set of G consisting of v together with one or two neighbors as defined in one of the following cases:

(i)$V_{0}$ consists of two adjacent vertices, both of degree 8.

In the two cases below, we assume that v has no degree-8 neighbor.

(ii)$V_{0}$ consists of two adjacent vertices v and $v^{\prime}$ , where $d_{G}(v)=8,d_{G}(v^{\prime})=7$ , and all other neighbors of v have deqree at most 6.



(ii)$V_{0}$ consists of a path of length exactly two with vertex degrees7,8,7, where the two degree-7neighbors of the degree-8 vertex v are as close as possible in the successor order around v.

Suppose that each vertex $u\in V_{0}$ has $T(u)=0$ . Then G has an obstructing cycle or a reducible configuration from D in the union of the cartwheels $\textstyle B=\bigcup_{u\in V_{0}}B_{2}(u)$ |, except for a single special case within (iii),where v is the middle vertex of a 7-8-7 path constituting $V_{0}$ and v is also the center in the configuration X in G depicted in Fiqure 12.



<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//0d5dc104-9537-4b6d-bbc2-5363f733a1d2/markdown_0/imgs/img_in_image_box_509_932_678_1058.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A18%3A44Z%2F-1%2F%2Febbecabdccd29807f6f2e9d073ab86b45b4d224f6d65063a2bce6171604b7563" alt="Image" width="14%" /></div>


<div style="text-align: center;">Figure 12: The exceptional configuration X in Lemma 8.3. This configuration is not reducible, but it is so special that it will help us in other ways. </div>


Sketch of computer-assisted proof. We explain briefly how to proceed. First, we use our cartwheel enumeration for a vertex u of prescribed degree 7 or 8 and final charge 0, and we use only vertices of degree at most 8. This vields all possible configurations of such cartwheels $B_{2}(u)$ with no obstructing cycles or reducible configurations from D, and such that u has final charge 0.



Now we systematically try to combine these configurations into $\textstyle\bigcup_{u\in V_{0}}B_{2}(u)$ for the different possible cases for $V_{0}$ described in the lemma. If the configurations for the different $B_{2}(u)$ are generated independently, then typically it will not be possible to combine them. However, those that correspond to the balls in a concrete triangulation G must be combinable. Details on how we can combine configurations are found in Section 9. Next, we check if any configuration in D is contained in the combined configuration.Figure 11 shows an example where we combine degree-bounded balls around two neighboring degree 8vertices and find a configuration from D.



The computer did not always find a configuration from D. However, in all cases where this was not the case, there is the exceptional configuration X shown in Figure 12.



Lemma 8.3 has the following consequence.

Lemma 8.4. Let v be a degree-8 vertex in G. If every vertex in $B_{3}(v)$ has final charqe 0 and all vertices in $B_{5}(v)$ have degree at most 8, then $B_{5}(v)$ contains an obstructing cycle or a reducible configuration in D.



Proof. If $B_{2}(v)$ does not contain X, we can apply Lemma 8.3 to v because every vertex in $B_{1}(v)$ has final charge 0 and all vertices in $B_{3}(v)$ have degree of at most 8.



Let $v^{\prime}$ be one of the degree-8 vertices in X at distance 2 from v. We can apply Lemma 8.3to $v^{\prime}$ because every vertex in $B_{1}(v^{\prime})\subseteq B_{3}(v)$ has final charge 0, and all vertices in $B_{3}(v^{\prime})\subseteq B_{5}(v)$ have degree of at most 8. Therefore, if $B_{3}(v^{\prime})$ does not contain an obstructing cycle or a reducible configuration from D, then it contains X, that is, we have a copy of X centered both at v and at $v^{\prime}$ , and we call the later copy $X^{\prime}$ . Having a copy $X^{\prime}$ of X centered at $v^{\prime}$ ,there has to be at least two degree-5 neighbors of.$v^{\prime}$ between degree-7 neighbors of $v^{\prime}.$ So we must have the degree-5 vertex w added on one side of X, as shown in the middle of Figure 13. This means that we have the D-reducible configuration depicted on the right side of Figure 13.□

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//49e5a9fc-5f06-4f17-9425-b0d46177c9bb/markdown_0/imgs/img_in_image_box_396_544_792_690.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A22%3A09Z%2F-1%2F%2F6eb0d10a0541ef849479821b7800c4fd41e49029583b74ceef44836840fcfbe7" alt="Image" width="33%" /></div>


<div style="text-align: center;">Figure 13: The exceptional configuration X with an added external vertex of degree 5 that is adjacent to a vertex of degree 8 contains a blue-colored reducible configuration from D, as illustrated in the right figure. </div>


Maximum degree 7. We will now focus on the cases where the maximum degree is 7. We will have a special interest in the configuration $T_{7^{3}}$ defined as the single facial triangle, all of whose vertices have degree 7. Using computers, we will prove the following two lemmas.



Lemma 8.5. Suppose G has a $T_{7^{3}}$ with vertices v1v2v3, all of which have final charge 0. Let $B\:=\:$ $\textstyle\bigcup_{i=1}^{3}B_{2}(v_{i})$ 1. If all vertices in B have deqree at most 7, then B has an obstructinq cycle or a reducible configuration in D (this is where we need the configuration in Figure 5, which is not contained in any single $B_{2}(v_{i})\big)$ 



Lemma 8.6. Let v be a deqree-7 vertex and suppose that all vertices in $B_{3}(v)$ have deqree at most 7. Let $V_{0}$ be a vertex-set of G consisting of a vertex v of degree 7 together with one or two degree-7 neighbors as defined in one of the following cases:

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//49e5a9fc-5f06-4f17-9425-b0d46177c9bb/markdown_0/imgs/img_in_image_box_243_1153_942_1408.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A22%3A11Z%2F-1%2F%2Fe5eb8e90bc1b42f275b200eca6f0650d5f3447c3a26021a8e07bf2a6bae5a15b" alt="Image" width="58%" /></div>


<div style="text-align: center;">Figure 14: An example where combining three degree-bounded balls around $T_{7^{3}}$ needs our D-reducible configuration of radius 3. </div>


(i) If v has only one degree 7 neighbor v′ and all other neighbors have lower degrees, then $V_{0}=\{v,v^{\prime}\}$ 

(ii) Otherwise,$V_{0}$ consists of three degree-7 vertices on a path of length exactly two.

Suppose that each vertex u ∈$V_{0}$ has final charge 0. Then $\begin{array}{r}{B=\bigcup_{u\in V_{0}}B_{2}(u)}\end{array}$ contains an obstructinq cycle or a reducible configuration from D or a $T_{7^{3}}$ 



Sketch of computer-assisted proof of Lemma 8.5 and 8.6. The process of checking this proof is similar to Lemma 8.3 handling the degree-8 cases.□

Note that in one case checked in the proof of Lemma 8.5, we find the radius-3 configuration from Figure 5; see Figure 14.



By using Lemmas 8.5 and 8.6, we can prove the following result.

Lemma 8.7. Let v be a degree-7 vertex in G. If every vertex in $B_{3}(v)$ has final charge 0 and all vertices in $B_{5}(v)$ have degrees of at most $7,$ then $B_{5}(v)$ contains an obstructing cycle or a reducible configuration in D.



Proof. If $B_{3}(v)$ does not contain $T_{7^{3}}$ , we can apply Lemma 8.6 to find an obstructing cycle or a reducible configuration from D because every vertex in $B_{1}(v)$ has the final charge 0 and all vertices in $B_{3}(v)$ have degrees of at most 7.



Thus we may assume that $B_{3}(v)$ contains $T_{7^{3}}$ with vertices $v_{1}v_{2}v_{3}$ .Then we can apply Lemma 8.5to v1v2v3 because every vertex in $v_{1}v_{2}v_{3}\subseteq B_{3}(v)$ has final charge 0 and the vertices in $\textstyle B=\bigcup_{i=1}^{3}B_{2}(v_{i})\subseteq$ $B_{5}(v)$ have degrees of at most 7.



Combining Lemma 8.2, 8.4, and 8.7 implies the remaining case of Theorem 6.7.

Theorem 6.7. Let G be a triangulation and $v\in V(G)$ 1. Suppose that $B_{2}^{8}(v)$ contains no vertices of degree less than 5.



(iii)$\mathit{I f}\:d(v)\leqslant8$  and all vertices in $B_{12}(v)$ have degree at most 8, and have final charge 0, then either (1)$B_{12}(v)$ contains an obstructing cycle, or $(2)\;B_{12}(v)$ contains a reducible configuration in D.

Proof. If $d(v)=8$ , we can directly apply Lemma 8.4 to v. We consider the case that $d(v)=7$ . If $B_{5}(v)$ contains no vertex of degree 8, we can apply Lemma 8.7 to v. Otherwise, let $v^{\prime}$ be a vertex of degree 8in $B_{5}(v)$ . We can apply Lemma 8.4 to $v^{\prime}$ because every vertex u ∈$B_{3}(v^{\prime})\subseteq B_{8}(v)$ has final charge 0 and all vertices in $B_{5}(v^{\prime})\subseteq B_{10}(v)$ have degree at most 8. It remains to consider the case where $d(v)=5$ or 6. If all vertices in $B_{2}(v)$ have degree at most 6, we can apply Lemma 8.2. Otherwise, let $v^{\prime}$ be a vertex of degree 7 or 8 in $B_{2}(v)$ . From the discussion for the case where $d(v)=7$ or 8, if every vertex u ∈$B_{8}(v^{\prime})$ has final charge 0 and all vertices in $B_{10}(v^{\prime})$ have degree at most 8, then the claim holds. This is exactly the case because $B_{8}(v^{\prime})\subseteq B_{10}(v)$ and $B_{10}(v^{\prime})\subseteq B_{12}(v)$ 



# 9•Homomorphisms, free combinations, and the maximum dis charge along an edge  

In this section, we will discuss in more detail how we use computer to model and bound the discharge over an edge in an arbitrary triangulation as stated in Lemma 7.1. We shall develop a formalism that shall be reused in other parts of the computer proof in the appendix.



In our analysis, we will often need to combine near-triangulations and configurations. One important example is when we want to check if several of our discharging rules in Figure 6 could possibly be combined so as to send charge along the same edge uv. We want this to be equivalent to asking if the near-triangulations of these rules can be combined around uv, including restrictions on the degrees on the outer cycles. We will consider the near-triangulations as embedded with a given rotation (that is,clockwise orientation) around the vertices. This means that all the rules in Figure 6 have two symmetric variants, with the exception of the two rules that are symmetric: The first one consists of a single edge,and the second one is the fourth last rule in Figure 6. As is the case for our discharging rules, we assume that the near-triangulations discussed below are all without cut-vertices. (Conveniently, our analysis 

will never combine near-triangulations having a cut-vertex, even though they do appear in some of our reducible configurations.) This implies that the embedding is unique.



At the end of this section, we want to prove Lemma 7.1 stating that the maximal discharge over any edge is 8. The lemma discusses what can be done when considering how the discharging rules can be embedded and combined in a triangulation G, but, with a computer, we cannot consider all possible triangulations. Instead, we will consider the so-called "free combinations" that we can model on a computer with no reference to G, and such that if rules can be combined in G, then they can also be combined in their free combination, and we will say that the free combination succeeds. Therefore,restrictions on which discharging rules can be freely combined impose upper bounds on what can be combined in any triangulation.



Finally,we lower the upper bound 8 in Lemma 7.1 to 5 in Lemma 7.2 by limiting the combinations of discharging rules by allowing only those that do not give rise to obstructing cycles or reducible configurations. Again, the computer will only look at free combinations.



### 9.1 Homomorphic images of configurations 

For now, we assume that all configurations have a single specified degree $\delta(v)$ for each vertex. When we describe reducible configurations and configurations used in discharging rules, we often specify degree ranges on the boundary, but this is only a shorthand for concrete degrees, and we shall return to this issue in Section 9.4. For simplicity, we assume that our configurations have no cut-vertices in the configurations. We shall return to cut-vertices in Section 10.



An orientation-preserving homomorphism or just homomorphism of a near-triangulation Z into a triangulation G is a map $\phi:V(Z)\to V(G)$ such that adjacent vertices in Z are mapped to adjacent vertices in G, and the inner facial triangles in Z are mapped to facial triangles of G preserving their orientation. In other words, we require that φ preserves clockwise orientation around any vertex. Thus,φ is defined on $V(Z)$ 1, but it can be extended in an obvious way so that it is also defined on E(Z).If φ is 1-1, then we call φ an embedding. (Note that we require that embeddings preserve clockwise orientation.) If the near-triangulation Z is a configuration (Z, δ), then for any vertex v in Z, we further require $d_{G}(\phi(v))=\delta(v)$ 



Lemma 9.1. Let (Z,δ) be a configuration without cut-vertices. If φ is a homomorphism from (Z, δ) to G, then φ is locally 1-1 around each vertex, that is, for any vertex $v\in V(Z)$ , the mapping restricted to v and all its neighbors is 1-1.



Proof. Since φ preserves orientation of adjacent triangles around v and $d_{Z}(v)\leqslant\delta(v)=d_{G}(\phi(v))$ 1,it cannot happen that two neighbors of v would be mapped to the same neighbor of f $\phi(v)$ in G. Therefore,φ is locally 1-1 around v.□

We now show that, if Z is of small diameter and G has no obstructing cycle, all of whose vertices are in φ(Z), then every homomorphism from Z to G is an embedding.



Lemma 9.2. Let (Z,δ) be a configuration of diameter at most 4 and with no cut-vertex. If φ is a homomorphism from (Z,δ) to G, and G has no obstructing cycle whose vertices are in φ(Z), then φ is 1-1 (so φ is an embedding showing that (Z,δ) is contained in G). Moreover, if (Z, δ) further satisfies condition (ii) of Lemma 3.1, then $(Z,\delta)$ is induced in G.



Proof. If φ is not 1-1, then Z has two distinct vertices x,y mapped to the same vertex by φ. By assumption, Z has a path P of length at most 4 joining x,y. Lemma 9.1 implies that φ(P) is a cycle of length at most 4. The same lemma implies that P cannot have length 2 and assuming P is shortest possible, the cycle φ(P) has at least one vertex in its interior. Hence φ(P) is an obstructing cycle, a contradiction.



Similarly, if φ(Z) is not induced in G, there is an edge joining two vertices φ(u) and $\phi(v)$ , where u, v are nonadjacent in Z. If P is a shortest (u, v)-path in Z, then φ(P) together with the edge $\phi(u)\phi(v)$ would be an obstructing cycle (where we need condition (ii) of Lemma 3.1 if that cycle is of length 5).This completes the proof.□

Even though our graphs are undirected, it is often convenient to think of an edge xy as oriented in the sense of having a tail x and a head y. If a homomorphism φ maps xy to uv, then we write $\phi(x y)=u v$ and we assume that $\phi(x)=u$ and $\phi(y)=v$ 



It is important to notice that for a 2-connected near-triangulation Z, a homomorphism φ from Z into a triangulation G is unique as soon as we have decided the image of an oriented edge; for using the incidences between facial triangles and their sides, this recursively determines the images of all facial triangles.



We note that this also implies that when we are looking for a possible homomorphic image of a configuration (Z, δ) in G, we just have to decide the image φ(xy) of a single oriented edge xy in Z. Via the above incidences, this determines where the rest should go, so either we complete the image of $(Z,\delta)$ with the given image of $\phi(x y)$ ,or we discover that there is no such homomorphism φ from $(Z,\delta)$ to G.

Since embeddings are simply 1-1 homomorphisms, to check for an embedding, we need to verify whether there is a homomorphism and, if so, whether it is 1-1. This is how our 4-coloring algorithm can look for reducible configurations in G. We only consider the reducible configurations in our fixed set D,including their mirror images. For each, we can decide on an oriented edge, and try to match it to each of the two orientations of the m edges in G.



Configurations contained in configurations. We define a homomorphism φ from a configuration (Z, δ) to a configuration $(Z^{*},\delta^{*})$ just like we did it to a triangulation G but with the additional requirement that for all vertices v in $Z,\delta^{*}(\phi(v))=\delta(v)$ . If the homomorphism is 1-1, then it is an embedding,and then (Z, δ) is contained in $(Z^{*},\delta^{*})$ 



A typical application scenario is as follows. Suppose a configuration (Z,δ) of diameter at most 4(e.g., one of our reducible configurations) is contained via φ in $(Z^{*},\delta^{*})$ 1.Suppose further that we have a homomorphism $\phi^{*}$ from $(Z^{*},\delta^{*})$ to a triangulation G. Now,$\phi^{*}$ φis a homomorphism from (Z,δ)to G. Since $(Z,\delta)$ is of diameter at most 4, we conclude by Lemma 9.2 that either G has an obstructing cycle with vertices in $V(\phi^{*}(\phi(Z)))\subseteq V(\phi^{*}(Z^{*}))$ ),or.$\phi^{*}\circ\phi$ embeds (Z, δ) in G.

### 9.2 Pseudo-triangulations and pseudo-configurations 

In this section, we introduce pseudo-triangulations and pseudo-configurations.

In our computer-assisted proofs, we use the computer to enumerate models of all relevant local neighborhoods in a triangulation, e.g., all possible combinations of discharging rules sending charge along the same edge in the same direction. For these computer models, it turns out to be much simpler if we allow the computer to operate with some more general classes of graphs. We will define pseudo-triangulations generalizing triangulations and near-triangulations, and pseudo-configurations generalizing configurations. These graphs are multigraphs, allowing loops and multiple edges. The pseudo-triangulations will locally look like triangulations or near-triangulations, but they do not have to be connected or planar (indeed, the computer will never check whether they are connected or planar). Pseudo-configurations are pseudo-triangulations with a degree function on boundary vertices in the same way that configurations are near-triangulations with a degree function on the boundary vertices.

Dart representations and pseudo-triangulations. To define pseudo-triangulations, we will use dart representations, whose definition is inspired by the classic representation of maps. A map is a 2dimensional cell complex that represents a 2-cell embedding of a graph into a surface (possibly with one or more boundary components). Our representation is analogous to the concept of a map representation developed by Klein [Kle79] and formalized by Tutte [Tut73]; for a more recent work, we refer to $\mathrm{[K K M^{+}21}$ ·'KMNZ25]. However, contrary to this work, we will allow a dart to be its own reverse. In particular, we get a one-dart loop that may be thought of as a terminal object in category theory (in formal program specification [Bw95]), and which will play an important role in our constructions.

Formally, our dart representation has a set V of vertices and a set D of oriented edges or darts.Each dart $e\in D$ has four pointers: head(e) to a vertex v which we call its head vertex,$\mathit{r e v}(e)\in D$ to a reverse dart which we say has the opposite direction unless $\mathit{r e v}(e)=e$ ,succ(e) to the succeeding dart with the same head v, and pred(e) to the preceding dart with the same head v. Both succ(e) and pred(e)can be nil, which means that e has no successor or predecessor. These nil-pointers are essential for our interpretation of a boundary. The tail of e is defined as $\mathit{t a i l}(e)=\mathit{h e a d}(\mathit{r e v}(e))$ 

If $t a i l(e)=h e a d(e)$ , then e is a loop. If $e=\mathit{r e v}(e)$ , then clearly e is $ a``one-dart''$ loop. But, we also get a "two-dart" loop if $e\neq f=\mathit{r e v}(e)$ and $h e a d(e)=h e a d(f)$ 



From the perspective of the computer program, the above dart representation should be taken formally as having two types of objects, vertices and darts, where the darts have four associated pointers, one to a vertex and three to darts. This format is what defines a dart representation.

Below, we define the requirements we aim to satisfy; however, while the computer manipulates the dart representations, these requirements will be temporarily suspended.



First, we have some basic requirements $ (M1)--(M5)$ :

(M1) There are no isolated vertices, i.e., for each vertex v ∈ V, there is a dart e with $\mathit{h e a d}(e)=v$ 

(M2) rev :$D\rightarrow D$ is an involution, that is,$e=\mathit{r e v}(\mathit{r e v}(e))$ 

(M3) succ and pred map D to the set $D\cup\{\mathit{n i l}\}$ . They are inverse to each other when non-nil, that is, if we have two (non-nil) darts e and f, then $e=\mathit{p r e d}(f)$ if and only if $f={\it s u c c}(e)$ 

(M4) Heads are consistent in the sense that if e has successor $f\neq\mathit{n i l},$ ,then $h e a d(e)=h e a d(f)$ 

(M5) If $s u c c(e)\neq n i l,$ ,then there are darts f and q such that $f=r e v(s u c c(e)),\;g=r e v(s u c c(f))$ ,and 

$e=\mathit{r e v}(\mathit{s u c c}(g))$ 



If $e,f,g$ in (M5) are distinct and their thre heads a, b,c are also distinct, then we call e, f, g an inner facial triangle with vertices $a,b,$ and c.



The requirement (M5) implies that if e has a successor, then rev(e) has a predecessor; namely the dart g above. If a dart e has no successor or has no predecessor, we call it a boundary dart and its head a boundary vertex. Then its reverse dart is also a boundary dart, and hence the tail of e is also a boundary vertex. All other vertices and darts are called inner.



By (M3), the succ and pred pointers partition the darts into doubly-linked lists, each of which may or may not be cyclic. If a list is acyclic, we view it as ordered following successors, starting from the dart e with ${\it p r e d}(e)={\it n i l}$ . By the head consistency requirement (M4), the darts in each list all have the same head. In addition to the basic requirements (M1)—(M5), we have one last requirement for a dart representation:

(M6) Single-list condition: For each vertex v, there is exactly one list with v as its head. This is called the incidence list of v. The number of darts in the incidence list is the degree $d(v)$ of v. The list is cyclic if v is an inner vertex. If v is a boundary vertex,then its incidence list is acyclic with nil at both ends.



When (M1)–(M6) are satisfied, it follows that a vertex is inner if and only if its incidence list is cyclic.If our dart representation satisfies all the above requirements, then we call it a pseudo-triangulation (although "pseudo-near-triangulation" might have been a better word).



We note that any triangulation or near-triangulation without cut-vertices has a unique representation as above, where each edge gives two darts that are reverse to each other, each dart representing one orientation of the edge. Moreover, succ corresponds to the clockwise orientation of the darts around the vertices. Also note that (M6) implies that we cannot represent a near-triangulation with a cut-vertex.

We now extend the definition of orientation-preserving homomorphisms to dart representations. An orientation-preserving homomorphism or just homomorphism from a dart representation Z to another dart representation $\bar{Z^{\prime}}$ is a mapping φ from vertices and darts of Z to vertices and darts in $Z^{\prime}$ such that for any dart e in $Z$ .



• head(φ(e)) = φ(head(e));

$$\mathit{r e v}(\phi(e))=\phi(\mathit{r e v}(e));$$

 if $s u c c(e)\neq\mathit{n i l},$ , then succ(φ(e)) = φ(succ(e)):

if ${\it p r e d}(e)\neq{\it n i l}$ , then pred(φ(e)) = φ(pred(e)),

Note that, if we have a connected dart representation Z satisfying (M6), then its homomorphism φ into a dart representation $Z^{\prime}$ is uniquely determined as soon as we have decided the image $e^{\prime}\in E{\big(}Z^{\prime}{\big)}$ of a dart $e\in E{\big(}Z{\big)}$ . The reason is that, starting with e, we can trace all of Z just using pointers to heads, reverse darts, successors, and predecessors, and a homomorphism has to follow the corresponding pointers in 

the image. A homomorphism with $\phi(e)=e^{\prime}$ may not be possible, so at the end, we do have to check that the constructed mapping really is a homomorphism.



We say that $Z^{\prime}$ is a minimal image of Z if all vertices and darts in $Z^{\prime}$ are images of vertices and darts in $Z$ , and moreover, for any dart $e^{\prime}$ in $Z^{\prime}$ , the dart $e^{\prime}$ has a non-nil successor/predecessor if and only if there exists a dart $e\in E(Z)$ with $\phi(e)=e^{\prime}$ , where e has non-nil successor/predecessor.

The following lemma is now straightforward:

Lemma 9.3. Let $Z,Z^{\prime}$ be dart representations such that $Z^{\prime}$ is a minimal image of Z. If Z satisfies the basic requirements (M1)−(M6) for pseudo-triangulations, then so does $Z^{\prime}$ 

Note that the definition of a homomorphism implies that inner triangles of the pseudo-triangulation Z are mapped to inner triangles of a pseudo-triangulation H. Note also that our general definition of homomorphisms of pseudo-triangulations coincides with the original one if Z is a near-triangulation and H is a triangulation.



The terminal pseudo-triangulation: a special one-dart loop. Recall that a loop is a dart e with $h e a d(e)\;=\;t a i l(e)\;=\;h e a d(r e v(e))$ where e may or may not be its own reverse. We note that we have a special pseudo-triangulation consisting of a single vertex v and a one-dart loop e with $v=h e a d(e)$ and $e=r e v(e)=s u c c(e)=p r e d(e)$ . It trivially satisfies (M1)–(M6) (with (M6) as a degenerate case of a facial triangle where all sides are the same), and it is the image of every pseudo-triangulation using the unique homomorphism that maps all darts to the single dart and all vertices to the single vertx.As such, it plays the role of a terminal object in category theory, and we refer to it as the terminal pseudo-triangulation (see [BW95]). While this one-dart loop has the terminal role in category theory, we note that in the theory of combinatorial embeddings [MT01], they typically only allow two-dart loops because no dart is allowed to be its own reverse, but then there is no terminal pseudo-triangulation.

An example showing that the above terminal loop is not always a minimal image (although it is always an image) is if we consider a near-triangulation with a single boundary edge between two vertices u and v. Its dart representation has two darts $e_{1}$ and $e_{2}$ that are reverse to each other, and whose heads are $h e a d(e_{1})=y$ and $\mathit{h e a d}(e_{2})=x$ . Both are on the boundary, so all successors and predecessors are nil,but then a minimal image must also have nil-pointers for all successors and predecessors. Consequently,an image need not contain a minimal image.



We finally make two simple observations concerning loops.

•If there are no loops, and if there is a dart e with non-nil successor, then in (M5), the edges e, f,g are all distinct, forming an inner facial triangle.



•If there is a loop in a pseudo-triangulation, then it is mapped to a loop in any homomorphic image.

Pseudo-configurations. A pseudo-configuration $(Z,\delta)$ is a pseudo-triangulation Z without loops together with a degree function δ such that for each $v\in V(Z),\delta(v)=d_{Z}(v)$ if v is an inner vertex, while $\delta(v)>d_{Z}(v)$ if v is a boundary vertex.



A homomorphism from one pseudo-configuration $(Z,\delta)$ to another $(Z^{\prime},\delta^{\prime})$ is a homomorphism φ from Z to Z′ such that for every vertex $v\in Z,\delta^{\prime}(\phi(v))=\delta(v)$ The requirement that degrees have to be preserved makes homomorphisms between pseudo-configurations far more restrictive than homomorphisms between pseudo-triangulations.



One of the important properties of homomorphisms between pseudo-configurations is that they can be composed to new homomorphisms, that is, if φ is a homomorphism from $(Z,\delta)$ to $(Z^{\prime},\delta^{\prime})$ and $\phi^{\prime}$ is a homomorphism from $(Z^{\prime},\delta^{\prime})$ to $(Z^{\prime\prime},\delta^{\prime\prime})$ ,then,$\phi^{\prime}\circ\phi$ is a homomorphism from $(Z,\delta)$ to.$(Z^{\prime\prime},\delta^{\prime\prime})$ 1.

We shall, for example, use this when (Z,δ) is a reducible configuration,$(Z^{\prime},\delta^{\prime})$ is a pseudoconfiguration that is the free combination of discharging rules, and $Z^{\prime\prime}$ is an arbitrary triangulation $G.$ , and $\delta^{\prime\prime}=d_{G}$ _. Then $\phi^{\prime\prime}=\phi^{\prime}\circ\phi$ is a homomorphism from (Z, δ) to G, and if (Z,δ) is of diameter at most 4, then $\phi^{\prime\prime}$ is 1-1 by Lemma 9.2, implying that $\phi^{\prime\prime}$ is a planar embedding of $(Z,\delta)$ in G. Crucially,this holds even if $Z^{\prime}$ itself is not planar. (We believe that $Z^{\prime}$ must be planar in this case, but we do not need that, and we do not check it.)



### 9.3 Requesting identification of darts 

We will now present the basic subroutine that shall be used for the free combination of configurations.We are given a pseudo-configuration (Z, δ) and a request to identify a set of pairs of darts 

$$S=\{(e_{1},f_{1}),\ldots,(e_{k},f_{k})\}.$$

We shall refer to each individual pair $(e_{1},f_{1})$ as an identification request. Consider a pseudo-configuration $(Z^{\prime},\delta^{\prime})$ that is the homomorphic image of (Z, δ) via some homomorphism $\phi^{\prime}$ . We say that this homomorphic image respects S if for $i=1,\ldots,k$ , we have $\phi^{\prime}(e_{i})=\phi^{\prime}(f_{i})$ .Whenever a homomorphic image respecting S exists, we can construct one,$(Z^{*},\delta^{*})$ ,together with a homomorphism $\phi^{*}:(Z,\delta)\to(Z^{*},\delta^{*})$ 一(see Lemma 9.7 below) such that the following holds. If there exists any other $(Z^{\prime},\delta^{\prime})$ that is a homomorphic image of (Z, δ) via some homomorphism $\phi^{\prime}$ that respectsS,then there is a homomorphism $\phi^{*}{}^{\prime}:(Z^{*},\delta^{*})\overset{-}{\to}(\overset{\cdot}{Z^{\prime}},\overset{\cdot}{\delta^{\prime}})$ such that $\phi^{*\prime}\circ\phi^{*}=\phi^{\prime}$ . We call $(Z^{*},\delta^{*})$ the free homomorphic image respecting S.



Free combinations of discharging rules. As mentioned earlier, we shall define a free combination of discharging rules so that if the rules can be combined in some triangulation to send charge over an oriented edge st, then we can also form their free combination. Let $(Z_{1},\delta_{1}),\ldots,(Z_{k},\delta_{k})$ be the configurations of these discharging rules with $s_{i}t_{i}$ the discharging edge of $(Z_{i},\delta_{i})$ . When we say they can be combined in a triangulation G to send a charge over the dart st, we mean that for each $i=1,2,\ldots,k$ ,we have an embedding $\phi_{i}$ from $(Z_{i},\delta_{i})$ to G with $\phi_{i}(s_{i}t_{i})=s t$ 



Translating into the setup of pseudo-configurations with identifications, we consider the pseudoconfiguration $(Z^{\sqcup},\delta^{\sqcup})$ which is the disjoint union of $(s t,d_{G})$ and all the $(Z_{i},\delta_{i})(1\leqslant i\leqslant k)$ 1. Then our identification requests are $(s t,s_{i}t_{i})$ for $i=1,\ldots,k$ 



The union of the embeddings $\phi_{i}$ shows us that we have a homomorphism $\phi^{\sqcup}$ from $(Z^{\sqcup},\delta^{\sqcup})$ to G that respects all our identification requests, so we know that we will successfully construct a free homomorphic image $(Z^{*},\delta^{*})$ of $(Z^{\sqcup},\delta^{\sqcup})$ respecting the identifications. Then $(Z^{*},\delta^{*})$ is the previously claimed free combination of $(Z_{1},\delta_{1}),\ldots,(Z_{k},\delta_{k})$ identifying the darts $s_{i}t_{i}$ 



We note that our discharging rules actually have specified degree ranges, not just individual degrees.We shall return to this issue in Section 9.4.



#### 9.3.1 The free homomorphism from a pseudo-triangulation respecting identification requests

Given a pseudo-triangulation Z (without degree constraints) and some identification requests $(e_{1},f_{1}),\ldots,(e_{k},f_{k})$ , we will construct a  special homomorphism $\phi^{*}$ defined on Z into a pseudotriangulation $Z^{*}$ respecting the identification requests, that is,$\phi^{*}(e_{i})\;=\;\phi(f_{i})$ for $i\;=\;1,\ldots,k$ :We note that there always is such a $Z^{*};$ namely, the terminal pseudo-triangulation which identifies all darts in a single one-dart loop. However, the homomorphism $\phi^{*}$ that we construct will respect the identification requests, but otherwise identify as few vertices and darts as possible. At the end, our image $Z^{*}$ will be unique up to isomorphism, and we will call $(Z^{*},\delta^{*})$ is the free homomorphic image respecting our identification requests 



We start the construction by placing all given identification requests in a queue of unprocessed identification requests.



The construction of $\phi^{*}$ is iterative, identifying more and more vertices and darts. We will maintain the identifications in a union-find data structure, specifically a forest of rooted trees. The nodes of the trees are the vertices and darts in Z, and we let $\phi^{*}$ of a vertex/dart be its root in the forest. When we are done constructing $Z^{*}$ , the roots will be the vertices and darts of Z*.

As we construct $Z^{*}$ , we may add new dart identification requests $(e,f)$ to our queue of unprocessed identification requests. The guarantee for any $(e,f)$ in the queue is that when we are done constructing $\phi^{*}$ , we will have $\phi^{*}(e)=\phi^{*}(f)$ 



As we construct $Z^{*}$ , we will also have to reassign some of the pointers $P\in\{\mathit{h e a d}.$ , rev, succ, pred}. For every dart e in Z, we will use $P(e)$ to denote the pointer value in Z, while $P^{*}(e)$ denotes the current value in the construction of $Z^{*}$ . Initially,$P^{*}(e)=P(e)$ for all darts in e. The head and rev pointers wil only be changed in the very end, but for $P\in\{s u c c,\mathit{p r e d}\}$ ,we shall maintain the invariant that if $e^{*}$ is a current root, then $P^{*}(e^{*})\neq n i$ il if and only if $P^{*}(e^{*})=P(e)\neq$ nil for some e in Z with root $e^{*}$ ,

When we start, each vertex and dart forms its own tree, so $\phi^{*}$ is just the identity function, which is a trivial homomorphism. However, the identity does not respect any of our identification requests.

We now take an arbitrary identification request (e, f) from our queue of unprocessed identification requests. If we already have $\phi^{*}(e)=\phi^{*}(f)$ , then no further processing is needed for this request.

Below, we describe the processing of an identification request $(e,f)$ where we do not already have $\phi^{*}(e)=\phi^{*}(f)$ . Let $e^{*}=\phi^{*}(e)$ and $f^{*}=\phi^{*}(f)$ . Our first step is to do the identification itself by making $e^{*}\mathrm{~a~}$ i child of $f^{*}$ in the forest of rooted trees. Thereby $f^{*}$ becomes the root representative of both e and f with $\phi^{*}(e)=\phi^{*}(f)=f^{*}$ . However, for $\phi^{*}$ to become a homomorphism, we need to make several other identifications. First of all, the heads should also be identified, so if $\phi^{*}(\mathit{h e a d}(e))\neq\phi^{*}(\mathit{h e a d}(f))$ 1,,we make $\phi^{*}(\mathit{h e a d}(e))$ a child of $\phi^{*}(\mathit{h e a d}(f))$ ,so that we also get $\phi^{*}(\mathit{h e a d}(e))=\phi^{*}(\mathit{h e a d}(f))$ 

If we did not have $e^{*}=f^{*}$ , we would also generate up to three new identification requests, called homomorphic identification requests. We always generate the identification request $(\mathit{r e v}(e^{*}),\mathit{r e v}(f^{*}))$ For P ∈ {succ, pred}, if neither $P^{*}(e^{*})$ nor $P^{*}(f^{*})$ is nil, we generate the homomorphic identification request $(\overset{\cdot}{P^{*}}(e^{*}),\overset{\cdot}{P^{*}}(f^{*}))$ ; otherwise we make no identification request on the successors. However, if P*(f*) = nil and $P^{*}(e^{*})\neq$ nil, we set $P^{*}(f^{*})=P^{*}(e^{*})$ 



The homomorphic identification requests are all added to our queue of identification requests to be processed. When we process a homomorphic identification request, we refer to it as a homomorphic identification.



We continue processing identification requests from our queue until it is empty. This must happen eventually, since we generate new identification requests only when we perform a new identification,thereby reducing the total number of representative roots by one.



We are now done with the construction of $\phi^{*}$ . The vertices/darts in Z are mapped by $\phi^{*}$ to their representative roots, and these roots form the set of vertices/darts in $Z^{*}$ . We now need to assign final pointers to each of these darts $e^{*}$ in $Z^{*}$ . Recall that we use a superscript * to indicate pointers in $Z^{*}$ For $P\in\{\mathit{h e a d},\mathit{r e v}\}$ J, we simply set $P^{*}(e^{*})=\phi^{*}(P^{*}(e^{*}))=\phi^{*}(P(e^{*}))$ ). For $P\in\{s u c c,p r e d\}$ ,we set $P^{*}(e^{*})=\dot{\phi}^{*}(P^{*}(e^{\dot{*}}))$ if $P^{*}(e^{*})\neq$ nil; otherwise we leave $P^{*}(e^{*})=\mathit{n i l.}$ 



We will refer to $\phi^{*}$ and $Z^{*}$ as the free homomorphism and free homomorphic image of Z respecting S. So far, we have not even proved that $\phi^{*}$ is a homomorphism. We shall prove that $\phi^{*}$ is not only a homomorphism, but it is the uniquely most general one in the sense that any other homomorphism.$\phi^{\prime}$ from Z respecting S can be obtained from $\phi^{*}$ be composition with another homomorphim $\phi^{*\prime}$ , that is,$\phi^{\prime}=\phi^{*\prime}\circ\phi^{*}$ .It is the latter aspect that makes us call $\phi^{*}$ and $Z^{*}\mathrm{~``f r e e''}$ 

The pseudo-code for constructing $\phi^{*}$ and $Z^{*}$ respecting S is found in Algorithm A.3.1.

Analysis. We shall now analyze the process outlined above. At the moment, it is not even clear if $Z^{*}$ is a pseudo-triangulation, but it is a dart representation.



Lemma 9.4. The constructed map $\phi^{*}$ is a homomorphism from Z to the constructed $Z^{*}$ which is the minimal image (as defined before Lemma 9.3) of Z under $\phi^{*}$ .



Proof. For $\phi^{*}$ to be a homomorphism to the final $Z^{*}$ , we need to prove for each dart e in $Z.$ and for each pointer P that if $P(e)\neq$ nil, then $\phi^{*}(P(e))=P^{*}(\phi^{*}(e))$ ). The minimality also requires for $e^{*}\in Z^{*}$ that P*(e*) = nil if $P(e)=$ nil for every dart e in Z with $\phi^{*}(e)=e$ 



The simplest case is for $P\in\{\mathit{h e a d},\mathit{r e v}\}$ where we do not have issues with nil. Suppose $e^{*}=\phi^{*}(e)$ This implies that e has been transitively identified with $e^{*}$ (resulting in the tree containing e having root $e^{*})$ ,and for each of these identifications $(e_{1},e_{2})$ 1, we ensured that we would end up with $\phi^{*}(P(e_{1}))=$ $\phi^{*}(P(e_{2}))$ .We conclude that we end up with $\dot{\phi^{*}}(P(e))=\phi^{*}(P(e^{*}))$ ). After the construction of $\phi^{*}$ , for each root $e^{*}$ , we sat $P^{*}(e^{*})=\phi^{*}(P(e^{*}))$ ,So we conclude that $\phi^{*}(P(e))=P^{*}(\phi^{*}(e))$ , as desired.

We now consider the more complicated case where $P\in\{s u c c,p r e d\}$ . Our construction maintained the invariant that if $e^{*}$ i is a current root then $P^{*}(e^{*})\neq$ :nil if and only if $P^{*}(e^{*})=P(f)\neq\mathit{n i l}$ l for some f in Z with root $e^{*}$ . To prove that we get a homomorphism, we need the following additional invariant:

Consider any dart $e\in Z$ with $P(e)\neq$ nil and root $e^{*}$ . Then $P^{*}(e^{*})=P(f)\neq$ nil for some f with root $e^{*}$ , and then we will end up with $\phi^{*}(P(e))=\phi^{*}(P(f))$ 

To see this, let e, e*,f be as above, and suppose we identify $(e_{1},e_{2})$ with $\phi^{*}(e_{1})=e^{*}$ and $\phi^{*}(e_{2})=g^{*}\neq$ $e^{*}$ . This is the case where we will make $e^{*}$ a child of $g^{*}$ 



Suppose we had $P^{*}(g^{*})=P(h)\neq$ nil. This value will not change, but we generate the identification request $(P^{*}(e^{*}),P^{*}(g^{*}))=(P(f),P(h))$ , so we will get $\phi^{*}(P(f))=\phi^{*}(P(h))$ 1. The invariant on $e,e^{*},f$ implied that we would get $\phi^{*}(P(e))=\phi^{*}(P(f))$ 1,So we conclude that we end up with $\phi^{*}(e)=\phi^{*}(h)$ recovering the invariant for $e,g^{*},h$ 



Suppose instead that $P^{*}(g^{*})=n i l.$ This is the case where we set $P^{*}(g^{*})=P^{*}(e^{*})=P(f)$ . This immediately recovers the invariant for $e,g^{*},f$ 



We could also have identified $(e_{2},e_{1})$ ,making $g^{*}$ a child of $e^{*}$ . Since we had $P^{*}(e^{*})\neq$ : nil, we would not change $P^{*}(e^{*})$ , so the invariant on $e,e^{*}$ ,,f is preserved. Since the invariant is maintained in all cases,it remains true when we are done constructing $\phi^{*}$ ,

Let $e,e^{*},f$ be as described in the invariant when we are done constructing $\phi^{*}$ . Since $P^{*}(e^{*})\neq$ nil, the final step is to set $P^{*}(e^{*})=\phi^{*}(P^{*}(e^{*}))=\phi^{*}(P(f))=\phi^{*}(P(e))$ 1, as required for $\phi^{*}$ to be a homorphism from Z to $Z^{*}$ 



Finally we note that $Z^{*}$ is a minimal image since we maintain that $P^{*}(e^{*})=$ nil if $P^{*}(f)=n i l$ for every f with $\phi^{*}(f)=e^{*}$ 



Lemma 9.5. The constructed $\phi^{*}$ and $Z^{*}$ are unique up to an isomorphism. Moreover, suppose there is a homomorphism φ′ from Z to some pseudo-triangulation $Z^{\prime}$ and that $\phi^{\prime}$ respects the identifications in S. Then there also exists a homomorphism $\phi^{*\prime}$ from $Z^{*}$ to $Z^{\prime}$ such that $\phi^{\prime}=\phi^{*\prime}\circ\phi^{*}$ 

Proof. Let $\phi^{\prime}$ be an arbitrary homomorphism from Z respecting S, as stated in the lemma. We claim that in the construction of $\phi^{*}$ , there can never be a first homomorphic identification request $(e,f)$ such that $\phi^{\prime}(e)\neq\phi^{\prime}(f)$ . This follows because if we, for all previously processed identification requests, had $\phi^{\prime}(e)=\phi^{\prime}(f)$ ,then the definition of a homomorphism ensures that all the homomorphic identification requests $(e^{\prime},f^{\prime})$ generated from $(e,f)$ also have $\widetilde{\phi^{\prime}}(e^{\prime})=\phi^{\prime}(f^{\prime})$ . We thus have $\phi^{*}(e)=\phi^{*}(f)$ if and only if $\phi^{\prime}(e)=\phi^{\prime}(f)$ for every possible homomorphism. The identifications under $\phi^{*}$ are thus unique, but then the minimal homomorphic image $Z^{*}$ must be unique up to an isomorphism.

The map $\phi^{*\prime}$ is defined by setting $\phi^{*\prime}(\phi^{*}(x))=\phi^{\prime}(x)$ for every vertex or dart x in Z. We need to argue that $\phi^{*\prime}$ is a homomorphism, but this follows because $Z^{*}$ was a minimal image. The argument holds for all pointers; therefore, we focus only on the successor. If $e^{*}$ has successor $f^{*}$ in $Z^{*}$ , then we know that there exists an e with successor f in Z with $e^{*}=\phi^{*}(e)$ and $f^{*}=\phi^{*}(f)$ . However,$\phi^{\prime}$ is a homomorphism, so we also have $\phi^{\prime}(f)=s u c c^{\prime}(\phi^{\prime}(e))$ ,so indeed $\phi^{*\prime}(f^{*})=s u c c^{\prime}(\phi^{*\prime}(e^{*}))$ 

From Lemma 9.4, we have that t $Z^{*}$ is a minimal homomorphic image, and since Z is a pseudotriangulation, we get from Lemma 9.3 that $Z^{*}$ satisfies the basic requirements for being a pseudotriangulation. It remains to prove that $Z^{*}$ satisfies the single-list condition.

#### Lemma 9.6. Z* is a pseudo-triangulation

Proof. It remains to prove the single-list condition (M6) that all darts with head y are in a single, possibly cyclic, incidence list.



To prove this, we partition darts and vertices from $Z^{*}$ into equivalence classes. Vertices are in the same equivalence class if they have been identified. Darts are in the same equivalence class if they are connected via identifications, successor, or predecessor pointers. Note that we do not consider reverse pointers.



When we start from Z, we have no identifications, so each vertex has its own equivalence class. The darts are partitioned into incidence lists, connected via successor and predecessor pointers.

We claim that the construction of $Z^{*}$ maintains the invariant that each vertex equivalence class is the head set of exactly one dart equivalence class. This is trivially the case when we start from $Z^{*}=Z$ since Z satisfies the single-list condition (M6).



In the construction of $Z^{*}$ , we now perform a series of dart identifications. Note that these do not immediately change successor or predecessor pointers. Identifying darts could unite dart equivalence classes, but every time we identify darts, we also identify their heads, so the invariant is maintaind.

In the final cleaning, we keep only a representative for each set of identified darts or vertices, redirecting successor and predecessor pointers to go between representatives, but it is done so that the invariant is maintained.



Having only representatives, each vertex class consists of a single representative vertex. Each dart equivalence class is representatives connected via successor and predecessor pointers, that is, an incidence list. The invariant now implies that no two incidence lists can have the same head.□

Summing up, we have proved the following result.

Lemma 9.7. Suppose that we are given a pseudo-triangulation Z and a set S of dart identification requests. Our construction yields a homomorphism $\phi^{*}$ fromZtoaa minimal imaqe $Z^{*}$ that is a pseudo-triangulation. Both $\phi^{*}$ and $Z^{*}$ are unique up to an isomorphism. Moreover, consider any other homomorphism $\phi^{\prime}$ from Z to a pseudo-triangulation $Z^{\prime}$ that respects S. Then there exists a homomorphism $\phi^{*\prime}$ from $Z^{*}$ to $Z^{\prime}$ such that $\phi^{*\prime}\circ\phi^{*}=\phi^{\prime}$ 



Note that if $Z^{\prime}$ has no loops, then $Z^{*}$ cannot have a loop since any loop in $Z^{*}$ would be mapped to loop in $Z^{\prime}$ .



#### 9.3.2 The free homomorphism from a pseudo-configuration respecting identification requests 

We are now given a pseudo-configuration $(Z,\delta)$ from which we want to construct a free homomorphism $\phi^{*}$ into a pseudo-configuration $(Z^{*},\delta^{*})$ such that $\phi^{*}$ respects a given set $S=\{(e_{1},f_{1}),\ldots,(e_{k},f_{k})\}$ :of input identification requests. Contrary to the case with pseudo-triangulations, there will be many cases where the identifications fail to produce a pseudo-configuration. However, we will prove that we never fail if there exists a pseudo-configuration $(Z^{\prime},\delta^{\prime})$ that is a homomorphic image of $(Z,\delta)$ respecting S. In that case, we will even show that there is a homomorphism $\phi^{*\prime}$ from our $(Z^{*},\delta^{*})$ to $(Z^{\prime},\delta^{\prime})$ 1. Below we first present the construction of $(Z^{*},\delta^{*})$ . Later we present the analysis showing that it has the desired properties.



For ease of reading, we will use uv for a dart with head v and tail u. Since we may have parallel edges, u and v may not determine the arc uniquely, but the identity will be clear from the context, e.g.,if we say that uv is the first arc in the incidence list of v.



Our first step is to apply Lemma 9.7. This yields the pseudo-triangulation $Z^{*}$ and a homomorphism $\phi^{*}$ from Z to respecting $Z^{*}$ $S.$ ,but we do not expect to $Z^{*}$ to the final answer. Rather we expect to manipulate $Z^{*}$ over several rounds, possibly reporting an error. Recall that pseudo-configurations have no loops, so we fail with a loop error if $Z^{*}$ has a loop, that is, a dart e with $h e a d(e)=t a i l(e)=$ head(rev(e)). We now check if the degree constraints are satisfied. First of all, for all vertices u and v with $\phi^{*}(u)=\phi^{*}(v)$ , we need $\delta(u)=\delta(v)$ ; otherwise we report a degree mismatch error.

If there is no degree mismatch error, then we define $\delta^{*}(\phi^{*}(x))=\delta(x)$ . We note that it may be more natural to check degrees during the construction of $Z^{*}$ in Lemma 9.7 which repeatedly identify darts and vertices: whenever we identify two vertices, we just check that they have the same degree. However,the check for loops has to await the completion of $Z^{*}$ when the reverse pointers have attained their final values.



We want $(Z^{*},\delta^{*})$ to be a degree respecting configuration in the sense that for all inner vertices v,$d_{Z^{*}}(v)\:=\:\delta^{*}(v)$ and for all boundary vertices $d_{Z^{*}}(v)<\delta^{*}(v)$ 1.We are going to look iteratively for vertices violating of these constraints, either fixing them, as described below, or reporting an error. The simplest case is if there is an inner vertex v with $d_{Z^{*}}(v)<\delta^{*}(v)$ . If so, we report a sub-degree error.

Suppose there is a vertex v with $d_{Z^{*}}(v)>\delta^{*}(v)$ . Then there must be distinct incident darts e and f of successor distance exactly $\delta^{*}(v)$ ,that is, in the incidence list of v, we get from e to f following successor pointers $\delta^{*}(v)$ times. If so, we make a degree identification request on $(e,f)$ 1.We process this degree identification request as an input identification request in Lemma 9.7 where it triggers new homomorphic identification requests in $Z^{*}$ until we have a new homomorphic image.When done we have to check again both for degree mismatches and loops, reporting an error if any of these are found.

The final issue is if there is a boundary vertex v with $\delta^{*}(v)=d_{Z^{*}}(v)$ . We will fix this as follows. Let uv and wv be the first and last dart in the incidence lists of v. We want to make v an inner vertex with incident inner facial triangle uvw. In particular, this implies that u, v, and w must be distinct; otherwise,we report a boundary error. We now add new boundary darts uw and wu. This completes the neighbor cycle around v and adds the last inner triangle uvw. We have to update the successor/predecessor pointers accordingly. First, we make uv the successor of wv and wv the predecessor of uv, so now the list of incident darts is cyclic and v has become internal with the correct degree $\delta(v)$ . We take the new dart uw and make it the new predecessor of vw around w, and vw the successor of uw. Symmetrically,we make its reversal wu the successor of vu and vu the predecessor uw. Finally, uw gets the predecessor set to nil and wu gets the successor set to nil. Note that this way, u, w are still boundary vertices while v is not. The corresponding pseudo-code is presented in Algorithm A.4.8.

We repeat applying the above cases as long as there are vertices v in $Z^{*}$ violating the degree constraints. If no error is reported, then $\phi^{*}$ is our free homorphism respecting S, and $(Z^{*},\delta^{*})$ its free homomorphic image. We will say that we successfully constructed a free homomorphism $\phi^{*}$ with image $(Z^{*},\delta^{*})$ 1.



We shall argue that $(Z^{*},\delta^{*})$ is unique. To appreciate this, let us consider a simple example. Suppose we have a boundary face uvw. More precisely, uv and wv is the first and last dart around v, vw and uv is the first and last dart around v, and wu and vu is the first and last dart around u. Suppose,moreover, that each of the vertices $x\in\{u,v,w\}$ has $d_{Z^{*}}(x)=\delta^{*}(x)$ . What will happen is that uvw becomes an inner triangle where for each $x\in\{u,v,w\}$ , what was the first incident dart becomes successor of what was the last incident dart. To get to this state will, however, take multiple iterations that can happen in different ways. First, pick a vertex, say v, and make it internal by adding a new parallel boundary edge between u and w. Now,$d_{Z^{*}}(u)=\delta^{*}(u)+1$ . and $d_{Z^{*}}(w)=\delta^{*}(w)+1$ . We can now do a degree identification of the two parallel boundary darts incident to w. The resulting homomorphic identifications will also identify the two parallel boundary darts incident to u, and now uvw is the claimed inner triangle.



The pseudo-code for this is found in Algorithm A.4.3. Note that Algorithm A.4.3 is designedfor the more general case where we instead of specifying a single degree specify a range of possible degrees.However, by treating a single value $\delta(v)$ as the range $[\delta(v),\delta(v)]$ and calling the function with this input.we obtain the same procedure described in this section.



Lemma 9.8. Suppose that we are given a pseudo-configuration $(Z,\delta)$ and a set S of dart identification requests. Suppose there is a homomorphism φ′ from $(Z,\delta)$ to a pseudo-configuration $(Z^{\prime},\delta^{\prime})$ such that $\phi^{\prime}$ respects S. Then we can successfully construct a free homomorphism $\phi^{*}$ with image $(Z^{*},\delta^{*})$ respecting S.$U p$ to an isomorphism, the image $(Z^{*},\delta^{*})$ is unique, independent of φ′ and $(Z^{\prime},\delta^{\prime})$ , and it is guaranteed that there exists a homomorphism $\phi^{*\prime}$ from $(Z^{*},\delta^{*})$ to $(Z^{\prime},\delta^{\prime})$ so that.$\phi^{*\prime}\circ\phi^{*}=\phi^{\prime}$ 

Proof. The first part of our construction is to ignore the degrees and just apply Lemma 9.7 to Z and Z′.This yield a homomorphism $\phi^{*}$ with image $Z^{*}$ respecting S and with a homomorphism $\phi^{*\prime}$ from $Z^{*}$ to $Z^{\prime}$ such that $\phi^{*\prime}\circ\phi^{*}=\phi^{\prime}$ 



Now that S is respected, the rest of the construction aims to manipulate $Z^{*}$ to become a degreerespecting configuration $(Z^{**},\delta^{**})$ (which will play the role of $(Z^{*},\delta^{*})$ in the statement of Lemma 9.8).or produce an error if this is not possible. However, here $(Z^{\prime},\delta^{\prime})$ serves as a witness that the construction is possible, hence that an error should not occur.



As we do the modifications to $Z^{*}$ we will maintain that Z* is a pseudo-triangulation with homomorphisms $\phi^{*}$ from Z to $Z^{*}$ and $\phi^{*\prime}$ from $Z^{*}$ to $Z^{\prime}$ such that $\phi^{*\prime}\circ\phi^{*}=\phi^{\prime}$ 



Assuming the above homomorphisms, we claim that $Z^{*}$ cannot have a loop; for since $Z^{\prime}$ is in a configuration, it has no loops, but then $Z^{*}$ cannot have a loop since $\phi^{*\prime}$ would map such a loop in $Z^{\prime}$ 

Likewise we argue that there cannot be a degree mismatch; for consider any two vertices u and v with $\phi^{*}(u)=\phi^{*}(v)$ . Then we must have $\phi^{\prime}(u)=\phi^{*\prime}(\phi^{*}(u))=\phi^{*\prime}(\phi^{*}(v))=\phi^{\prime}(v)$ , and the definition of homorphisms between configurations imply that $\delta(u)=\delta^{\prime}(\phi^{\prime}(u))=\delta^{\prime}(\phi^{\prime}(v))=\delta(v)$ 

Let us now consider an inner yertex v in $Z^{*}$ .It has a cyclic list $u_{1}v,\ldots,u_{d}v$ 'of darts around v with $d=d_{Z^{*}}(v)$ 1. Because $\phi^{*\prime}$ is a homomorphism,$\phi^{*\prime}(u_{1}v),\ldots,\phi^{*\prime}(u_{d}v)$ must be a cyclic walk around $\phi^{*\prime}(v)$ following successors in $Z^{\prime}$ . Therefore $\phi^{*\prime}(v)$ is an inner vertex in Z′ with $d_{Z^{\prime}}(\phi^{*\prime}(v))\leqslant d_{Z^{*}}(v)$ But since $Z^{\prime}$ is a configuration, we have $d_{Z^{\prime}}(\widehat{\phi^{*\prime}(v)})=\delta^{\prime}(\phi^{*\prime}(v))=\delta^{*}(v)$ Thus, we have a contradiction if we report an error saying $d_{Z^{*}}(v)<\delta^{*}(v)$ 



Now let v be any vertex in $Z^{*}$ with $d_{Z^{*}}(v)>\delta^{*}(v)$ . Let uv and wv the the incident darts from our construction that are exactly $\delta^{*}(v)$ apart in the successor order around v. Then in $Z^{\prime}$ we must get from $\phi^{*\prime}(u v)$ to $\phi^{*\prime}(w v)$ /following successors $\delta^{*}(v)$ times around $\phi^{*\prime}(v)$ . However,$\delta^{*}(v)=\delta^{\prime}(\phi^{*\prime}(v))$ ,and since $Z^{\prime}$ is a configuration, this implies $\phi^{*\prime}(u v)=\phi^{*\prime}(w v)$ 



We know that $\phi^{*\prime}(u v)=\phi^{*\prime}(w v)$ ,so as in our construction, we can apply Lemma 9.7 with $Z=Z^{*}$ and $\phi^{\prime}=\phi^{*\prime}$ and an input identification request (uv, wv). The result is a homomorphic image $Z^{**}$ with homomorphisms $\phi^{**}$ from $Z^{*}$ to $Z^{**}$ and $\phi^{**^{\prime}}$ from $Z^{**}$ to $Z^{\prime}$ . We can now let $Z^{**}$ play the role of $Z^{*}$ ,with,$\phi^{**}\circ\phi^{*}$ the new $\phi^{*}$ and $\phi^{**\prime}$ the new $\phi^{*\prime}$ 



Finally, we have the last case in our construction with a boundary vertex v of $Z^{*}$ where uv and wv are the first and the last in the successor list of darts with head v and the length of the list is exactly $\delta^{*}(v)$ The image in $Z^{\prime}$ with the homomorphy $\phi^{*\prime}$ has the same successor sequence from $\phi^{*\prime}(u v)$ to 

$\phi^{*\prime}(w v)$ of length $\delta^{*}(v)$ but since $Z^{\prime}$ is a configuration and $\delta^{\prime}(\phi^{*\prime}(v))=\delta^{\prime}(v)$ , we conclude that the list is cyclic in $Z^{\prime}$ with $\phi^{*\prime}(u v)$ the successor of $\phi^{*\prime}(w v)$ 



Since Z′is loop free, we know it has an inner facial triangle with distinct vertices $u^{\prime}\;=\;\phi^{*\prime}(u)$ $v^{\prime}=\phi^{*\prime}(v)$ ,and $w^{\prime}=\phi^{*\prime}(w)$ including an edge (consisting of two darts) between $u^{\prime}$ and $w^{\prime}$ .This implies that u, v, and w are distinct, so we have a contradiction if we report a boundary error because they are not distinct.



In our construction, we added the boundary dart uw with reversal wu to $Z^{*}$ , assigning all the relevant predecessors and successors so that the homomorphism $\phi^{*\prime}$ can be extended to map uw and wu to the darts in $u^{\prime}w^{\prime}$ and $w^{\prime}u^{\prime}$ . The homomorism $\phi^{*}$ fromZto $Z^{*}$ is not affected by this addition, for in the image of Z, we only changed boundary nil-pointers from uv and wv.



We have thus proved that all our modifications of $Z^{*}$ maintain the homomorphisms $\phi^{*}$ and $\phi^{*\prime}$ It is also clear that if we terminate, it is because we respect the degrees in $\delta^{*}$ so that $(Z^{*},\delta^{*})$ is a pseudo-configuration.



The next question is whether we are sure to terminate. First consider the case where we add a new boundary dart uw with reversal wu around v that thereby becomes inner. The homomorphic image of an inner vertex cannot be a boundary vertex, so each vertex can only turn from boundary to inner once.The number of boundary darts added is therefore at most twice the number of boundary vertices in Z.All other operations are dart identifications, each of which reduces the number of dart identifiers in $Z^{*}$ The total number of dart identifications is therefore bounded by twice the number of boundary vertices plus the number of dart identifiers in Z.



Finally, we want to argue that the outcome $(Z^{*},\delta^{*})$ is unique up to an isomorphism. Suppose we have obtained two outcomes $(Z_{1}^{*},\delta_{1}^{*})$ and $(Z_{2}^{*},\delta_{2}^{*})$ . We can then let $(Z_{2}^{*},\delta_{2}^{*})$ play the role of $(Z^{\prime},\delta^{\prime})$ for $(Z_{1}^{*},\delta_{1}^{*})$ and vice versa. We now know that $\phi_{1}^{*\prime}\circ\phi_{1}^{*}=\phi_{2}^{*}$ ,so any vertex from Z identified by φ* must also be identified by $\phi_{1}^{*}$ , and vice versa. We also note from our construction that $V(Z_{i}^{*})=\widetilde{\phi_{i}^{*}(V(Z))}$ 1(this does not hold for the darts, as we may add darts). We conclude that $|V(Z_{1}^{*})|=|V(Z_{2}^{*})|$ . This further implies that $\phi_{1}^{*\prime}$ must be 1-1 from $V(Z_{1}^{*})$ to $V(Z_{2}^{*})$ ), but then $\phi_{1}^{*\prime}$ is also 1-1 from $E(Z_{1}^{*})\mathrm{to}E(Z_{1}^{*})$ ,implying $|E(Z_{1}^{*})|\leqslant|\widetilde{E}(Z_{2}^{*})$ .A symmetric argument implies $|E(Z_{2}^{*})|\leqslant|E(Z_{1}^{*})|,\mathrm{so}|E(Z_{1}^{*})|=|E(Z_{2}^{*})|$ ,and therefore $\phi_{1}^{*\prime}$ is a bijective homomorphism, which is equivalent to saying it is an isomorphism.□

Often, it is important that we can handle dart identification requests in batches or sequentially, one at a time. To this end, we can use the construction of Lemma 9.8 to prove:

Lemma 9.9. Let a pseudo-configuration $(Z,\delta)$ and two sets $S_{1}$ and $S_{2}$ of dart identification requests be qiven. Suppose that there is a homomorphism φ′ from $(Z,\delta)$ to a pseudo-confiquration $(Z^{\prime},\delta^{\prime})$ such that φ′ respects $S_{1}\cup S_{2}$ . As in Lemma 9.8, we can successfully construct a free homomorphism $\phi^{*}$ from $(Z,\delta)t o(Z^{*},\delta^{*})$ respecting $S_{1}\cup S_{2}$ by first constructinq a free homomorphism φ* from $(Z,\delta)$ to $(Z_{1}^{*},\delta_{1}^{*})$ 一respecting $S_{1}$ , and second constructing a free homomorphism $\phi_{2}^{*}$ from $(Z_{1}^{*},\delta_{1}^{*})$ |to $(Z_{12}^{*},\delta_{12}^{*})$ respecting 

$$S_{2}^{*}=\{(\phi_{1}^{*}(e),\phi_{1}^{*}(f)\mid(e,f)\in S_{2}\}.$$

The composition $\phi_{2}^{*}\circ\phi_{1}^{*}$ is a free homomorphism from (Z, δ) to $(Z_{12}^{*},\delta_{12}^{*})$ respecting $S_{1}\cup S_{2}$ :,and therefore $(Z_{12}^{*},\delta_{12}^{*})$ is isomorphic to $(\overset{\circ}{Z}{}^{*},\delta^{*})$ |.



### 9.4 Degree ranges 

For our discharging rules, it is important that we can specify, for boundary vertices v, not just a degree δ(v) but a range of degrees $[\delta^{-}(v),\delta^{+}(v)]$ . Indeed we may have $\delta^{+}(v)=\infty$ implying that v can embed to a vertex of arbitrarily high degree. We shall use $(Z,\delta^{-},\delta^{+})$ to denote such a configuration with a range of degrees. For an inner vertex v, we have only one degree option $d_{Z}(v)=\delta^{-}(v)=\delta^{+}(v)$ .For a boundary vertex v, we need $\delta^{-}(v)>d_{Z}(v)$ !. We can think of $(Z,\delta^{-},\delta^{+})$ as representing the set of confi gurations $(Z,\delta)$ such that $\delta(v)\in[\delta^{-}(v),\delta^{+}(v)]$ for all vertices v in Z.

We will now describe how to handle a set S of dart identification requests for a configuration $(Z,\delta^{-},\delta^{+})$ with degree ranges. The desired output is set of configurations with degree ranges $(Z_{1}^{*},\dot{\delta}_{1}^{*-},\delta_{1}^{*+}),\ldots,(Z_{k}^{*},\dot{\delta}_{k}^{*-},\delta_{k}^{*+})$ satisfying that $(Z^{*},\delta^{*})$ belongs to some $(Z_{i}^{*},\delta_{i}^{*-},\delta_{i}^{*+}),1\leqslant i\leqslant k,$ ,if and only if there is a $(\stackrel{\wedge}{Z,\delta})\in(Z,\delta^{-},\delta^{+})$ such that $(Z^{*},\delta^{*})$ is the free homomorphic image of $(Z,\delta)$ respecting S as described in Lemma 9.8. If there is no such $(Z^{*},\delta^{*})$ 1,then the construction is given up.

We shall basically mimic our previous algorithm to construct such a homomorphic image for config uration with specified individual degrees (not ranges). The first step is again to apply Lemma 9.7. This yields the pseudo-triangulation $Z^{*}$ and a homomorphism $\phi^{*}$ from Z to $Z^{*}$ respecting S. Again we check for loops, giving up if any is found. For the degree ranges, for each $v^{*}$ in $Z^{*}$ , we let the degree range $[\delta^{*-}(v^{*}),\delta^{*-}(v^{*})]$ be the intersection of the degree ranges $[\delta^{-}(v),\delta^{+}(v)]$ of all v with $\phi^{*}(v)=v^{*}$ . If the intersection is empty, we give up. This corresponds to the degree mismatch when we only had a single specified degree for each vertex. The corresponding pseudo-code is presented in Algorithm A.4.1.

We now have a $(Z^{*},\delta^{*-},\delta^{*-})$ that respects S, but it is typically not a configuration yet, so we need to modify it as we did in the specified single degree case. However, many of modifications we perform on a vertex v depend on its specified degree, and we may therefore have to subdivide the interval $[\delta^{*-}(v),\delta^{*+}]$ |.More precisely, first we create a copy $(Z^{*\prime},\delta^{*\prime-},\delta^{*\prime+})\mathrm{~o f~}(Z^{*},\delta^{*-},\delta^{*+})$ . Next,for some $\widehat{[d\in[\delta^{*-}(v),\delta^{*+}(v))}$ , we set $\delta^{*+}(v)=d$ and $\delta^{*\prime-}(v)=d+1$ .. In combination,$(Z^{*},\delta^{*-},\delta^{*+})$ and $(Z^{*\prime},\delta^{*\prime-},\delta^{*\prime+})$ cover exactly the same single degree configurations as before, and we can now continue the construction with a branch for each of them. However, we want to minimize the number of subdivisions so that we do not end up with more configurations $(Z_{i}^{*},\delta_{i}^{*-},\delta_{i}^{*+})$ than necessary.

As a first simple case, recall from the specified single degree case that we gave up with a sub-degree error if there was an inner vertex v with $d_{Z^{*}}(v)<\delta^{*}(v)$ . With degree ranges, we can give up with the same error if $d_{Z^{*}}(v)<\delta^{*-}(v)$ . As we modify our configuration, we will always check for such errors, so below we assume for all inner v that $d_{Z^{*}}(v)\geqslant\delta^{*-}(v)$ 1. The corresponding pseudo-code is presented in Algorithm A.4.5.



Since we are trying to avoid subdividing ranges, we prioritize looking for a vertex v with a single specified degree $\delta^{*}(v)=\delta^{*-}(v)=\delta^{*+}(v)$ with degree issues, as described below.

One degree issue is if a vertex v has a single specified degree $d_{Z^{*}}(v)>\delta^{*}(v)$ ,then as in the case without degree ranges, we identify two incident darts e and f of successor distance exactly $\delta^{*}(v)$ . This identification triggers a new cascade of homomorphic identification requests in $Z^{*}$ until we have a new homomorphic image. The process involves vertex identifications, and every time we identify two vertices u and v, the resulting range is the intersection of the ranges of u and v, and we give up if this intersection is empty. At the end, we also check for loops. The corresponding pseudo-code is presented in the if clause of Algorithm A.4.7.



Another degree issue is if a boundary vertex v has a single specified degree $\delta^{*}(v)=d_{Z^{*}}(v)$ . If uv and wv are the incident boundary arcs, then this is the case where we added a new boundary edge between u and w, turning v into an inner vertex. The corresponding pseudo-code is presented in the else-if clause of Algorithm A.4.7.



If no vertex with a single specified degree has degree-issue, we look for a vertex v with $\delta^{*-}(v)<\delta^{*+}(v)$ and $\delta^{*-}(v)\leqslant d_{Z^{*}}(v)$ We subdivide this interval into a single degree $\delta^{*}(v)=\delta^{*-}(v)$ and the reminder $[\delta^{*-}(v)+1,\delta^{*+}(v)]$ We continue with a branch for each of the resulting two configurations. The corresponding pseudo-code is presented in Algorithm A.4.9. With each brach we return to see if some of the previous cases apply before we do any additional branching.



Note that when none of the cases apply, then for each inner vertex v, we have a single specified degree $\delta^{*}(v)=\delta^{*-}(v)=\delta^{*+}(v)=d_{Z^{*}}(v)$ and for each other vertex v, we have $\delta^{*-}(v)>d_{Z^{*}}(v)$ , so indeed this is a pseudo-configuration with specified degree ranges. The overall algorithm for resolving degree-issues is presented in Algorithm A.4.4.



The above process terminates (in exponential time, but here, for computer checks, we are not concerned about efficiency) even if some vertices v have $\delta^{*+}(v)=\infty$ .Tosee this, first note that when we subdivide a range, the branches correspond to disjoint degree combinations. Also, when we branch,we single out a specified single degree $\delta^{*}(v)\leqslant d_{Z^{*}}(v)$ Thus it suffices to bound the maximal possible degree. It is easy to see that the sum of boundary degrees can only decrease, and for inner vertices,the degree can only decrease. Thus we can never get a degree that is bigger than the the sum of the boundary degrees or the maximal in-degree in the input pseudo-triangulation Z.

Since we are just mimicking the single degree case, it should be clear that the branching leads to the desired set of configurations. Thus we have 



Lemma 9.10. Assume that we are given a pseudo-configuration $(Z,\delta^{-},\delta^{+})$ with degree ranges and a set S of dart identification requests. We will construct configurations with degree ranges $(Z_{1}^{*},\delta_{1}^{*-},\delta_{1}^{*+}),\ldots,(Z_{k}^{*},\delta_{k}^{*-},\delta_{k}^{*+})$ with homomorphisms $\phi_{i}^{*}$ from Zto $Z_{i}^{*}$ such that $(Z^{*},\delta^{*})$ belongs to some $(\widetilde{Z_{i}^{*}},\delta_{i}^{*-},\delta_{i}^{*+}),\:\widetilde{1\leqslant i\leqslant k}$ , if and only if there is a $(Z,\delta)\in(Z,\delta^{-},\delta^{+})$ such that.$(Z^{*},\delta^{*})$ is the 

free homomorphic image by $\phi_{i}^{*}$ of (Z, δ) respecting S (as described in Lemma 9.8). If there is no such $(Z^{*},\delta^{*})$ 1, then the construction will tell that there are no solutions.



The pseudo-code for the algorithm behind Lemma 9.10 is found in Algorithm A.4.3.

While this not important for correctness,we note the representation $(Z_{1}^{*},\delta_{1}^{*-},\delta_{1}^{*+}),\ldots,(Z_{k}^{*},\delta_{k}^{*-},\delta_{k}^{*+})$ that we construct for Lemma 9.10, is minimal in the following sense. For any $(Z,\delta)\in(Z,\tilde{\delta}^{-},\delta^{+})$ with a homomorphic image respecting S, there is exactly one homomorphism $\phi_{i}^{*}$ that is valid in the sense that for every $v\in Z,\mathrm{i f}v^{*}=\phi_{i}^{*}(v)$ is internal to the image $Z_{i}^{*}$ ,then $\vec{d}_{Z_{i}^{*}}(v^{*})=\delta(v)$ ,and if $v^{*}$ is on the boundary of $Z_{i}^{*}$ ,then $d_{Z_{i}^{*}}^{*}(v^{*})<\delta(v)$ 1. In fact,$(Z_{i}^{*},\delta_{i}^{*-},\delta_{i}^{*+})$ is exactly the union of the images of all $(Z,\delta)\in(Z,\delta^{-},\delta^{+})$ for which $\phi_{i}^{*}$ is valid.

#### 9.4.1 Free combination of discharging rules with degree ranges 

We want to ask if a given set of discharging rules $R_{1},\ldots,R_{\ell}$ can possibly be combined to send charge over an oriented edge or dart.$e=s t$ in some triangulation G 

Recall that a rule $R_{i}$ consists of a configuration with degree ranges $(Z_{i},\delta_{i}^{-},\delta_{i}^{+})$ 1, a charge $r_{i}$ , and an oriented edge $s_{i}t_{i}$ . For the purpose of combining rules, we will just view $s_{i}t_{i}$ as a dart e with $\mathit{t a i l}(e_{i})=s_{i}$ and $\mathit{h e a d}(e_{i})=t_{i}$ .Rule $R_{i}$ applies to $e=s t$ in G if and only if there is a homomorphism $\phi_{i}^{\prime}$ from $Z_{i}$ to G such that $\phi_{i}^{\prime}(e_{i})=e$ and such that for each $v_{i}\in Z_{i},\:d_{G}(\phi^{\prime}(v_{i}))\in[\delta^{-}(v_{i}),\delta^{+}(v_{i})]$ If rules $R_{1},\ldots,R_{\ell}$ all apply to e, then they send charge $\textstyle\sum_{i=1}^{\ell}r_{i}$ over e.



To see if the rules $R_{1},\ldots,R_{\ell}$ apply, we can equivalently look at the disjoint union 

$$(Z^{\sqcup},\delta^{\sqcup-},\delta^{\sqcup+})=(Z_{1},\delta_{1}^{-},\delta_{1}^{+})\sqcup\cdots\sqcup(Z_{\ell},\delta_{\ell}^{-},\delta_{\ell}^{+}).$$

We then ask if it contains a pseudo-configuration $(Z,\delta)\in(Z^{\sqcup},\delta^{\sqcup-},\delta^{\sqcup+})$ with a homomorphism $\phi^{\prime}$ to G mapping each $e_{i}$ to e.



We now apply Lemma 9.10 to $(Z^{\sqcup},\delta^{\sqcup-},\delta^{\sqcup+})$ !with identification requests 

$$S=\{(e_{i},e_{i+1})\mid i=1,\ldots,\ell-1\}.$$

Since $\phi^{\prime}$ respects S, the construction will be successful, resulting in free homomorphic images $(Z_{1}^{*},\widetilde{\delta_{1}^{*-}},\widetilde{\delta_{1}^{*+})},\ldots,(\widetilde{Z_{k}^{*}},\delta_{k}^{*-},\delta_{k}^{*+})$ ,one of which contains the homomorphic image $(Z^{*},\delta^{*})$ of $(Z,\delta)$ Note that Lemma 9.10 also provides the free homomorphisms $\phi_{i}^{*}$ from Z to $Z_{i}^{*}$ 

We shall view the free combination of the discharging rules $R_{1},\ldots,R_{\ell}$ as a set of combined discharging rules $R_{i}^{*}~(1\leqslant i\leqslant\ell)$ where 



$$R_{i}^{*}=((Z_{i}^{*},\delta_{i}^{*-},\delta_{i}^{*+}),e_{i}^{*},r_{i}^{*}){\mathrm{~w i t h~}}e_{i}^{*}=\phi_{i}^{*}(e_{0}){\mathrm{~a n d~}}r_{i}^{*}=\sum_{i=1}^{\ell}r_{i}.$$

Each of these $R_{i}^{*}$ is called a free combination of $R_{1},\ldots,R_{\ell}$ . If the above free combination of $R_{1},\ldots,R_{\ell}$ fails in the sense of producing an empty set of combined discharging rules, then we know that these rules cannot be combined to send charge over any oriented edge st in any triangulation G. The converse is not true, for we only know that each $Z_{i}^{*}$ is a pseudo-triangulation. In principle, it may not even be planar.

Instead of combining many discharging rules directly as suggested above, we will add discharging rules to the combination, one at a time, as justified by Lemma 9.9. For example, suppose that we have computed the combined discharging rules $R_{1}^{*}\ldots,R_{k}^{*}$ for $R_{1}\ldots,R_{\ell}$ To add a new rule $R_{\ell+1}$ to the combinations, for $i=1,\cdots,k$ ,we compute the set of combined discharging rules for the two rules $R_{i}^{*}$ and $R_{\ell+1}$ ,and then we take the union of all these sets.



Returning to the problem of computing the maximal discharge over any edge, let $R_{1},\ldots,R_{s}$ be the complete set of discharging rules from Figure 6 including their mirror versions. For $i=0,\ldots,s,$ , we want to construct (c $\mathcal{R}_{i}$ consisting of all the free combinations of all the subsets of rules from $R_{1},\ldots,R_{i}$ .At the end, we will return the maximal charge of any rule in $\mathcal{R}=\mathcal{R}_{s}$ 



We define a "neutral" discharging rule $R_{0}=((Z_{0},\delta_{0}^{-},\delta_{0}^{+}),e_{0},0)$ ,where $Z_{0}$ has two vertices so and $t_{0}$ and two darts; namely $e_{0}=s_{0}t_{0}$ and its reverse $t_{0}s_{0}$ .. Moreover,$\delta_{0}^{-}(s_{0})=\delta_{0}^{-}(t_{0})=1$ and $\delta_{0}^{+}(s_{0})=$ $\delta_{0}^{+}(t_{0})=\infty$ . Note that the free combination of $R_{0}$ and any rule $R_{i}$ is a set consisting of a rule isomorphic to $R_{i}$ 



We now initialize with $\mathcal{R}_{0}^{*}=\{R_{0}\}$ . Then, for $i=1,\ldots,s$ , we start by setting $\mathcal{R}_{i}^{*}=\mathcal{R}_{i-1}^{*}$ . Next, for every combined rule $R_{i-1}^{*}\in\mathcal{R}_{i-1}^{*}$ , we construct and add all free combinations of $R_{i-1}^{*}$ and $R_{i}$ to $\mathcal{R}_{i}^{*}$ Finally, we set $\mathcal{R}^{*}=\mathcal{R}_{s}$ 



In summary, we have proved the following.

Lemma 9.11. Based on a set of discharging rules R, we can construct a complete set R* of free combi nations of subsets of discharqinq rules from R such that if there are some discharqinq rules $R_{1},\ldots,R_{\ell}\in\mathcal{R}$ that can be combined to send charqe r over some dart e in some trianqulation G, then $R_{1},\ldots,R_{\ell}$ has a free combination $R^{*}\in\mathcal{R}^{*}$ that sends this charqe over e. More precisely, with 

$$R^{*}=((Z^{*},\delta^{*-},\delta^{*+}),e^{*},r^{*}),$$

we have $r^{*}=r$ and a homomorphism $\phi^{*\prime}$ from $Z^{*}$ to G mapping $e^{*}$ to e and each $v^{*}\in Z^{*}$ to a vertex v in G with $\delta^{*-}(v^{*})\leqslant d_{G}(v)\leqslant\delta^{*+}(v)$ 



The corresponding pseudo-code is found in Algorithm A.8.2.

Together with the pseudo-code we have pointers to the C++ implementations. As stated in Lemma A.1, when this C++ program was executed on our discharging rules depicted in Figure 6, the maximal edge charge found was 8. This completes the proof of Lemma 7.1.



Later we shall need the following lemma on the possible ranges for our discharging rules from Figure 6.



#### Lemma 9.12. For every free combination 

$$R^{*}=((Z^{*},\delta^{*-},\delta^{*+}),e^{*},r^{*})$$

of our discharging rules from Figure 6, for every vertex $v^{*}\in Z^{*}$ ,the degree range is one of the following three types:

• a single degree, that is,$\delta^{*-}(v^{*})=\delta^{*+}(v^{*})$ 7

• the range [5, 6], or 

• an infinite range with $\delta^{*-}(v^{*})<\delta^{*+}(v^{*})=\infty$ 

Proof. The statement is true for all the original rules from Figure 6, and is also trivially closed under the intersection of intervals (when different vertices are identified). The only other way we get new intervals is by subdividing an interval, splitting off the lowest degree, but we still remain within the three types above.



## 10 Reducible configurations in pseudo-configurations 

We shall often need to check if a reducible configuration (Z, δ) embeds into a given pseudo-configuration $(Z^{*},\delta^{*})$ 1.



Cut-vertices. So far, we have only defined homomorphisms for configurations without cut-vertices.However, a configuration (Z, δ) may have a cut-vertex v (in principle, there could be more cut-vertices,but we never have more than one in our reducible configurations in D). By (Z3) such a cut-vertex should have exactly two outer neighbors, that is,$\delta(v)=\widehat{d_{Z}(v)}+2.\quad\mathrm{B y}\quad(\mathrm{Z}5)$ , when we embed (Z, δ)into a triangulation, then these two outer neighbors should be non-consecutive around v as illustrated in Figure 1.



A different way of describing the requirements (Z3) and (Z5) is that we consider extending Z with one of the outer neighbors in one of the two possible positions between the two blocks of Z incident to v. The result $Z^{u}$ has no cut-vertex, and now any embedding of $Z^{u}$ into a triangulation includes an embedding of Z satisfying (Z3) and (Z5).



Using degree ranges, we extend δ to cover u. We have no special degree restrictions on u so we set $\delta^{u-}(u)=d_{Z^{u}}(u)+1$ and $\delta^{u+}(u)=\infty$ . All other vertices $v\in Z$ have $\delta^{u-}(v)=\delta^{u+}(v)=\delta(v)$ 1. Now $(Z^{u},\delta^{u-},\delta^{u+})$ is configuration without cut-vertices, so $(Z^{u},\delta^{u-},\delta^{u+})$ is also a pseudo-configuration.

Recall that we have two possible placements of the outer neighbor, hence two corresponding extensions $(Z^{u_{1}},\delta^{u_{1}-},\delta^{u_{1}+})$ and $(Z^{u_{2}},\delta^{u_{2}-},\delta^{u_{2}+})$ 



We now define that $\phi^{*}$ is a homomorphism from the configuration $(Z,\delta)$ with cut-vertex v into a pseudo-confiquration $(Z^{*},\delta^{*})$ if and only if $\phi^{*}$ can be extended to a homomorphism from $(Z^{u_{1}},\delta^{u_{1}-},\delta^{u_{1}+}){\mathrm{~o r~}}(Z^{u_{2}},\delta^{u_{2}-},\delta^{u_{2}+})$ into $(Z^{*},\delta^{*})$ . The reason that we have to consider both of these extensions is that the original cut-vertex v could map to a boundary vertex of $(Z^{*},\delta^{*})$ ,and then it would only be one of the outer neighbors of v that would map into $(Z^{*},\delta^{*})$ 1. We note that this definition easily extends to cases with multiple cut-vertices, but with c cut-vertices, we would have to consider 2c diff erent extensions.



Having defined homomorphisms from configurations (Z,δ), it is easily seen that Lemma 9.2 holds for this case as well (nothing in the proof rules out cut-vertices except that homormophisms were not defined with cut-vertices). Thus we have 



Lemma 10.1. Let (Z, δ) be a configuration of diameter at most 4. If φ is a homomorphism from (Z, δ)to G, and G has no obstructinq cycle whose vertices are in $\phi(Z)$ 1, then φ is 1-1 (so φ is an embedding showing that (Z, δ) is contained in G). Moreover,$\mathit{i f}\left(Z,\delta\right)$ further satisfies condition (ii) of Lemma 3.1,then (Z, δ) is induced in G.



Often the question is if there is any reducible configuration $(Z,\delta)\in{\mathcal{D}}$ that has a homomorphism $\phi^{*}$ into $(Z^{*},\delta^{*})$ . For uniformity of code, it is convenient to convert all $(Z,\delta)\in{\mathcal{D}}$ 'to configurations with degree ranges $(Z^{\prime},\delta^{\prime-},\delta^{\prime+})$ 1. If Z has no cut-vertex, we just use $\widehat{(Z^{\prime},\delta^{\prime-},\delta^{\prime+})}=(Z,\delta,\dot{\delta})$ If Z has a cut-vertex, we check both the extended configurations $(Z^{u_{1}},\delta^{u_{1}-},\delta^{u_{1}+})$ and $(Z^{u_{2}},\delta^{u_{2}-},\delta^{u_{2}+})$ !described above. When we have a configuration with degree $(Z^{\prime},\dot{\delta^{\prime-}},\delta^{\prime+})$ 1, we need to check that the homomorphism $\phi^{*}$ satisfies $\delta^{\prime-}(v)\leqslant\delta^{*}(\phi^{*}(v))\leqslant\delta^{\prime+}(v)$ for all $v\in Z^{\prime}$ 



To facilitate the checking for homomorphisms, it is convenient to select a special dart $f=x y$ for each reducible configuration $(Z,\delta)$ Weselect it to maximize $(\delta(y),\delta(x))$ lexicographically. When we have our reducible configuration with degree ranges $(Z^{\prime},\delta^{\prime-},\delta^{\prime\dot{+}})$ ,we have $\delta^{\prime-}(x)=\delta^{\prime+}(x)=\delta(x)$ and $\delta^{\prime-}(y)=\delta^{\prime+}(y)=\delta(y)$ Since $Z^{\prime}$ has no cut-vertex, a homomorphism $\phi^{*}$ from $Z^{\prime}$ to $Z^{*}$ ci is uniquely determined by the image $f^{*}$ offin $Z^{*}$ .The rest of $\phi^{*}$ is then determined by the homomorphic requirements. Constructing $\phi^{*}$ from $\phi^{*}(f)=f^{*}$ fails if it cannot map all of Z' into $Z^{*}$ . Assuming that $\phi^{*}$ was constructed successfully into $Z^{*}$ , we have to check that $\delta^{\prime-}(v)\leqslant\delta^{*}(\phi^{*}(v))\leqslant\delta^{\prime+}(v)$ for all 

$v\in Z^{\prime}$ 



Note that we only have to check for $f^{*}\in Z^{*}$ such that $\delta^{*}(\mathit{h e a d}(f^{*}))=\delta(t)$ and $\delta^{*}(\mathit{t a i l}(f^{*}))=\delta(s)$ This restriction on $f^{*}$ was quite important for speed.



Center vertices and centered reducible configurations. The target pseudo-configuration $(Z^{*},\delta^{*})$ may have a distinguished center vertex $c^{*}\;\in\;Z^{*}$ Recall from Lemma 3.2 (D1) that our reducible configurations (Z, δ) in D have at most one vertex of degree above 8. If Z has such a high degree vertx $c,\delta(c)>8$ ,then we want the homomorphism $\phi^{*}$ from (Z, δ) to $(Z^{*},\delta^{*})$ to map c to $c^{*}$ . To emphasize this property, we say that the homomorphism $\phi^{*}$ and the image of $(Z,\delta)$ are centered.

Note that the special edge $f=s t$ from $(Z,\delta)$ was chosen above to maximize c $\delta(t)$ ,so t is the high degree vertex of Z if any. If so, we should only consider mapping f to darts $f^{*}$ with head($(f^{*})=c^{*}$ 

The centering is important when we have a homomorpism φ from a reducible configuration $(Z,\delta)$ to an extended degree-bounded ball $\bar{B}_{2}^{8}(v)$ , for if the image is centered in $\bar{B}_{2}^{8}(v)$ 1, then it must be contained in the non-extended $B_{2}^{8}(v)$ which is what we normally require.



The pseudo-code to check if there is homomorphism $\phi^{*}$ from a reducible configuration (Z, δ) to a centered pseudo-configuration $(Z^{*},\delta^{*})$ is described in Algorithm A.6.6.



### 10.1 Configuration with degree ranges blocked by reducible configurations 

We say that our set of reducible configurations D blocks a configuration with degree ranges $(Z^{*},\delta^{*-},\delta^{*+})$ and center $c^{*}$ if every $(Z^{*},\delta^{*})\in(\bar{Z}^{*},\delta^{*-},\delta^{*+})$ contains the homomorphic image of some reducible configuration from D. Unfortunately there could be infinitely many $(Z^{*},\delta^{*})\in(Z^{*},\delta^{*-},\delta^{*+})$ because degree ranges could be infinite if $\delta^{*-}(v^{*})<\delta^{*+}(v^{*})=\infty$ for some $v^{*}\in Z^{*}$ . However, we claim that for each $v^{*}\in Z^{*}$ , we only need to consider a bounded range, as described in the lemma below.

Lemma 10.2. Consider a configuration,$(Z^{*},\delta^{*-},\delta^{*+})$ with degree ranges and center $c^{*}$ . Define $\delta^{*\pm}$ such that $\delta^{*\pm}(c^{*})\quad=\quad\delta^{*-}(c^{*})\quad\mathit{i f}\quad\delta^{*+}(c^{*})\quad\leqslant\quad12,$ : otherwise $\delta^{*\pm}(c^{*})=\delta^{*+}(c^{*})$ . For vertices $v^{*}\;\neq\;c^{*}$ ,$\delta^{*\pm}(v^{*})=\delta^{*-}(v^{*})\quad\text{if}\quad\delta^{*+}(v^{*})\leqslant8$ ;otherwise $\delta^{*\pm}(v^{*})=\delta^{*+}(v^{*})$ .Then $(Z^{*},\delta^{*-},\delta^{*+})$ is blocked by D $\mathit{i f}\left(Z^{*},\delta^{*\pm},\delta^{*+}\right)$ is blocked by D.



Proof. Suppose that $(Z^{*},\delta^{*\pm},\delta^{*+})$ is blocked by D, and consider any $(Z^{*},\delta^{*})\in(Z^{*},\delta^{*-},\delta^{*+})$ 1. Define $\delta^{*\prime}$ such that $\delta^{*\prime}(v)=\stackrel{\cdot}{\delta^{*}(v)}\text{if}\delta^{*}(v)\geqslant\delta^{*\pm}$ ; otherwise,$\delta^{*\prime}(v)=\delta^{*\pm}(v)$ .Then $\dot{(}Z^{*},\delta^{*\prime})\in(Z^{*},\dot{\delta^{*\pm}},\delta^{*+})$ 1.Therefore, by assumption, we have a homomorphism $\phi^{*}$ from some $(Z,\delta)\in\mathcal{D}\mathrm{~t o~}(Z^{*},\delta^{*\prime})$ . However, if for any $v^{*}\in Z^{*}$ ,we have $\delta^{*\prime}(v^{*})>\delta^{*}$ ,then $\delta^{*\prime}(v^{*})>12{\mathrm{~i f~}}v^{*}=c^{*}$ ; otherwise $\delta^{*\prime}(v^{*})>8$ . In either case, we conclude that $v^{*}$ is not the image of any v ∈ Z. This is clear in the case where $v^{*}\neq c^{*}$ ,and for the center, it follows because reducible configurations from D have no vertices of degree above 12(c.f. Lemma 3.2 (D1)). We conclude that $\phi^{*}$ is also a homomorphism from $(Z,\delta)\;{\mathrm{t o}}\;(Z^{*},\delta^{*})$ 1. The same consideration holds for the center $c^{*}$ .□

The pseudo-code to check if a configuration with degree ranges is blocked by D is described in Algorithm A.7.1.



### 10.2 The maximal charge over an edge without reducible configurations 

We want to bound the maximal possible discharge over an oriented edge uv assuming that $B_{2}^{8}(v)$ and no obstructing cycle and that no reducible configurations from D. The discharge r over uv is determined by the concrete discharging rules $R_{1},\ldots,R_{\ell}$ embedding into G sending charge over uv. Recall from Lemma 9.11 that we constructed a complete set $\mathcal{R}^{*}$ of free combinations of subsets of discharging rules from R.Then $R_{1},\ldots,R_{\ell}$ has a free combination $R^{*}\in\mathcal{R}^{*}$ :that sends the charge $r^{*}=r$ over uv. More precisely.with 



$$R^{*}=((Z^{*},\delta^{*-},\delta^{*+}),e^{*},r^{*}),$$

we have $r^{*}=r$ and a homomorphism $\phi^{*\prime}$ from $Z^{*}$ t to G mapping $e^{*}$ to uv and each $w^{*}\in Z^{*}$ to a vertex w in G with $\delta^{*-}(w^{*})\leqslant d_{G}(w)\leqslant\delta^{*+}(w^{*})$ 



We shall always use the head of a (combined) discharging rule as the center of its configuration, that is, above the center of $Z^{*}{\mathrm{~i s~}}c^{*}={\mathit{h e a d}}(e^{*})$ the which is mapped to v. Then $Z^{*}$ maps into $\bar{B}_{2}^{8}(v)$ because every rule discharging over uv is mapped into $\bar{B}_{2}^{8}(v)$ |(c.f. proof of Lemma 6.4).

We now now define $(Z^{*},\delta^{*})\in(Z^{*},\delta^{*-},\delta^{*+})$ such that $\delta^{*}(w^{*})=d_{G}(\phi^{*\prime}(w^{*}))$ for every $w^{*}\in Z^{*}$ Suppose there is a reducible configuration $(Z,\delta)\in{\mathcal{D}}$ 'with a homomorphism $\phi^{*}$ into $(Z^{*},\delta^{*})$ mapping a vertex with degree above 8, if any, to the center $c^{*}=h e a d(e^{*})$ 1. Then we have the situation discussed above where $\phi^{*\prime}\circ\phi^{*}$ maps (Z, δ) to $B_{2}^{8}(v)$ . By assumption $B_{2}^{8}(v)$ has no obstructing cycles, so $(Z,\delta)$ is embedded into $B_{2}^{8}(v)$ !contradicting that $B_{2}^{8}(v)$ has no reducible configuration. We conclude conversely that if $R^{*}=((Z^{*},\widehat{\delta^{*-}},\delta^{*+}),e^{*},r^{*})$ Iis the free combination of the discharging rules sending charge over uv, then its configuration $(Z^{*},\delta^{*-},\delta^{*+})$  with center $\mathit{h e a d}(e^{*})$ is not blocked by D.

For brevity, we say that a (combined) discharging rule $R^{*}=((Z^{*},\delta^{*-},\delta^{*+}),e^{*},r^{*})$ |is blocked by D if its configuration $(\dot{Z^{*}},\delta^{*-},\dot{\delta^{*+}})$ with center $\mathit{h e a d}(e^{*})$ is blocked by D. We conclude that the maximal possible discharge over an oriented edge uv assuming that $B_{2}^{8}(v)$ has no obstructing cycle and no reducible configurations from D is bounded by the maximal discharge $r^{*}$ in a freely combined discharging rule $((\bar{Z^{*},\delta^{*-}},\delta^{*+}),e^{*},r^{*})\in\mathcal{R}^{*}$ that is not blocked by D.



Checking if a combined discharging rule is blocked. Recall from Lemma 9.12 that for any free combination $((Z^{*},\delta^{*-},\delta^{*+}),e^{*},r^{*})$ of our concrete discharging rules R from Figure 6, for every vertex $v^{*}\in Z^{*}$ ,the degree range is one of the following three types:

a single degree, that is,$\delta^{*-}(v^{*})=\delta^{*+}(v^{*})$ ,'

• the range [5, 6], or 

an infinite range with $\delta^{*-}(v^{*})<\delta^{*+}(v^{*})=\infty$ 

Recall from Lemma 10.2 that to check if $i\left(Z^{*},\delta^{*-},\delta^{*+}\right)$ is blocked, it suffi ces to check $\mathrm{i f}\;(Z^{*},\delta^{*\pm},\delta^{*+}))$ is blocked. In the above case with $\delta^{*+}=\infty$ , we get $\dot{\delta}^{*\pm}=\delta^{*+}(v^{*})$ .It follows that the maximal degree range in $(Z^{*},\delta^{*\pm},\delta^{*+}))$ is 2. Itisthus a finite problemto check if a combinedrewriting rule $\stackrel{\cdot}{((Z^{*},\delta^{*-},\delta^{*+}),e^{*},r^{*})}$ is blocked by D.



Generating all non-blocked freely combined discharging rules. Finally, we note that if the discharging rule $R^{*}=((Z^{*},\delta^{*-},\delta^{*+}),e^{*},r^{*})$ is blocked by D, then so is any free combination of $R^{*}$ and other discharging rules. Instead of first generating the complete set of discharging rules $\mathcal{R}^{*}$ from Lemma 9.11, and then dropping those that are blocked by D, it is more efficient to only generate those that are not blocked as follows.



Let $R_{1},\ldots,R_{s}$ :be all discharging rules, and let $R_{0}$ be the neutral discharging rule.

For each $i=0,\ldots,s$ ,we want to construct $\mathcal{R}_{i}^{*-\mathcal{D}}$ consisting of all free combinations not blocked by D for all subsets of rules from $R_{1},\ldots,R_{i}$ . At the end, we just return the maximal charge found in $\mathcal{R}_{s}^{*-\overset{\circ}{\mathcal{D}}}$ First, we set $\mathcal{R}_{0}^{*-\mathcal{D}}=\{R_{0}\}$ . Then, for $i=1,\ldots,s$ , we start by setting $\mathcal{R}_{i}=\mathcal{R}_{i-1}$ . Next, for every combined rule ${R_{i-1}^{*}}^{*}\in\mathcal{R}_{i-1}^{*-\mathcal{D}}$ ', we construct all the free combinations $R^{*}=((Z^{*},\delta^{*-},\delta^{*+}),e^{*},r^{*})$ ↓of $R_{i-1}^{*}$ and $R_{i}.\mathrm{I f}\left(Z^{*},\delta^{*-},\delta^{*+}\right)$ is not blocked by D, then we add $R^{*}$ $\mathcal{R}_{i}^{*-\mathcal{D}}$ '. Finally, we set $\mathcal{R}^{*-\mathcal{D}}=\mathcal{R}_{s}^{*-\mathcal{D}}$ .$\mathcal{R}^{*-\mathcal{D}}=\mathcal{R}_{s}^{*-\mathcal{D}}$ In summary, we have proved:

Lemma 10.3. Based on a set of discharging rules R from Figure 6, we can construct a complete set $\mathcal{R}^{*-\mathcal{D}}$ of free combinations not blocked by D of subsets of discharging rules from R.

The pseudo-code for this is found in Algorithm A.8.2. Together with the pseudo-code, we have pointers to the C++ implementations. As stated in Lemma A.2, when executing this $\mathrm{C^{++}}$ program on our discharging rules depicted in Figure 6 together with the reducible configurations from D, then the maximal discharge found was 5. This completes the proof of Lemma 7.2.

## Free cartwheels 

We will now make a generic description of what we call free cartwheels and free extended degree-bounded cartwheels. These are configurations that will be used in our computer checks to model the cartwheels and $B_{2}(v)$ and the extended degree-bounded cartwheels $\bar{B}_{2}^{8}(v)$ in any near-triangulation G, assuming that there are no obstructing cycles or vertices of degree below 5.



We start from a single vertex v with some degree $\delta(v)\geqslant5$ 

Next, we do the free completion to get the wheel around v. It is the near-triangulation $W(v)$ consisting of v in the center with its neighbors $v_{1},\ldots,v_{\delta(v)}$ around the boundary in this clockwise order. To get a configuration, we select degrees $\delta(v_{i})$ for the neighbors.



Next, we do the free completion again, to construct a generic free cartwheel $C(v)$  around v, which is also a near-triangulation. We start from the above wheel $W(v)$ .Next, for each neighbor $v_{i}$ , we pick a degree $\delta(v_{i})\geqslant5$ . The free cartwheel $C(v)$ is the union $\textstyle\bigcup_{u\in V(W(v))}^{\stackrel{\frown}{}}W(u)$ of the wheels around these vertices. Here, the wheels only intersect minimally: if u and w have distance 1 in $W(v)$ , then there are two other vertices $x_{1}$ and $x_{2}$ such that the intersection of $W(u)$ and $W(w)$ is the two triangles uwx and uwx2. If two vertices are non-neighbors in $W(v)$ 1, then they are non-consecutive in the neighbors of 1, then they are non-consecutive in the neighbors of $v,$ and then their wheels only intersect in v. Finally, we select degrees $\delta(u)$ for all vertices on the boundary.

For a free extended degree-bounded cartwheel $\bar{C}^{8}(v)$ , we use the same generation as above, but we only add the wheel around a vi if its degree is at most 8, that is,$\begin{array}{r}{\bar{C}^{8}(v)=W(v)\cup\bigcup_{u\in\{v_{1},\ldots,v_{\delta(v)}\},\delta(v_{i})\leqslant8}W(v_{i})\subseteq}\end{array}$ 

$C(v)$ 



We note that for the shape of the $\bar{C}^{8}(v)$ ,if the degree of $v_{i}$ is 9 or more, the exact degree does not matter, so we just record the degree as 9+, representing all the degrees in the range [9, ∞]. In fact, for all vertices except the center v, we will only pick degrees in $\{5,\ldots,8,9+\}$ . For the center v, the maximal degree used will be 11, since otherwise we can apply Lemma 7.3. The number of possible free extended degree bounded cartwheels $\bar{C}^{8}(v)$ , allowing the degree range 9+, is therefore finite.

We note that centers play an important role. When we talk about a homomorphism from a free extended degree-bounded cartwheel $\bar{C}^{8}(v)$ to an extended degree-bounded cartwheel $\bar{B}_{2}^{8}(v^{\prime})$ in a triangulation G, then it is understood that we map center to center, that is, v maps to $v^{\prime}$ . Moreover, as in Section 10, a homomorphism from a reducible configuration from D to $\bar{C}^{8}(v)$ has to map any vertex of degree above 8 to the center, which means that the reducible configuration would further map into the non-extended $B_{2}^{8}(v^{\prime})$ 1.



The following lemma states that the free extended degree bounded cartwheels $\bar{C}^{8}(v)$ can be used to model all the extended degree bounded cartwheels $\bar{B}_{2}^{8}(v)$ that we may find in any triangulation. It also implies the important statement of Lemma 6.5 that no local obstructing cycles and no reducible configurations in $\bar{B}_{2}^{8}(v)$ imply that there are no obstructing cycles in $\bar{B}_{2}^{8}(v)$ 1.

Lemma 11.1. For any vertex v in a trianqulation G, suppose that the extended deqree-bounded cartwheel $\bar{B}_{2}^{8}(v)$ has no vertices of deqree less than 5 and no local obstructinq cycle. Then $\bar{B}_{2}^{8}(v)$ is isomorphic to a free extended degree-bounded cartwheel $\bar{C}^{8}(v)$ . If, in addition,$B_{2}^{8}(v)$  does not contain the Birkhoff diamond in Figure 3(a), then $\bar{B}_{2}^{8}(v)$ does not have obstructinq cycles.



Proof. We claim for any vertex u that if $B_{1}(u)$ has no obstructing triangle containing u, then $B(u)$ is isomorphic to a wheel $W(u)$ . Firstly, the same neighbor cannot appear twice, as this would imply a parallel edge. Moreover, if there were an edge $u_{i}u_{j}$ between two non-consecutive neighbors around $u,$ then $u u_{i}u_{j}$ (if it exists) would be a separating triangle. Now let u be v or any neighbor of v of degree at most 8. Then u is in the non-extended degree bounded cartwheel $B_{2}^{8}(v)$ ,and therefore $u u_{i}u_{j}$ must be a local obstructing cycle. Since we exclude local obstructing cycles, it follows that $B_{1}(u)$ is isomorphic to a wheel.



In what follows, let $v_{1},\ldots,v_{\delta(v)}$ ,be the neighbors of v in the clockwise cyclic order. With this cyclic understanding $v_{i+1}=v_{1}{\mathrm{~i f~}}i=\delta{\widehat{(v)}}$ 



Let $v_{i}$ be a neighbor of v of degree at most 8. We know that $B_{1}(v)$ and $B_{1}(v_{i})$ are isomorphic to wheels. We also know that they intersect in $v,v_{i-1},v_{i},v_{i+1}$ . Suppose they also intersected in some other vertex vj. Then the edge $v_{i}v_{j}$ would be in $B_{1}(v)$ ,contradicting that it is isomorphic to a wheel.

Now consider two consecutive neighbors vi and $v_{i+1}$ of degree at most 8. They intersect in $v_{i},\thinspace v_{i+1},\thinspace v,$ and some vertex x outside $B_{1}(v)$ forming the triangle $v_{i}v_{i+1}x$ . Suppose they also intersect in a fifth vertex y outside $B_{1}(v)$ . Then $v v_{i}y v_{i+1}$ forms an obstructing cycle where only y is outside $B_{2}^{8}(v)$ ,contradicting that we had no local obstructing cycles.



Finally, consider two non-consecutive neighbors $v_{i}$ and $v_{i+1}$ of degree at most 8. Inside $B_{1}(v)$ ,they intersect only in v. If they also intersected in some vertex y outside $B_{1}(v)$ , then Then vviyvj forms an obstructing cycle where only y is outside $B_{2}^{8}(v)$ 1, contradicting that we had no local obstructing cycles.

This completes the proof that the extended degree bounded cartwheel $\bar{B}_{2}^{8}(v)$ contains a free extended degree bounded cartwheel $\bar{C}^{8}(v)$ . It remains to prove that $\bar{C}^{8}(v)$ is induced.

Suppose that there was an edge uw in $\bar{B}_{2}^{8}(v)$ which is not in $\bar{C}^{8}(v)$ ).Then u and w must be nonconsecutive boundary vertices of $\bar{C}^{8}(v)$ 1. By the definition of the extended degree-bounded cartwheel, u has a path $P_{u}$ to v where only the first vertex can be outside the non-extended degree-bounded cartwheel $B_{2}^{8}(v)$ 1. Let $P_{w}$ be a corresponding path from w and $P_{u w}$ thepath from u to w that is the symmetric between $P_{u}$ and $P_{w}$ . Then we have the cycle uv $P_{u w}$ a, which is of length at most 5 and is trivially local;is it obstructing? If it has length 5, we need to argue that it has at least two vertices on each side. This follows from the proof of Lemma 3.1 since $P_{u w}$ is not contained in the outer boundary of $\bar{C}^{8}(v)$ Thus,we conclude that $\bar{C}^{8}(v)$ 'is induced and hence isomorphic to $\bar{B}_{2}^{8}(v)$ 



Assume that $B_{2}^{8}(v)$ does not contain the Birkhoff diamond from Figure $3(\mathrm{a})$ . Our final step is to prove that $\bar{B}_{2}^{8}(v)$  does not have any obstructing cycle. Note that if $\bar{B}_{2}^{8}(v)=\widehat{B}_{2}^{8}(v)$ , then this follows from our assumption that there are no local obstructing cycles. Since we have no vertices of degree less than 5, an obstructing cycle R needs to have at least two vertices on each side. We define the interior as the side not containing vertices outside $\bar{B}_{2}^{8}(v)$ 1. Then the interior of R must be contained in $B_{1}(v)$ . For a contradiction, we will show that if R has more than one interior vertex, then its length is at least 6.

Let us first assume that v itself is interior to R together with at least one of its neighbors. Since all degrees are at least 5, the length of R is at least the degree of v, and it can only have length $\delta(v)$ if the interior is exactly $B_{1}(v)$ . It follows that R can only have length at most 5 if $B_{1}(v)$ is 5-regular, but then $B_{1}(v)\subseteq B_{2}^{8}(v)$ contains the Birkhoff diamond, contradicting our assumption. Thus R must have length 

$\geqslant6$ 



The only alternative for the interior of a cycle R in $\bar{B}_{2}^{8}(v)$ is that it is a path of d consecutive neighbors of v where $1<d<\delta(v)-2$ ,but since they are all of degree at least 5, if such a path has length d,then the ring has length at least $3+2d>6$ for $d>1$ . Thus, we conclude that $\bar{B}_{2}^{8}(v)$ has no obstructing cycles.□

### 11.1 Free cartwheels with limited degrees 

We will now describe a finite computer check to prove statements such as Lemma 8.1. The lemma concerns the extended degree-bounded ball $\bar{B}_{2}^{8}(v)$ 1. It states that if certain degree conditions are satisfied for the vertices in $\bar{B}_{2}^{8}(v)$ (degrees are measured in the underlying graph G), and v gets a certain final charge (at least 0), then either $\bar{B}_{2}^{8}(v)$ contains an obstructing cycle or a centered reducible configuration 

from D. Recall from Section 10 that centered implies that the reducible configuration is contained in $B_{2}^{8}(v)$ . To prove such a statement, we claim that it sufices to check all free extended degree-bounded cartwheels $\bar{C}^{8}(v)$ satisfying the same constraints: check if $\bar{C}^{8}(v)$ has the right final charge for v, and if so, check that $\left[\dot{\bar{C}}^{8}(v)\right.$ contain a reducible configuration from D. By the following lemma, it suffices to consider free cartwheels of degree at most 9.



Lemma 11.2. Consider a free extended degree-bounded cartwheel C centered at v. Suppose C has a vertex u $(u\neq v)$ of degree $\delta(u)>9$ and let $C^{\prime}$ be the result of setting $\delta^{\prime}(u)=9$ . Then v has exactly the same charge in C and $C^{\prime}$ and C and $C^{\prime}$ contain exactly the same centered reducible configurations from D.



Proof. First, we note that by the construction of extended degree-bounded cartwheels, u has to be a boundary vertex, and it must have $d_{C}(u)\leqslant5$ , so decreasing $\delta(u)$ to 9 cannot violate the constraint that 

$d_{C}(u)<\delta(u)$ 



Finally, we note that no discharging rules distinguish between degrees above 9, and neither do any reducible configurations, since u is not the center.□

For every extended degree-degree bounded ball $\bar{B}_{2}^{8}(v)$ in a triangulation G,there is a unique free extended degree-bounded ball C centered at v and with fixed degrees that homomorphically maps to $\bar{B}_{2}^{8}(v)$ . More precisely, there is a homomorphism φ such that the degree of w ∈ C is $d_{G}(\phi(w))$ ). However,we define the free extended degree-bounded ball corresponding to $\bar{B}_{2}^{8}(v)$ as the one $C^{\prime}$ where we take any non-center degree $\delta(u)$ bigger than 9 and reduce it to $\delta^{\prime}(u)=9$ (for all other vertices,the degrees are unchanged so $\delta^{\prime}(u)=\delta(u))$ ).



Lemma 11.3. Consider the extended degree-bounded cartwheel $\bar{B}_{2}^{8}(v)$ of a vertex v in a triangulation G. Let $\bar{C}^{8}(v)$ be the corresponding extended degree-bounded cartwheel (with degree at most 9). If $\bar{B}_{2}^{8}(v)$ has no local obstructing cycle and no reducible configuration, then v has the same final charge in $\bar{C}^{8}(v)$ as in $\bar{B}_{2}^{8}(v)$ and $\bar{C}^{8}(v)$ has no reducible confiquration.



Proof. The proof is a straightforward combination of Lemma 11.1 and 11.2. We assume that $\bar{B}_{2}^{8}(v)$ has no local obstructing cycle or reducible configuration. Then by Lemma 11.1 we get an isomorphic free extended degree bounded cartwheel C. Since C is isomorphic to $\bar{B}_{2}^{8}(v)$ ,it has the same final charge for v and it has no centered reducible configurations. Both of these properties are preserved when we reduce degrees above 9 to 9 as in Lemma 11.2.□

With Lemma 11.3, it is clear that if we want to show for all extended degree-bounded balls $\bar{B}_{2}^{8}(v)$ satisfying certain degree conditions (not distinguishing between degrees above 9) where v gets a certain final charge (at least 0) that $\bar{B}_{2}^{8}(v)$ contains an obstructing cycle or a centered reducible configuration from D, then it suffices to prove that all free extended degree-bounded cartwheels $\bar{C}^{8}(v)$ with noncenter degrees at most 9 satisfying the same degree constraints and getting the same final charge have no reducible configuration from D. We can skip vertices of degree 3 and 4 since they are themselves reducible in D so all non-center vertices have degrees between 5 and 9. Moreover, to prove Lemma 8.1,we only need to consider centers with degrees between 7 and 12. For brevity, we shall refer to these as free cartwheels with limited deqrees.



Note that there are only finitely many free cartwheels with limited degrees, but still there arefar too many for a computer to consider. For example, if the center has degree 11 and degrees in the first neighborhood are 8, we have 44 vertices in the second neighborhood, each of which having 5 degrees to chose from, leaving us.$5^{44}>2^{100}$ options which is way too many for any computer today.

### 11.2 Enumerating bad cartwheels with tail ranges 

A bad cartwheel is a free cartwheel with limited degrees that has no centered reducible configuration in D and where the final center charge is non-negative. Any counterexample to Lemma 8.1 would correspond to a bad cartwheel. Other bad cartwheels are important to the proof of Lemma 8.3, and we would like the computer to enumerate all bad cartwheels11



Again, we have an issue with the numbers being to large. To handle this, we will use degree ranges.The ranges will only be used for vertices w in the second neighborhood of the center v, and we only use degree ranges of the form [d, 9] for some $d\in\{5,6,7,8\}$ Wecall themtail ranqes. Thesecanbe represented as confi gurations $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ with degree ranges. We refer to them as free cartwheels with limited degrees and tail ranges, noting that every $(Z_{C},\delta_{C})\in(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ is a free cartwheel with fixed limited degrees.



The output of our enumeration will not be individual bad cartwheels, but a set of free cartwheels with limited degrees and tail ranges that is guaranteed to include all bad cartwheels. If, for example,none of these have a center degree below 9, then the first case of Lemma 8.1 follows.

Our algorithm iteratively refines cartwheels with tail ranges, considering different fixings of the degrees within the ranges. In general, we want to refine as little as possible to avoid generating too many combinations. What drives the refinements is the need to identify reducible configurations or determine which discharging rules could apply. We will prune, removing configurations that cannot contain bad cartwheels if either we conclude that the final charge must be negative or if they are blocked by reducible configurations in D.



We note here that what is special about only using tail ranges is that when we want to check if $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ is blocked by D, then by Lemma 10.2, we can replace each tail range by a single degree 9,and then all degrees are fixed when we look for reducible configurations. While this keeps the complexity down, we also note that a non-center vertex of degree 9 is not in any reducible configuration, so we cannot have too many of them.



#### 11.2.1 Charges along an edge and a bound on the final charge 

Suppose we have discharging rule $R=((Z,\delta^{-},\delta^{+}),e,r)$ and free cartwheel with limited degrees and tail ranges $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ with a specified dart $e_{C}$ . Considering all the fixed degree versions $(Z_{C},\delta_{C})$ ∈$(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ ), we will want to know if R never applies, sometimes applies, or always applies to ec.

We say that a rule R always applies to a dart $e_{C}$ in $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ if there exists a homomorphism $\phi^{*}$ from Z to $Z_{C}$ satisfying $\phi^{*}(e)=e_{C}$ and for every v in $Z$ ,

$$[\delta^{-}(v),\delta^{+}(v)]\supseteq[\delta_{C}^{-}(\phi^{*}(v)),\delta_{C}^{+}(\phi^{*}(v))]$$

holds. This means that R applies to $e_{C}$ for every $(Z_{C},\delta_{C})\in(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ 1. We say that a rule R sometimes applies to a dart ec in $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$  if there exists a homomorphism $\phi^{*}$ from Z to $Z_{C}$ satisfying $\phi^{*}(e)=e_{C}$ and for every v in Z,

$$[\delta^{-}(v),\delta^{+}(v)]\cap[\delta_{C}^{-}(\phi^{*}(v)),\delta_{C}^{+}(\phi^{*}(v))]\neq\varnothing $$

holds. This means that R applies to $e_{C}$ for some $(Z_{C},\delta_{C})\in(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ . Using the above definitions,we also say that a rule R never applies to a dart $e_{C}$ in $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ if R does not sometimes apply to a dart $e_{C}$ . This means that R does not apply to eC for any $(\overset{\smile}{Z_{C}},\overset{\smile}{\delta_{C})}\in(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ ). The pseudocode for checking a rule R always/never applies to a specified dart in a given pseudo configuration is presented in Algorithms A.9.1 and A.9.2, respectively.



Pruning by an upper bound of the final charge. As an application of the above definitions, we explain how to calculate the upper bound of the final charge for all $(Z_{C},\delta_{C})\in(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ , given a free cartwheel with limited degrees and tail ranges $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ ). Let v be the center of $Z_{C}$ and $v_{1},\ldots,v_{d}$ be the neighbors of the center.



For each $1\leqslant j\leqslant d$ , we calculate the upper bound of the amount of charge sent from the neighbor $v_{j}$ to the center v by taking the maximum of $r^{*}$ for all combined rules $((\bar{Z^{*},\delta^{*-}},\delta^{*+}),e^{*},r^{*})\in\bar{\mathcal{R}}^{*-\mathcal{D}}$ that sometimes apply to $v_{j}v$ in $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ 1.We denote this value by $r_{j}$ . Note that we do not use all combined rules $\mathcal{R}^{*}$ in Lemma 7.2 but use only those in $\mathcal{R}^{*-\mathcal{D}}$ in Lemma 7.1 because we only consider free cartwheels with limited degrees and tail ranges that contain no centered reducible configuration from D. The pseudocode corresponding to the algorithm is presented in Algorithm A.9.4.

For each $1\leqslant j\leqslant d,$ , we also calculate the lower bound of the amount of charge sent from the center v to the neighbor $v_{j}$ by taking the sum of r for all rules $((Z,\delta^{-},\delta^{+}),e,r)\in\mathcal{R}$ .that always apply to vv.We denote this value by $s_{j}$ .The pseudocode corresponding to the algorithm is presented in Algorithm A.9.3.



Then, combining the initial charge $10\cdot(6-d)$ ,, we calculate $\textstyle10\cdot(6-d)+\sum_{1\leqslant j\leqslant d}r_{j}-\sum_{1\leqslant j\leqslant d}s_{j}$ :as an upper bound of the final charge. During the process of enumerating bad cartwheels, we can cut the current free cartwheel with limited degrees and tail ranges $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ if this value is negative. The following lemma shows that this pruning method is valid.



Lemma 11.4. Let $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ be a free cartwheel with limited degrees and tail ranges. Let $(Z_{C},\delta_{C})\in$ $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ |be a free cartwheel with limited deqrees that contains no centered reducible confiqurations in D. Then, the final charge of the center v in $(Z_{C},\delta_{C})$ is at most $\textstyle10\cdot(6-d)+\sum_{1\leqslant j\leqslant d}r_{j}-\sum_{1\leqslant j\leqslant d}s_{j}$ calculated as above.



Proof. For $i\quad<\quad j\quad\leqslant\quad d$ ,let $\mathcal{R}_{j}$ be the set of rules applied to $v_{j}v$ in $(Z_{C},\delta_{C})$ J. Let $R_{j}^{*}\quad=\quad$ $(Z_{j}^{*},\delta_{j}^{*-},\delta_{j}^{*+},e_{j}^{*},r_{j}^{*})\in\mathcal{R}^{*}$ be the combined rule of $\mathcal{R}_{j}$ . Then, some $(Z_{j}^{*},\delta_{j}^{*})\in(Z_{j}^{*},\delta_{j}^{*-},\delta_{j}^{*+})$ has a homomorphic image into $(Z_{C},\delta_{C})$ with $e_{j}^{*}$ mapping to vjv. Since $(Z_{C},\breve{}\delta_{C})$ contains no centered reducible configuration in D, the same holds for $(Z_{j}^{*},\delta_{j}^{*})$ with center $h e a d(e_{j}^{*})$ 1. Thus,$R_{j}^{*}\in\mathcal{R}^{*-\mathcal{D}}$ holds and $R_{j}^{*}$ sometimes applies to $v_{j}v$ in $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ ,SO $r_{j}\geqslant r_{j}^{*}$ . Since the set of rules applied to c $v v_{j}$ is a superset of the rules always applied to vvj in $(Z_{C},\delta_{C}^{-},\delta_{C}^{+}),$ ,sj is the lower bound of the amount of charge sent from v to $v_{j}$ in C. Then, the claim holds.□

#### 11.2.2 Enumerating degrees of neighbors 

We describe the procedure to enumerate free cartwheels with limited degrees with tail ranges that include all bad cartwheels. First, we iterate through the possible degrees of center v. Specifically, we choose $d\in\{7,8,9,10,11\}$ ·and set $\delta_{C}^{-}(v)=d$ and $\delta_{C}^{+}(v)=d$ , Second, we enumerate all possible assignments of degree for neighbors of v. Since there are five choices 5, 6, 7,8, or 9 for each neighbor, there are $\bar{5}^{d}$ possible combinations in total. However, we only consider the assignments unique up to rotation, reducing the number of combinations12. We will use $v_{1},\ldots,v_{d}$ to denote neighbors of v. Fixing the degrees of to denote neighbors of v. Fixing the degrees of $v_{i}$ determines the shape of C, as described in Section 11. Recall that we only add second neighbors of v,that are also adjacent to $v_{i}$ satisfying $\delta_{C}^{-}(v_{i})=\delta_{C}^{+}(v_{i})<9$ . However, the degrees of the second neighbors of v remain undetermined. Thus, we assign the range [5,9] to $[\delta_{C}^{-}(u),\delta_{C}^{+}(u)]$ for all second neighbors u of v. The resulting free cartwheel with limited degrees and tail ranges $(\overset{\smile}{Z}_{C},\delta_{C}^{-},\delta_{C}^{+})$ represents the set of all free cartwheels with limited degrees $(Z_{C},\delta_{C})\in(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ ). The pseudocode corresponding to the algorithm is presented in Algorithm A.9.5.



Here, we apply the pruning method by an upper bound of the final charge, described in the previous section. This pruning method has a significant impact, especially when the center degree d is higher $(\mathrm{e.g.,}\;d=9,10,11)$ . One typical example of this pruning is the proof of Lemma 7.3. For a vertex of degree at least 12, we only have to consider the degree of neighbors of v to find a positively charged vertex. Since all degrees are 5, we can find a reducible configuration in D. We also cut $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ if it is blocked by D because being blocked implies that every $(Z_{C},\delta_{C})\in(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ contains some centered reducible configuration from D. The pseudocode corresponding to the algorithm, including pruning, is presented in Algorithm A.9.7.



#### 11.2.3 Fixing rules applied from neighbors to the center 

In the subsequent steps, we describe the operation for one fixed $(Z_{C_{0}},\delta_{C_{0}}^{-},\delta_{C_{0}}^{+})$ generated in the previous section because we can handle each in completely parallel. Let $\mathcal{C}_{0}$ be a singleton set of $(Z_{C_{0}},\delta_{C_{0}}^{-},\delta_{C_{0}}^{+})$ . In the following, we generate sets of free cartwheels with limited degrees and tail ranges $\mathcal{C}_{i}$ for $i=1,\ldots,d$ in this order. Note that $\mathcal{C}_{d}$ is an intermediate set; the final output of the algorithm will be derived from $\mathcal{C}_{d}$ in a subsequent step.



For the initial $(Z_{C_{0}},\delta_{C_{0}}^{-},\delta_{C_{0}}^{+})\in\mathcal{C}_{0}$ , we do not know which rules apply to $v_{i}v$ for any neighbor $v_{i}$ When constructing $\mathcal{C}_{i}$ from $\mathcal{C}_{i-1}$ , we will branch by deciding the exact set of rules $\mathcal{R}_{i}$ that apply to $v_{i}v$ The set $\mathcal{R}_{i}$ applies to a cartwheel $(Z_{C_{0}},\delta_{C_{0}})\in(Z_{C_{0}},\delta_{C_{0}}^{-},\delta_{C_{0}}^{+})$ if and only if one of the free combinations $R_{i}^{*}$ of $\mathcal{R}_{i}$ applies to $(Z_{C_{0}},\delta_{C_{0}})$ . However, if R is blocked by D, then so is $(Z_{C_{0}},\delta_{C_{0}})$ 1. Therefore, we only have to consider free combinations $R_{i}^{*}\in\mathcal{R}^{*-\tilde{\mathcal{D}}}$ obtained in Lemma 10.3.

The procedure for constructing $\mathcal{C}_{i}$ from $\mathcal{C}_{i-1}$ is as follows. For each $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})\in\mathcal{C}_{i-1}$ and for each $R_{i}^{*}=\big(\big(Z_{R}^{*},\delta_{R}^{*-},\delta_{R}^{*+}\big),e_{R}^{*},r_{R}^{*}\big)\in\mathcal{R}^{*-\mathcal{D}}$ , we make the branching so that $\mathcal{R}_{i}$ is the set of rules associated 

with $R_{i}^{*}$ unless $R_{i}^{*}$ never applies to viv. Let $\phi^{*}$ be the homomorphism from $Z^{*}$ to $Z_{C}$ with $\phi^{*}(e_{R}^{*})=v_{i}v$ We create a copy $\left[\left(Z_{C^{\prime}},\delta_{C^{\prime}}^{-},\delta_{C^{\prime}}^{+}\right)\right.\left.\mathrm{o f}\left(Z_{C},\delta_{C}^{-},\delta_{C}^{+}\right)\right.$ . For every vertex $v_{R}\in Z_{R}^{*}$ , we assign $[\delta_{C^{\prime}}^{-}(v_{C}),\delta_{C^{\prime}}^{\tilde{+}^{*}}(v_{C})]=$ $[\delta_{C}^{-}(v_{C}),\delta_{C}^{+}(v_{C})]\overset{\cdot}{\cap}[\delta_{R}^{*-}(v_{R}),\overset{\smile}{\delta_{R}^{*+}}(v_{R})]$ , where $v_{C}=\phi^{*}(v_{R})$ . If some vertices in $(Z_{C^{\prime}},\delta_{C^{\prime}}^{-},\delta_{C^{\prime}}^{+})$ have degreeranges except for the tail range, we refine them to fixed degrees and enumerate all combinations. Here,we say these pseudo-configurations are obtained from $(Z_{C^{\prime}},\delta_{C^{\prime}}^{-},\delta_{C^{\prime}}^{+})$ by enumeratinq concrete deqrees except for tail ranges. We will also apply this operation later. Finally, the pseudocode for enumerating concrete degrees, excluding tail ranges, and for calculating degree intersections according to a combined rule is presented in Algorithms A.9.10 and A.9.9, respectively.



Pruning. We apply three pruning methods when adding $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ to $\mathcal{C}_{i}$ for $i=1,\ldots,d$ 

Recall that if $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})\in\mathcal{C}_{i}$ ,then for every.$j\leqslant i$ , we have decided the exact set $\mathcal{R}_{i}$ of rules applying to $v_{j}v$ .Weconstructed $(\widetilde{Z_{C}},\delta_{C}^{-},\delta_{C}^{+})$ so that every rule in $\mathcal{R}_{j}$ applies to every $(Z_{C},\delta_{C}^{})\in(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ but the restriction implies that we can ignore any such $(Z_{C},\delta_{C})$ if a rule from $\mathcal{R}\backslash\mathcal{R}_{j}$ applies to $v_{j}v$ 

This has two implications. One is that we have decided the exact discharge $r_{j}^{*}$ over $v_{j}v$ . The other more interesting one is for pruning; namely, that we can cut $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ if there exists a rule in $\mathcal{R}\backslash\mathcal{R}_{j}$ i that always applies to $v_{j}v$ . The pseudocode for this pruning is presented in Algorithm A.9.12.

We also apply a similar pruning method for an upper bound of the final charge in Section 11.2.1.The first implication above fixes the discharge $r_{j}^{*}$ over $v_{j}v$ for $j\leqslant i,$ so this tightens the calculation of an upper bound on the final charge to 10 .$\textstyle\cdot\:(6-d\mathring{)}+\sum_{1\leqslant j\leqslant i}^{}r_{j}^{*}+\sum_{i<j\leqslant d}r_{j}-\sum_{1\leqslant j\leqslant d}s_{j}$ , where again $r_{j}$ ,is the sum of dischargings from rules that sometimes apply to $v_{j}v$ while s is the sum of dischargings from rules that always apply to vv. If this value is less than 0, we cut $(\mathring{Z_{C}},\delta_{C}^{-},\delta_{C}^{+})$ 1. The pseudocode for calculating this value is presented in Algorithm A.9.13. Corresponding to Lemma 11.4, we have the following lemma stating the validity of this pruning.



Lemma 11.5. Let $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ $\mathcal{R}_{j}$ and $r_{j}^{*}(1\leqslant j\leqslant i)$ be defined as above. Let $(Z_{C},\delta_{C})\in(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ be a free cartwheel with limited degrees such that the set of rules applying to $v_{j}v$ equals $\mathcal{R}_{j}$ for $1\leqslant j\leqslant i$ and contains no centered reducible configurations in D. Then, the final charge of the center v in $(Z_{C},\delta_{C})$ is at most $\textstyle10\cdot(6-d)+\sum_{1\leqslant j\leqslant i}r_{j}^{*}+\sum_{i<j\leqslant d}r_{j}-\sum_{1\leqslant j\leqslant d}s_{j}$ calculated as above.

Finally, we cut $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ |if it is blocked by D. The pseudocode for all pruning methods and constructing $\mathcal{C}_{d}$ is presented in Algorithms A.9.11 and A.9.8, respectively. We note that the same code can be used for the initial pruning corresponding to the special case where $i=0$ . In the following, we apply these pruning methods at each branch.



#### 11.2.4 Refinement 

Up to this point, we have determined the set of rules applied to $v_{i}v$ for every neighbor $v_{i}$ to obtain $\mathcal{C}_{d}$ The free cartwheels with limited degrees and tail ranges in $\mathcal{C}_{d}$ may have second neighbors whose degrees have not been determined yet (i.e., their degree-ranges remain a tail range [d, 9] for some d). We construct the final output C of the algorithm from $\mathcal{C}_{d}$ by selectively refining some of these degrees, but not all of them.



We first outline the overall flow of the algorithm to construct the final set C from $\mathcal{C}_{d}$ . Initially, we add every free cartwheel with limited degree and tail ranges in $\mathcal{C}_{d}$ bi into a queue. While the queue is not empty, we pop one free cartwheel with limited degrees and tail ranges $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ from the queue.Then, we iterate over all pairs of a rule $R\in\mathcal{R}$  and a neighbor $v_{i}$ . For each pair $(R,v_{i})$ , we determine whetherto refine $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ |into two sets of pseudo-configurations $\mathcal{C}_{\mathsf{a l w a y s}}\mathrm{:}$ where the rule R always applies to $v v_{i}$ ,and $\mathcal{C}_{\mathsf{n e v e r}}$ : where the rule R never applies to $v v_{i}$ . If we determine not to refine for a given pair, we proceed to the next pair. Otherwise, we perform the refinement, and apply the three previously described pruning methods to the free cartwheels with limited degrees and tail ranges in $\mathcal{C}_{\mathsf{a l w a y s}}$ ;and $\mathcal{C}_{\mathsf{n e v e r}}$ We push the surviving free cartwheels with limited degrees and tail ranges to the queue. If $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ is not refined for any pair, we add it to the final set C. We repeat until the queue becomes empty. The pseudocode corresponding to the overall algorithm for constructing C from $\mathcal{C}_{d}$ is presented in Algorithm A.9.14.



It remains to describe the criteria for refinement and the refinement procedure itself. The fundamental idea is that if R always applies, then it is sure to decrease the final charge at v, increasing the chance that we conclude that the final charge is negative. However, for the cases where R never applies, we 

also want an advantage; namely, a vertex in the second neighborhood with fixed degree below 9; for this increases the chance that a cartwheel is blocked by a reducible configuration (reducible configurations can not use non-center vertices with degree 9). To ensure we get this advantage when R never applies,we will use only R that "dominantly" applies, as defined below.



Let $R=((Z_{R},\delta_{R}^{-},\delta_{R}^{+}),e_{R},r_{R})\in\mathcal{R}$ . be a rule and $v_{i}$ be a neighbor. We check whether R always applies to vvi in $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ 1. If so, no refinement is performed. Next, we check whether R sometimes applies to vvi. If so, we consider the homomorphism φ from $(Z_{R},\delta_{R}^{-},\delta_{R}^{+})$ to $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ satisfying $\phi(e_{R})=v v_{i}$ ;. We say that R dominantly applies if every vertex $u_{R}$ in $Z_{R}$ with $\delta^{+}(u_{R})\stackrel{\sim}{<}\infty$ is mapped to a vertex u with $\delta_{C}^{+}(u)<9$ by φ. It is only if R dominantly applies that we perform the refinement. The pseudocode for checking whether a rule applies dominantly and for determining whether a refinement occurs is presented in Algorithms A.9.15 and A.9.16, respectively. Note that every $(Z_{R},\delta_{R})\in(Z_{R},\delta_{R}^{-},\delta_{R}^{+})$ has a diameter of at most 4, so a homomorphism φ here is injective by Lemma 9.2 since a free cartwheel with limited degrees and tail ranges has no obstructing cycle.



We now explain the refinement procedure. Let φ be the homomorphism from above. For a vertex uR in $Z_{R}$ ,let $u=\phi(u_{R})$ .Let $U_{R}$ be the set of vertices $u_{R}$ in $Z_{R}$ such that $\delta_{C}^{+}(u)=9$ and $\delta_{C}^{-}(u)<\delta_{R}^{-}(u_{R})$ Furthermore, let $U=\phi(U_{R})$ 



We now show for every vertex $u_{R}\in Z_{R}\backslash U_{R}$ and $u=\phi(u_{R})$ , the inclusion $[\delta_{C}^{-}(u),\delta_{C}^{+}(u)]\subseteq$ $[\delta_{R}^{-}(u_{R}),\delta_{R}^{+}(u_{R})]$ holds. For every vertex u  U with $\delta_{C}^{+}(u)<9$ , u has a fixed degree $\delta_{C}^{-}(\stackrel{\circ}{u})=\delta_{C}^{\mathring{+}}(u)<9$ because the only degree-ranges we have are tail ranges. Since R sometimes applies, the inclusion holds.For the remaining vertices u $U,\delta_{C}^{+}(u)=9$ trivially holds. Since $u\notin U,\;\delta_{R}^{-}(u_{R})\leqslant\delta_{C}^{-}(u)$ holds. Since R dominantly applies,$\delta_{R}^{+}(u_{R})=\infty$ holds. This implies that $\delta_{C}^{+}(u)\leqslant\delta_{R}^{+}(\widetilde{u_{R})}$ 1. The inclusion thus holds for every $u_{R}\in Z_{R}\backslash U_{R}$ and $u=\phi(u_{R})$ 



We can also show that every $u_{R}\in U_{R}$ and $u=\phi(u_{R})$ satisfies $\delta_{C}^{+}(u)\leqslant\delta_{R}^{+}(u_{R})$ . This is because $\delta_{R}^{+}(u_{R})=\infty$ holds since $\delta_{C}^{+}(u)=9$ and R dominantly applies.



To ensure that R always applies, we create a copy $(Z_{C^{\prime}},\delta_{C^{\prime}}^{-},\delta_{C^{\prime}}^{+})$ |of $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ and assign $\delta_{C^{\prime}}^{-}(u)=$ $\delta_{R}^{-}(u_{R})$ for every vertex $u_{R}\in U_{R}$ and $u=\phi(u_{R})$ 1. Now R always applies to $\widetilde{(Z_{C^{\prime}},\delta_{C^{\prime}}^{-},\delta_{C^{\prime}}^{+})}$ , and we can finally set $\mathcal{C}_{\mathsf{a l w a y s}}=\{(Z_{C^{\prime}},\delta_{C^{\prime}}^{-},\delta_{C^{\prime}}^{+})\}$ 



We note that $(Z_{C^{\prime}},\delta_{C^{\prime}}^{-},\widehat{\delta}_{C^{\prime}}^{+})$ is exactly the set of cartwheels from $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ for which R applies to vvi. Conversely, this means that R never applies to any $(Z_{C},\delta_{C}^{-},\dot{\delta_{C}^{+}})\backslash(\widetilde{Z_{C^{\prime}}},\widetilde{\delta_{C^{\prime}}^{-}},\delta_{C^{\prime}}^{+})$ To cover this complement set with cartwheels of limited degrees and tail ranges, we do as follows. For each $u\in U$ we create a copy $(Z_{C}^{u},\delta_{C}^{u-},\delta_{C}^{u+})$ of $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ ,and assign $\delta_{C}^{u+}(u)=\delta_{R}^{-}(u_{R})-1$ , which as desired is strictly less than 9. For each such copy, we generate the set of pseudo-configurations obtained from $(Z_{C}^{u},\delta_{C}^{u-},\delta_{C}^{u+})$ by enumerating concrete degrees except for tail ranges. We define $\mathcal{C}_{\mathsf{n e v e r}}$ . as the union of them. The pseudocode for the refinement process, obtaining $\mathcal{C}_{\mathsf{a l w a y s}}$ ;,and obtaining $\mathcal{C}_{\mathsf{n e v e r}}$ is presented in Algorithms A.9.17, A.9.18, and A.9.19, respectively.



To see that this algorithm terminates, note that if a free cartwheel with limited degrees and tail ranges is refined into $\mathcal{C}_{\mathsf{a l w a y s}}$ and $\mathcal{C}_{\mathsf{n e v e r}}$ by a pair $(R,v_{i})$ , no resulting free cartwheel with limited degrees and tail ranges in $\mathcal{C}_{\mathsf{a l w a y s}}$ ;or $\mathcal{C}_{\mathsf{n e v e r}}$ will be refined by the same pair again. This is because the application of R to $v v_{i}$ is definitely resolved (i.e., it either always applies or never applies) for all free cartwheels with limited degrees and tail ranges in $\mathcal{C}_{\mathsf{a l w a y s}}$ and $\mathcal{C}_{\mathsf{n e v e r}}$ . Thus, the refinement process occurs at most |R| · d times for a single free cartwheel with limited degrees and tail ranges in $\mathcal{C}_{d}$ . Therefore, the queue eventually becomes empty, ensuring that the algorithm terminates.



From the initial singleton set $\mathcal{C}_{0}$ , we obtain the final output set C. The pseudocode for constructing C is presented in Algorithm A.9.21. Let $\mathcal{C}_{\mathsf{a}||}$ be the union of all such output sets C obtained from every possible initial set $\mathcal{C}_{0}=\{(Z_{C_{0}},\delta_{C_{0}}^{-},\delta_{C_{0}}^{+})\}$ . Note that the initial sets are enumerated by all combinations of the center degree d and degrees of its neighbors, as described in Section 11.2.2. The pseudocode for constructing $\mathcal{C}_{\mathsf{a}||}$ is presented in Algorithm A.9.20.



Note that some free cartwheel with limited degrees $C\:\in\:(Z_{C},\delta_{C}^{-},\delta_{C}^{+})\:\in\:\mathcal{C}_{\mathsf{a l l}}$ may contain centered reducible configurations from D.



Lemma 11.6. Let C be a bad free cartwheel with limited degrees such that the center deqree d is in {7,8,9,10,11}. Then, the final resulting set c $\mathcal{C}_{a l l}$ contains some free cartwheel with limited deqrees and tail ranges $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ where $C\in(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ ). Moreover, if some $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})\in\mathcal{C}_{\mathsf{a}l l}$ , then some free cartwheel with limited degrees $C\in(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ is bad.



Proof. Let $(Z_{C},\delta_{C})$ bea free cartwheel with limited degrees such that the center degree d is in $\{7,8,9,10,11\}$ ,it contains no centered reducible configuration from D and, the final charge of the center 

v in $(Z_{C},\delta_{C})$ is at least 0, and let $v_{1},\ldots,v_{d}$ be neighbors of v. In the initial step of the algorithm, we enumerated all combinations of the degrees of the center and its neighbors, so we have the corresponding degrees of $(Z_{C},\delta_{C})$ 



First, we prove the correctness of the algorithm without pruning. Subsequently, we will show that the three pruning methods are valid.



Let $\mathcal{R}_{i}$ be the set of rules applied to viv in $(Z_{C},\delta_{C})$ J. Let $R_{i}^{*}=(Z_{i}^{*},\delta_{i}^{*-},\delta_{i}^{*+},e_{i}^{*},r_{i}^{*})$ be one free combination of $\mathcal{R}_{i}$ such that some $(Z_{i}^{*},\delta_{i}^{*})\in(Z_{i}^{*},\delta_{i}^{*-},\delta_{i}^{*+})$ has a homomorphism into $(Z_{C},\delta_{C})$ with $e_{i}^{*}$ mapping to $v_{i}v$ . Since $(Z_{C},\delta_{C})$ contains no centered reducible configuration from D, the same holds for $(Z_{i}^{*},\delta_{i}^{*})$ with center $\mathit{h e a d}(e_{i}^{*})$ 



It implies that D does not block $(Z_{i}^{*},\delta_{i}^{*-},\delta_{i}^{*+})$ . Then,$R_{i}^{*}$ belongs to $\mathcal{R}^{*-\mathcal{D}}$ obtained in Lemma 10.3.For each $i=1,\ldots,d,$ ,we branch by deciding the exact set of rules that apply to $v_{i}v.$ ,and update the degree-ranges by one free combination of them in $\mathcal{R}^{*-\mathcal{D}}$ '. As a result, we obtain $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})\in\mathcal{C}_{d}$ such that $(Z_{C},\delta_{C})\in(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ 



When we generate the final set C from $\mathcal{C}_{d}$ , we only refine the degree-ranges of some vertices. It does not change the set of free cartwheels with limited degrees represented before and after the refinement.Thus,$(Z_{C},\delta_{C}^{-},\delta_{C}^{+})\in\mathcal{C}$ such that $(Z_{C},\delta_{C})\in(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ 



We will show that three pruning methods are valid (i.e., these methods do not remove $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ such that $(Z_{C},\delta_{C})\in(Z_{C},\delta_{C}^{-},\delta_{C}^{+}).)$ . Since Lemmas 11.4, 11.5 hold, and the final charge of v in $(\vec{Z_{C}},\vec{\delta_{C}})$ is at least 0, the pruning by an upper bound of the final charge is valid. Since $(Z_{C},\delta_{C})$ contains no centered reducible configuration from D, the pruning about blocking by D is also valid. The pruning method, when rule $R\in\mathcal{R}\backslash\mathcal{R}_{j}$ always applies, is also valid since $\mathcal{R}_{j}$ is the exact set of rules applying to 

$v_{j}v$ 



Finally, we show that some free cartwheel with limited degrees $(Z_{C},\delta_{C}){\in}(Z_{C},\delta_{C}^{-},\delta_{C}^{+}){\in}\mathcal{C}$ is bad.Let $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})\in\mathcal{C}$ . For  every  u in $Z_{C}$ has a fixed degree or a tail range. We construct $(Z_{C},\delta_{C})$ by setting $\delta_{C}\mathring{(}u)=9$ if $\delta_{C}^{+}(u)=9$ , and $\delta_{C}(u)=\delta_{C}^{-}(u)$ otherwise. By the pruning by blocking,$(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ contains no centered reducible configuration from D. Then, the same holds for $(Z_{C},\delta_{C})$ 1. Let $\widehat{(Z_{i}^{*},\delta_{i}^{*-},\delta_{i}^{*+},e_{i}^{*},r_{i}^{*})}\in\mathcal{R}^{*-\mathcal{D}}$ be a free combination of $\mathcal{R}_{i}$ for $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ 1. By combining the pruning about an upper bound of the final charge,$10\cdot(6-\delta(v))+\textstyle\sum_{i=1}^{d}r_{i}^{*}-\sum_{i=1}^{d}s_{i}\geqslant0$ , where $s_{i}$ is the sum of charges for all rules $R\in\mathcal{R}$  always apply to vvi in $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ 1. In every free cartwheel with limited degree in $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ 1, the amount of charge $v_{i}$ sent to v is at least $r_{i}^{*}$ . All we have to prove is that the sum of charges for all rules $R\in\mathcal{R}$ . applied to $v v_{i}$ equals $s_{i}$ also in $(Z_{C},\delta_{C})$ 

Let $R=\left(Z_{R},\delta_{R}^{-},\delta_{R}^{+},e_{R},r_{R}\right)\in\mathcal{R}$ .be a rule that sometimes applies but not always applies to $v v_{i}$ in $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ for some neighbor v. Showing that R does not apply to vvi in $(Z_{C},\delta_{C})$ leads to the above claim. Since $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ is in C, the refinement for all pairs of a rule in R and a neighbor $v_{i}$ does not occur anymore. This implies that R does not dominantly apply to vvi. Then, there is a vertex uR with $\delta_{R}^{+}(u_{R})<\infty$ that is mapped to a vertex u with $\delta_{C}^{+}(u)=9$ by the homomorphism from $Z_{R}$ to $Z_{C}$ with eR mapping to vvi. As we said before, if $\delta_{R}^{+}(u_{R})^{\circ}<\infty$ ,then $\delta_{R}^{+}(u_{R})<9$ holds. Then,$\delta_{C}(u)=9$ by defintion of $\delta_{C}$ , so R does not apply to $v v_{i}$ in $(Z_{C},\delta_{C})$ 1.□

For each free cartwheel with limited degrees and tail ranges C in the final output $\mathcal{C}_{\mathsf{a}||}$ , we calculate the upper bound of the final charge of v by Lemma 11.5. We checked that all of them are 0, not positive.Moreover, we checked that the center degree d of each C in $\mathcal{C}_{\mathsf{a}||}$ is 7 or 8. Moreover, we checked that the center of C in $\mathcal{C}_{\mathsf{a}||}$ is adjacent to at least one vertex of degree more than 6. These checks are verified by computer in Algorithm A.9.21, described as Lemma A.3. This completes the proof of Lemma 8.1.

### 11.3 Free combinations of free cartwheels 

In this section, we describe the algorithms used to prove Lemma 8.3, 8.5, and 8.6. In these lemmas, we want to combine cartwheels in order to find reducible configurations. We only need to consider cartwheels that do not already have reducible configurations, so our starting point is the set $\mathcal{C}=\mathcal{C}_{\mathsf{a l l}}$ of cartwheels that survived from the last section. Note that the number of free cartwheels in $\mathcal{C}_{\mathsf{a}||}$ is 728 for center degree 8, and 9366 for center degree 7.



In the previous section, we considered degrees up to 9, but in this section, we only consider vertices of degree up to 8. In particular, this means that we can eliminate from C any configuration $(Z,\delta^{-},\delta^{+})$ )which for some vertex $v\in Z$ has fixed degree $\delta^{-}(v)=\delta^{+}(v)=9$ . The only ranges we have for cartwheels in C are tail ranges [d, 9]. We could reduce those to $[d,8]$ , but this would not be a good idea unlss $d=8$ 

The point is that to see if $(Z,\delta^{-},\delta^{+})$ is blocked by the reducible configurations in D, by Lemma 10.2.we can reduce a tail range to the single value 9 while we have to do all possible combinations over all other degree ranges. The role of a tail range is simply to say that a vertex cannot be used in any of the reducible configurations. After this pruning, the vertices in configurations C have either fixed degrees at most 8 or tail ranges. The pseudocode corresponding to this process is presented in Algorithm A.10.1.

For combining cartwheels, we shall use a general routine that takes a configuration $(Z,\delta^{-},\delta^{+})$ with a specified dart e and look for all possible free combinations with a cartwheel $(\overset{\cdot}{Z^{\prime}},\delta^{\prime-},\delta^{\dot{\prime+}})\in\mathcal{C}$ identifying e with some dart $e^{\prime}$ incident with the center of $(Z^{\prime},\delta^{\prime-},\delta^{\prime+})$ 1. We eliminate all free combinations blocked by a reducible configuration from D, returning only those combinations that are not blocked. The pseudo-code for this is found in A.10.2.



A vertex of degree 8. We shall now describe the algorithmic check needed to prove prove Lemma 8.3.



Consider every cartwheel $(Z,\delta^{-},\delta^{+})$ ∈ C with center v of degree 8. If v has a neighbor of dgree 8, then for all such degree-8 neighbors $v^{\prime}$ ,we consider all the above mentioned free combinations with cartwheels from C, identifying $v,v^{\prime}$ with a dart to the center.



A computer check found that all combinations were blocked, and from this, we want to conclude that Lemma 8.3 (i) is true. However, Lemma 8.3 (i) is about cartwheels in G, not free cartwheels.

In more detail, for Lemma 8.3 (i), we consider the situation in G where all vertices in $B_{3}(v)$ have degree at most 8 and $v^{\prime}$ is a degree-8 neighbor of v, v and $v^{\prime}$ have final charge 0. With $B=B_{2}(v)\cup B_{2}(v^{\prime})$ the lemma claims that B has an obstructing cycle or a reducible configuration in D. Suppose for a contradiction that B has no obstructing cycle or reducible configuration in D. Then, by Lemma 11.1,$\bar{B}_{2}^{8}(v)=B_{2}(v)$ is isomorphic to a free cartwheel $(Z,\delta)$ with center v. The free cartwheel inherits from $B_{2}(v)$ that v has charge 0 and no reducible configuration in D, so $(Z,\delta)\in(Z,\delta^{-},\delta^{+})\in\mathcal{C}$ . Likewise, w get a $(Z^{\prime},\delta^{\prime})\in(Z^{\prime},\delta^{\prime-},\delta^{\prime+})\in\mathcal{C}$ isomorphic to $B_{2}(v^{\prime})$ . By Lemma 9.8, this implies that we from the free combination $(Z^{*},\delta^{*})$ of (Z, δ) and $(Z^{\prime},\delta^{\prime})$ get a homomorphism into B. But since the free combinations were blocked by D, we know that there is a reducible configuration from D with a homomorphism into $(Z^{*},\delta^{*})$ Iand hence further on into B where we know it is embedded because B has no obstructing cycles.This completes the formal proof of Lemma 8.3 (i) based on the computer verified check in Algorithm A.10.5 that the free combinations were all blocked by reducible configurations in D. In the rest of this section, we will just assume this understanding of the relation between the cartwheels in G and our free cartwheels from C.



The proof of Lemma 8.3 (ii) is very similar. Here, v has no neighbor of degree 8 and only one neighbor,$v^{\prime},$ of degree 7. In this case, again we look at all free combinations with cartwheels in C identifying vv′ with a dart to the center, checking that they are all blocked. We checked this with a computer in Algorithm A.10.6, completing the proof of Lemma 8.3 (ii).

Finally, we have the case of Lemma 8.3 (iii). Here v has no neighbors of degree 8 and at least two neighbors of degree 7. We consider any two such neighbors $v^{\prime}$ and $v^{\prime\prime}$ minimizing the successor distance from $v^{\prime}v$ to $v^{\prime\prime}v$ around v. In this case, we want to look at all free combinations with $(Z^{\prime},\delta^{\prime-},\delta^{\prime+}),(Z^{\prime\prime},\delta^{\prime\prime-},\delta^{\prime\prime+})\in\mathcal{C}$ ,identifying $v v^{\prime}$ with a center dart in $Z^{\prime}$ and $v v^{\prime\prime}$ with a center dart in $Z^{\prime\prime}$ . However, recall from Lemma 9.9 that we can take the free combinations, one at a time. For efficiency,it is better to first do the free combinations $(Z^{*},\delta^{*-},\delta^{*+})$ of $(Z,\delta^{-},\delta^{+})$ with $(Z^{\prime},\delta^{\prime-},\delta^{\prime+})$ ,removing those blocked by D, and then only combine the survivors with $(Z^{\prime\prime},\delta^{\prime\prime-},\delta^{\prime\prime+})$ ). In the full combinations,we again remove everyone that is blocked by D. This routine for combining cartwheels from C twice is presented in Algorithm A.10.3. A computer check in Algorithm A.10.7 guarantees that the remaining configurations all contain the exceptional configuration X from Figure 12 with v in the center. This completes the proof of Lemma 8.3 (iii).



Maximum degree 7. We shall now show the algorithmic check needed to prove Lemma 8.5 and 8.6.In this section, we consider only degrees up to 7. In particular, all center degrees are 7. Specifically, we eliminate from C any configuration $(Z,\delta^{-},\delta^{+})$ that has some vertex v in Z with fixed dgree $\delta^{-}(v)=$ $\delta^{+}(v)=8$ . The only degree-ranges we have for cartwheels in C are tail ranges [d, 9]. Similarly to the case with degree 8, we reduce the degree-range [d, 9] to [d, 7] only if $d=7$ 

For the proof of Lemma 8.5, v has two consecutive neighbors v′, v" of degree 7. Note that v,$v^{\prime}$ and $v^{\prime\prime}$ form $T_{7^{3}}$ .Let $(Z^{\prime},\delta^{'-},\delta^{'+})$ and $(Z^{\prime\prime},\delta^{^{\prime\prime}-},\delta^{^{\prime\prime}+})$ be cartwheels in C respectively. Then, we want to look at 

all free combinationswith $(Z^{\prime},\delta^{\prime-},\delta^{\prime+}),(Z^{\prime\prime},\delta^{\prime\prime-},\delta^{\prime\prime+})\in\mathcal{C}$ , identifying vv′ with a center dart in $Z^{\prime}$ and $v v^{\prime\prime}$ with a center dart in Z". For efficiency, we take the free combinations, one at a time, similarly to the proof of Lemma 8.3 (iii). We verified that all combinations are blocked by D by executing Algorithm A.10.9 on a computer. This completes the proof of Lemma 8.5.



We now delete all the cartwheels that contain $T_{7^{3}}$ from C, that is, we remove $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})\in\mathcal{C}$ if there is a triangle v1v2v3 with $\delta_{C}^{-}(v_{i})=\delta_{C}^{+}(v_{i})=7$ for all $i=1,2,3$ 



To prove Lemma 8.6, we consider an arbitrary cartwheel $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ from the reduced set C.

For the proof of Lemma 8.6 (i), v has exactly one neighbor v′ of degree 7. In this case, we look at free combinations with all cartwheels $(Z^{\prime},\delta^{\prime-},\delta^{\prime+})$ from C,identifying $v v^{\prime}$ with a center dart in $Z^{\prime}$ . We remove all combinations that are blocked by $\mathcal{D}\cup\{T_{7^{3}}\}$ by executing Algorithm A.10.11, and check that none remain. This completes the proof of Lemma 8.6 (i).



For the proof of Lemma 8.6 (ii), v has at least two neighbors of degree 7. We consider any two such neighbors $v^{\prime}$ and $v^{\prime\prime}$ . We want to look at all free combinations with $(Z^{\prime},\delta^{\prime-},\delta^{\prime+}),(Z^{\prime\prime},\delta^{\prime\prime-},\delta^{\prime\prime+})\in\mathcal{C}$ ,identifying $v v^{\prime}$ with a center dart in $Z^{\prime}$ and $v v^{\prime\prime}$ with a center dart in $Z^{\prime\prime}$ . As in the proof of Lemma 8.3 (ii), we do the combinations, one at a time, each time removing the combination if it is blocked by $\mathcal{D}\cup\{T_{7^{3}}\}$ . This is done by executing Algorithm A.10.12 on a computer. This completes the proof of Lemma 8.6 (ii).



This was the last lemma for which a computer check was needed, so this completes the proof of Theorem 6.7, our main technical result on reducible configurations.



## 12 Recursing deterministically with D-reducible configurations 

We will now show that we can derandomize the simple randomized algorithm from Section 3.1. Recall the situation. We have a linear number of non-touching D-reducible configurations. Using induction, we have 4-colored all vertices outside these reducible configurations.



We will now start doing Kempe changes on the colored vertices. If the ring R of a non-colored configuration Z gets a 0-extendible coloring,then we extend this 4-coloring of R to Z, and then Z is no longer among the non-colored configurations (strictly speaking, it is $(Z,d_{G})$ that is the reducible configuration).



In general, if the coloring of a ring is i-extendible, then we may have to do i improving Kempe changes to make it 0-extendible. We know from Lemma 3.2 that all colorings of the rings of our reducible configurations are 25-extendible.



In Section 3.1, we proved that O(log n) random Kempe changes sufficed to get all reducible configurations colored with high probability.



We will derandomize the construction using the method of conditional expectations. The main step is to show that we can deterministically find a Kempe change that improves the level of coloring for a constant fraction of the rings. The key is to prove the following lemma:

Lemma 12.1. Let $Z_{1},,\ldots,Z_{r}$ . be some (not all) non-colored reducible configurations in G. The coloring of their rings $R_{1},\ldots,R_{r}$ . are not yet 0-extendible.



We can then, deterministically in linear time, find and execute a Kempe change that is improving for at least a fraction $\begin{array}{r}{p=\frac{1}{3\cdot2^{18}}}\end{array}$ of the rings, and also tell which rings got improved.

Proof. We assume that for every one of our reducible configurations $D\in{\mathcal{D}}$ (c.f. Lemma 3.2), we store the Kempe level of each coloring of its ring. This is a huge constant amount of information, but we need it to determine if a given Kempe change will improve.



For each of the three color combinations, that is, for $i\in\{1,2,3\}$ ,we use the color pairs {0,i} and $\{1,2,3\}\backslash\{i\}$ ,and we identify all the bi-colored Kempe chains. Each vertex now knows which Kempe chain it belongs to.



We now consider the perspective of a given ring $R_{i}$ . Its coloring is only affected by the swap or no-swap of the Kempe chains intersecting it, and there are at most $\left|R_{i}\right|\leqslant18$ such Kempe chains. We now consider all combinations of swap and no-swap for each intersecting Kempe chain. We know which vertices are involved, hence the effect on the coloring, so we can check if a Kempe change following a given combination of intersecting swap/no-swap is improving.



We repeat this for all three color combinations, and we know that for each ring there is at least one color combination and a combination of intersecting swap/no-swap combinations that leads to improvement, and we pick just one such combination for each ring $R_{i}$ 



For the next Kempe change, if we picked both the color combination and the swap/no-swap for each Kempe chain uniformly at random, then the probability that the change was improving for $R_{i}$ would be at least $1/(3\cdot2^{|R_{i}|})\geqslant\stackrel{\sim}{p}=1/(3\cdot2^{18})$ , and hence we would expect a fraction p of all rings to get improved.We can get an improvement for at least a fraction p of the rings using the method of conditional expectation as described below.



At the beginning, all our rings are "live". For each of them, we know the color pair combination for the improving Kempe change, and we pick the color pair that works for most of the rings. Only the rings that get their color combination stay alive; the rest will "die". We know that at least 1/3 stay alive.

We are now going to go through each Kempe chain using the selected color pairs and decide whether to swap the colors. A ring $R_{i}$ only stays live as long as all decided swaps were as it wanted them. If the number of undecided Kempe chains intersecting $R_{i}$ is $u_{i}$ , and if all remaining choices were made at random, then the probability that $R_{i}$ would survive till the end is $2^{-u_{i}}$ . Thus, conditioned on decisions made, the expected number of survivors is 



$$\sum_{R_{i}{\mathrm{~i s~s t i l l~l i v e}}}2^{-u_{i}},{\mathrm{~w h e r e~}}u_{i}{\mathrm{~i s~t h e~n u m b e r~o f~u n d e c i d e d~c h a i n s~i n t e r s e c t i n g~}}R_{i}.$$

We can now pick any undecided Kempe chain X. We know that one of the two choices — swap or no-swap — will not decrease the expectation, and we can determine which one it is by considering only the live rings that intersect X. Because the active reducible configurations are non-touching, their rings are strictly vertex-disjoint. Therefore, each vertex in the graph belongs to at most one active ring.By maintaining a simple global array mapping each vertex to its host ring (or null), iterating over the vertices of X allows us to identify all intersecting rings in strictly $\mathcal{O}(|X|)$ time. Thus,the decision for X is done in time $O(|X|)$ ), and since the Kempe chains are disjoint, we conclude that the total time is linear.



Since the conditional expectation is non-decreasing as we make our choices, and since we end up with all Kempe chains decided, we conclude that the final set of live rings is at least as big as the original expectation.□

We will now use the above lemma to decide on 25 Kempe changes. We say a ring $R_{i}$ is active if all previous Kempe changes have been improving, and it is not yet 0-extendible. We apply Lemma 12.1 to all active rings. We know that a fraction p gets an improving move. For the rings $R_{i}$ whose coloring become 0-extendible, we extend the coloring to $Z_{i}$ . The active rings that got an improving move but are still not 0-extendible remain active. We repeatedly apply Lemma 12.1 to the active rings, finding a new Kempe change that improves by a factor of p for the remaining active rings. After 25 repetitions, we know that there are no active rings left, and that at least a fraction $p^{25}$ of the original rings have been extended. Conversely, this means that the number of empty rings has been reduced by at least a factor 

$1-p^{25}$ 



We now restart with all the empty rings, all of which are 25-extendible. If we started with r reducible configurations, then after at most log $i_{1/(1-p^{25})}r=O(\log r)=O(\log n)$ rounds of 25 Kempe changes, we know that no empty rings remain, hence that we have colored the whole original configuration G.

The recursive step, reducing the problem size by a constant factor, is thus completed in O(n log n)time. This sufices for our O(n log n) time 4-coloring algorithm.



## 13 Recursing with non-crossing obstructing cycles 

We now assume that we are in the case of Theorem 3.3 where we get a linear number of non-crossing obstructing cycles. The obstructing cycles are chordless, and every obstructing cycle has a public edge,but the rest is private, and the private parts of different obstructing cycles do not touch. The obstructing cycles will play a role similar to that of 0-extendible reducible configurations.

It is now convenient to view our triangulation G as embedded in the plane. To do so, take an arbitrary triangle and make it the outer face. Now, each obstructing cycle has the inside (interior) and outside (exterior).



Any family of non-crossing obstructing cycles with disjoint private parts in a near-triangulation can be represented by a rooted tree structure, whose nodes correspond to the obstructing cycles $R_{1},\ldots,R_{r}$ and whose root $R_{0}$ corresponds to the outer face cycle. In the tree,$R_{j}$ is a descendant of $R_{i}$ if the private part of $R_{j}$ is inside $R_{i}$ . An example is shown in Figure 15.



<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//f749e847-75e8-4494-b4f9-cf469dc16f59/markdown_0/imgs/img_in_image_box_157_264_1022_436.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A17%3A55Z%2F-1%2F%2Fdf1d5b4d859849411f9099c0679e2a9a279eda601772cb182f1d7df209b4a078" alt="Image" width="72%" /></div>


<div style="text-align: center;">Figure 15: A family of obstructing cycles can be represented by a rooted tree structure. The thick edges represent the public parts of the cycles. </div>


We will now find all obstructing cycles that have no other obstructing cycle from our family in their interior. They correspond to the leaves of the mentioned rooted tree. The idea is to recurse on their interiors, and replace the interiors with a constant size near-triangulation. If H was the original neartriangulation with outer face R and its constant-size replacement is T, we want that any coloring of R that extends to a coloring of T can also be extended to H. For an obstructing cycle R of length 3, this is trivial – we let T be just the triangle R. In the algorithm, we first color the interior H of R, including R. Next, we remove the interior and color the rest. This yields a coloring of R. The two colorings of the three vertices in R are equivalent up to a color permutation. Using this permutation, we can combine the exterior coloring with the coloring we found recursively for the interior. For longer obstructing cycles,things get more complicated. For 4-cycles, there will be four possibilities for T, while for the 5-cycle,there are 11 different cases. This is described in the next subsection.



### 13.1 Obstructing 4-cycles and 5-cycles 

It has been known since the work of Franklin [Fra22] that obstructing cycles give a coloring reduction procedure. Robertson, Sanders, Seymour, and Thomas [RSST96] showed how to perform such reductions efficiently. They described things via consistent 3-edge-colorings. Since this is critical for our algorithm,we provide a self-contained description, which also shows how we can use many non-crossing obstructing cycles so that the overall time is still near-linear.



Let us start by observing that a cycle $R\;=\;v_{1}v_{2}v_{3}v_{4}$ of length 4 has four 4-colorings (up to a permutation of colors). Two of them have v1, v3 colored the same, two have v2 and $v_{4}$ colored the same (and the coloring using only two colors appears in both cases), and there is a coloring where all vertices are colored differently.



Lemma 13.1. Consider a 4-colored near-triangulation H with outer facial 4-cycle $R=v_{1}v_{2}v_{3}v_{4}$ By using a single Kempe change in H, we will either:

(i) specify a value of $j\in\{1,2\}$ and produce both 4-colorings of R where $v_{j}$ and $v_{j+2}$ have different colors, or 



(ii) specify a value $j\in\{1,2\}$ and produce both 4-colorings of R where $v_{j}$ and $v_{j+2}$ have the same color The above colorings (together with the specified j) are found in time that is linear in the size of H.

Proof. The first of the two colorings will always be the one we already have (since H is colored). For the second one, we first consider the case where R has all four colors 1,2,3,4, that is,$v_{i}$ has color i for $i=1,2,3,4$ Either H has a Kempe chain containing v1,$v_{3}$ or a Kempe chain containing v2,$v_{4}$ , say the former.13Then the Kempe chain C with colors 2,4 containing the vertx $v_{4}$ does not contain v2.Consequenly, the Kempe change on C results in a coloring of R where $v_{2}$ and $v_{4}$ have the same color.So, we have (i) with $j=1$ 



Consider the second case where R has three distinct colors. We may assume that $v_{i}$ has colorifor $i=1,2,4$ : whereas v3 has color 1. If the Kempe chain with colors 1,3 containing $v_{3}$ does not contain $v_{1}$ ,then the Kempe change on this Kempe chain gives (i) with $j=2$ .So assume that the Kempe chain contains $v_{1}$ . Then the Kempe change with colors 2,4 containing $v_{4}$ will change the color of $v_{4}$ but not v2. So, we have (ii) with $j=1$ 



In the third and final case, v1, v2, v3, v4 have colors 1,2,1,2. Then an appropriate Kempe change will change just one of the colors and give us outcome (i).



We can now describe our recurrence over an obstructing 4-cycle R. As in Lemma 13.1, let H be the interior of R, including R. First, we color H recursively and then perform the Kempe change described in the lemma in time $O(|H|)$ 1. This will generate another coloring of H corresponding to case (i) or (ii).

We now remove the interior of R. If we are in case (i), we add the edge from $v_{j}$ to $v_{j+2}$ . This triangulates the empty face inside R. After this reduction, we color the graph. No matter how this colors R, we know that the coloring is extendable to H using one of the colorings we computed recursively.

If we are in case (ii), we identify $v_{j}$ and $v_{j+2}$ . This creates parallel edges to the other vertices, and we only keep one edge from each parallel pair. After this reduction, we color the rest of the graph.No matter how this colors R, we again know that the coloring can be extended to H using one of the colorings we computed recursively.



Let us now look at 4-colorings of a 5-cycle $R=v_{1}v_{2}v_{3}v_{4}v_{5}$ . Again, we are only interested in how the color classes partition $V(R)$ . Note that there are five colorings that use only three colors. The following result is analogous to Lemma 13.1.



Lemma 13.2. Consider a 4-colored near-triangulation H with the outer facial 5-cycle $R=v_{1}v_{2}v_{3}v_{4}v_{5}$ where precisely three colors appear on R. Using at most six single Kempe changes in H, we will either 

(i) specify a value $j\in\{1,2,3,4,5\}$ · and produce all four 4-colorings of R where v is the only vertex of color 1, say, or 



(ii) specify a value of $j\in\{1,2,3,4,5\}$ and produce all three 4-colorings of R where vj and $v_{j+2}$ (index $j+2$ taken modulo 5) have the same color, or 

(iii) produce all five 3-colorings of R.

The above colorings (together with the specified j) can be found in $O(|H|)$ time.

Proof. Assume without loss of generality that v1, v2, v3, v4, v5 are colored 1,2,3,2,3, respectively. If we can rotate this coloring one step clockwise (that is, we get the coloring 3,1,2,3,2 up to permutation of colors) by one Kempe change, and then again rotate one step and repeat five times, we have case (ii). So,we may assume that the coloring 3,1,2,3,2 (of v1, v2, v3, v4, v5, respectively) cannot be obtained by one Kempe change. So, the Kempe chain with colors 1,2 containing v1, v2 also contains $v_{4}$ . This implies that H has no Kempe chain with colors 3,4 containing v3, v5. So, one Kempe change produces the coloring 1,2,4,2,3.



Consider again the coloring 1,2,3,2,3. If there is a Kempe chain with colors 2,4 containing v2, v4, then a Kempe change changes the colors of $v_{1}$ , v5 without changing the color of v3, that is, we get 3,2,3,2,1.In summary, we now have the colorings 1,2,3,2,3, 1,2,4,2,3, and 3,2,3,2,1. This is case (ii) with $j=2$ So, we may assume that there is no Kempe chain with colors 2,4 containing v2, v4. This implies that one Kempe change with colors 2,4 results in the coloring 1,4,3,2,3. Using this, we consider the Kempe chain with colors 3 and 4, which contains $v_{5}$ . If that does not contain v2, v3, then one Kempe change results in the coloring 1,4,3,2,4, in which case we have (i) with $j=1$ . On the other hand, if there is a Kempe chain with colors 3,4 containing v2, v3, v5,then the Kempe chain with colors 1,2 containing $v_{4}$ can be used to produce the coloring 1,4,3,1,3, in which case we have (ii) with $j=3$ □

Note that the 4-colorings of R in Lemma 13.2(i), respectively (ii), are precisely the 4-colorings of the near-triangulation with R as outer cycle and with the edges $v_{j}v_{j+2},v_{j}v_{j+3}$ being added, respectively $v_{j},v_{j+2}$ being identified, whereas (iii) describes the colorings of R after a vertex of degree 5 has been added.



We can now describe our recurrence over an obstructing 5-cycle R using Lemma 13.2. We have the plane graph H with boundary R. An interesting new aspect is that, before we recurse on H, we have to add a new degree-5 vertex v to H outside R, whose neighbors are the vertices in R. Now we do the 

recursive coloring of H with v attached, so that only three colors will be used on R. Next, we get the colorings of H corresponding to cases (i)−(iii). We now remove the interior of R from the graph, and the case tells us how to replace it before we color the rest of the graph, e.g., in case (iii), we add a new degree-5 vertex v inside R whose neighbors are the vertices in R. Now we color the rest of the graph.and no matter how this colors R, we know how to extend the coloring to H.

### 13.2 The recursive algorithm 

First, recall that we have once and for all, in linear time, marked all edges in obstructing cycles as obstructing, and for the private edges, we have also marked which obstructing cycle they belong to.

We will now describe the recurrence more carefully. To get a proper start to the recursion, we want the original outer triangle to act like an obstructing cycle with a private vertex not touching the private parts of any of the obstructing cycles. To do so, we can sacrifice one of the obstructing cycles we have and use any triangle incident to one of its private vertices.



Generally, for the recursive call, we have some near-triangulation H with some ring R around the outer boundary. This ring corresponds to one of our chordless obstructing cycles.

In H, we do a search to find all outermost obstructing cycles $R_{i}\neq R$ in H.14 Note here that since G is triangulated and R is chordless with non-empty inside, all vertices in R have neighbors inside R, and for any one of the private vertices in R, such a neighbor must be outside all the $R_{i}$ inH.

Excluding the inside of each $R_{i}$ , we get what we refer to as the component of the recursive call. The component C is found in time proportional to its size.



We want to make a recursive coloring of H, but before doing so, we need to make some modifications.If R is longer than 3, we place a vertex outside R whose neighbors are the vertices in R. The resulting H'is a triangulation, and when we 4-color H′, we get a 3-coloring of R (as required for Lemma 13.2).However, the output of our recursive call is not just this 3-coloring. Rather, the output is one of the cases in Lemma 13.1 or 13.2, including a representation of the constantly many colorings mentioned in the case.



Now, for each $R_{i}$ , let $H_{i}=I n t(R_{i})$ . We make a recursive coloring of $H_{i}$ . This tells us one of the cases in Lemma 13.1 or 13.2. As described under the lemmas, depending on the case, we will make some changes across the empty face inside Ri in the component C: in cases (i) we add the specified edges between vertices in $R_{i}$ ,in cases (ii) we identify the specified vertices in $R_{i}$ , and in case (iii) we place the star in the middle of $R_{i}$ . Besides these changes, we also add a star outside R to H. The resulting graph is a modified component C′.



We now color C inductively (we could also say recursively, but we want to distinguish this from the recursive structure separated by our obstructing cycles). Afterwards, we do the Kempe changes specified in Lemma 13.1 or 13.2, producing a case including all the specified colorings of C. There are only constantly many, so we can represent all of them in space proportional to the size of C.

When we are done with our recursion starting from G, our recursion tree will have a component for each recursive call, and the components are connected via our obstructing cycles. For each modified component C,we have the specified colorings. We now construct the final coloring of G in a topdown manner. On top, we have the ring R around our chosen outer boundary triangle, which we color arbitrarily. Now, in the top down process, we have a component C with outer boundary ring R that is colored in a way we know is consistent with one of the colorings of C that we stored, so now we can extend the coloring of R to C using this coloring, which we know has a valid coloring of each $R_{i}$ . Thus,given all the component colorings produced in the recursive call, we can color all of G in linear time.

### 13.3 Runtime analysis 

For our runtime analysis, let c be the number of obstructing cycles, hence the number of recursive calls.We only recurse via obstructing cycles if $c=\Omega(n)$ 



As the recursion is currently described, it makes the problem bigger, not smaller; that is, the total number of vertices in the components that we color inductively may be larger than n.

To be more precise, in a recursive call with ring R in graph H and component R, the ring R is also in the parent call as some ring $R_{i}^{\prime},$ ,so we can view the ring with its up to 5 vertices as a copy. In addition 

when we modify C to $C^{\prime}$ , adding a vertex outside R, we may add a vertex inside each $R_{i}$ . There could be many $R_{i}$ , but we can think of the vertex inside $R_{i}$ as paid for by the recursive call via $R_{i}$ . In total,this means that we get up to 7 extra vertices per inductive call.



We can fix this by not using induction for small components. More precisely, we know that the average modified component size is bounded by $(n+7c)/c=O(1)$ . We say that a modified component is big if it is bigger than $d=100(n+7c)/c=O(1)$ 1. The number b of big components is at most c/10o. The modified components that are not big, we 4-color with the classic quadratic algorithm from [RSST96].Each of them is of constant size, hence colored in constant time, so the total time spent on coloring small modified components is only linear in the size of the graph.



We claim that the total number of vertices in the big modified components is $n-\Omega(c)$ ,which implies that our induction has reduced the number of nodes by a constant factor.

At first, this may seem trivial because we only had to pay at most 7 extra per component, but recall that a component paid one for the vertex that the parent call had to place in its center, and the parent of a small component could be big.



Consider the recursion tree again, and identify all cases where we have a big component C with a ring $R_{i}$ such that the recursion of the graph $H_{i}$ in $R_{i}$ only uses small components. Since $R_{i}$ is obstructing,if $R_{i}$ is of length 5, we know that $H_{i}$ has at least two vertices inside $R_{i}$ , but when we modify C to $C^{\prime}$ in case Lemma 13.2 (iii), we have to place a vertex in $R_{i}$ . The gain is thus at least 1. In all other cases,we do not add any other vertex to $C^{\prime}$ , and we know that we remove at least one vertex from H inside $R_{i}$ . Let x be the number of obstructing cycles in $H_{i}$ ,$R_{i}$ included. If $x=1$ , we just saw that we gain at least 1 when we remove $H_{i}$ $x>1$ ., we will argue that the number of vertices in $H_{i}-R_{i}$ is at least $2x-1$ . We know that the obstructing cycles have a private part with at least one vertex and that the private parts do not touch. Also, since the graph G is a triangulation, we know that the private part has a neighbor on both sides, and it is not part of any other obstructing cycle. We know that the private part of $R_{i}$ has a neighbor inside not part of any obstructing cycle. If we now add obstructing cycles inside $R_{i}$ top-down, we know that each has at least one private vertex, which is new, and which has an inside neighbor that is also new. Thus, for $x>1$ ., we have at least $2x-1$ . vertices in $H_{i}-R_{i}$ . We may still have to pay for placing a vertex in $R_{i}$ when we modify $C^{\prime}$ , but for $x>1$ , the saving is at least $2x-2$ . We conclude that for all $x>1$ ,the savings are at least x. Therefore, if $c_{1}$ is the total number of small components with no big descending component, then we get savings of at least $c_{1}$ from the big components.



Now, for each big component C, we let it pay both for its own ring R, including putting a vertex inside, but we also go to its nearest big ancestor $C^{+}$ ,and let it pay for the ring $R_{i}^{+}$ containing C,including possibly putting a vertex in $R_{i}^{+}$ . The total payment is thus at most 12, adding up to 1b over all big vertices.



For all small components with descending big components, we know that the ring has a private vertex that also has a neighbor inside that is not part of descending components, so if we have c2 of these small components, then we can save at least $2c_{2}$ . We have $c=c_{1}+c_{2}+b.$ , and we save $c_{1}+2c_{2}-12b$ . Since $b\leqslant100b$ 1, we conclude that we save at least $c/2$ , hence at most $n-c/2$ vertices are transferred to the induction, as desired.



The recursive step, reducing the problem size by a constant factor, is thus completed in $O(n)$ time,which is more than sufficient for our O(n log n) time 4-coloring algorithm. This completes the description of the algorithm, hence the proof of Theorem 1.1.



## 14 Future work 

The only bottleneck that prevents us from 4-coloring in linear time is the implementation of the $O(\log n)$ Kempe changes that we do to extend the recursive 4-coloring to the reducible configurations. Each Kempe change involves the whole graph and takes linear time.



Nevertheless, in future work, we expect to show that all O(log n) Kempe changes can be identified and implemented in $O(n)$ time. The idea is to spend $O(n)$ time to preprocess the graph so that we can identify and simulate each Kempe change in $O(n/\log n)$ time. This allows us to implement all O(log n)Kempe changes in $O(n)$ total time,implying that we can 4-color in linear time.

Creating such a representation for fast simulation of Kempe changes is a challenge of data structures.This is a very different type of research than the new understanding of 4-coloring developed in this paper,

leading to a combinatorial algorithm 4-coloring any planar graph of order n in O(n log n) time.

## Acknowledgment 

Gemini wanted us to write "The authors gratefully acknowledge the use of advanced large language reasoning models (including Google Gemini and DeepThink) which assisted in the static analysis, semantic auditing, and logical cross-checking of the formal pseudocodes and C++ implementation. All mathematical proofs, algorithmic designs, and final conclusions remain the sole intellectual creation and responsibility of the authors." It was only a few elementary mistakes that were caught by Gemini, but it feels good to know that the proof and the relation to the C++ programs have had this extra layer of verification which is particularly good at catching typical human mistakes.

## References 

[AH77]K. Appel and W. Haken. Every planar map is four colorable. I. Discharging. Illinois J.Math., 21(3):429–490, 1977.
[AH89]Kenneth Appel and Wolfgang Haken. Every planar map is four colorable, volume 98 of Contemporary Mathematics. American Mathematical Society, Providence, RI, 1989. With the collaboration of J. Koch.
[AHK77]K. Appel, W. Haken, and J. Koch. Every planar map is four colorable. II. Reducibility Illinois J. Math., 21(3):491–567, 1977.
[AS78]Frank Allaire and Edward Reinier Swart. A systematic approach to the determination of reducible configurations in the four-color conjecture. J. Combin. Theory Ser. B, 25(3):339362, 1978.
[Bir13]George D. Birkhoff. The reducibility of maps. Amer. J. Math., 35(2):115–128, 1913.[Bur09]William Burnside. Theory of groups of finite order. Messenger of Mathematics, 23:112, 190.[BW95]Michael Barr and Charles Wells. Category theory for computing science (2. ed.). Prentice Hall international series in computer science. Prentice Hall, 1995.[CM19]Shiri Chechik and Doron Mukhtar. Optimal distributed coloring algorithms for planar graphs in the LOCAL model. In Timothy M. Chan, editor, Proceedings of the Thirtieth Annual ACM-SIAM Symposium on Discrete Algorithms, SODA 2019, San Diego, California, USA,
January 6-9, 2019, pages 787–804. SIAM, 2019.
[CNS81]Norishige Chiba, Takao Nishizeki, and Nobuji Saito. A linear 5-coloring algorithm of planar graphs. Journal of Algorithms, 2(4):317–327, 1981.
[Die18]Reinhard Diestel. Graph Theory, volume 173 of Graduate Texts in Mathematics. Springer,
Berlin, fifth edition, 2018.
[Dvo25]Zdenek Dvorák. Graph Minors, Theory and Applications. Springer Monographs in Mathematics. Springer Cham, 2025.
[Fra22]Philip Franklin. The Four Color Problem. Amer. J. Math., 44(3):225–236, 1922.[Fro87]Georg Frobenius. Ueber die congruenz nach einem aus zwei endlichen gruppen gebildeten doppelmodul. Crelle's Journal, 101:273–299, 1887.
[Gon08]Georges Gonthier. Formal proof—The Four-Color Theorem. Notices Amer. Math. Soc.,
55(11):1382—1393, 2008.
[Hea90]John P. Heawood. Map-colour theorem. Quarterly Journal of Pure and Applied Mathematics,
24:332–338, 1890.


[Hee69]Heinrich Heesch. Untersuchungen zum Vierfarbenproblem, volume 810/a/b of Hochschulskriptum. Bibliographisches Institut, Mannheim-Vienna-Zürich, 1969.[HT74]John E. Hopcroft and Robert Endre Tarjan. Efficient planarity testing. J. ACM, 21(4):549–568, 1974.
[Kem79]Alfred B. Kempe. On the geographical problem of the four colours. Amer. J. Math., 2(3):193–
220, 1879.
[KKM+21] Ken-ichi Kawarabayashi, Pavel Klavik, Bojan Mohar, Roman Nedela, and Peter Zeman.
Isomorphisms of maps on the sphere. In Polytopes and discrete geometry, volume 764 of Contemp. Math., pages 125–147. Amer. Math. Soc., Providence, RI, 2021.[Kle79]Felix Klein. Ueber die Auflosung gewisser Gleichungen vom siebenten und achten Grade.
Math. Ann., 15(2):251–282, 1879.
[KMNZ25] Ken-ichi Kawarabayashi, Bojan Mohar, Roman Nedela, and Peter Zeman. Automorphisms and isomorphisms of maps in linear time. ACM Trans. Algorithms, 21(1):Art. 6, 32, 2025.[Mad97]Isabel Maddison. Note on the history of the map-coloring problem. Bull. Amer. Math. Soc.,
3:257, 1897.
[MT01]Bojan Mohar and Carsten Thomassen. Graphs on Surfaces. Johns Hopkins Studies in the Mathematical Sciences. Johns Hopkins University Press, Baltimore, MD, 2001.[Ree97]Bruce Reed. Tree width and tangles: A new connectivity measure and some applications.
Surveys in combinatorics, 241:87–162, 1997.
[RSST96]Neil Robertson, Daniel P. Sanders, Paul Seymour, and Robin Thomas. Efficiently fourcoloring planar graphs. In Proceedings of the Twenty-eighth Annual ACM Symposium on the Theory of Computing (Philadelphia, PA, 1996), pages 571–575. ACM, New York, 1996.[RSST97]Neil Robertson, Daniel Sanders, Paul Seymour, and Robin Thomas. The four-colour theorem.
J. Combin. Theory Ser. B, 70(1):2–44, 1997.
[Ste10]John P. Steinberger. An unavoidable set of D-reducible configurations. Trans. Amer. Math.
Soc., 362(12):6633–6661, 2010.
[Tai80]Peter Guthrie Tait. Note on a theorem in geometry of position. Trans. Roy. Soc. Edinburgh,
29:657–660, 1880.
[Tut73]William T. Tutte. What is a map? In New directions in the theory of graphs (Proc. Third Ann Arbor Conf., Univ. Michigan, Ann Arbor, Mich., 1971), pages 309–325. Academic Press,
New York-London, 1973.


## AAppendix:Pseudocodes 

Our proof relies heavily on computer checks. We have already presented an algorithmic description of these checks. In this section, we present pseudo-code implementations of these algorithms along with pointers to C++-code implementing the pseudo-code. The pseudo-code here serves as the connection between the algorithm and the C++code. It is a precise description of the algorithm's actions, without the reasoning about why and how it is correct. To verify the overall correctness, the reader should first understand the correctness of the algorithms in the body of the paper, next verify that the pseudo-code implements the algorithms, then verify that the C++-code implements pseudo-code, and finally run it on their own trusted computer.



### A.1 Reducibility of configurations 

The program corresponding to the pseudocode in this section is presented in this GitHub repository https://github.com/edge-coloring/reducibility_checker.



In the following pseudocodes, the four colors we use to color a graph are in {0,1,2,3}.

We first present the CheckDReducibility algorithm, which takes a configuration as input and returns whether it is D-reducible. The definition of D-reducibility is equivalent to that used in the original 4-coloring theorem proof, and the algorithm follows previous work.



In this algorithm, we use two subroutines, AllRingColorings and AllKempeChains, explained later.

Algorithm A.1.1 CheckDReducibility((Z, δ))

Input: A configuration (Z, δ)

Output: TRUE if the configuration is D-reducible, FALSE if it is not 
1: Z ← the free completion of Z 

2: R←the ring of Z 

3: C ← AllRingColorings(Z, R)

4: isReducible ← False 

5: repeat 

6:for all φ  C do 

7:for all colorPair ∈ {{0,1}, {0, 2}, {0,3}} do 
8:Rφ,colorPair a cycle created from R by contracting the edges connecting vertices colored in 
colors c1, c2, where c1, c2 ∈ colorPair or c1, c2  colorPair 
9:allKempeIsFeasible ← True 

10:for all P ∈ AllKempeChains(Rφ,colorPair) do 
11:changeExists← False 

12:for all P′i ⊆ P do 

13:ψ(r) := flip(φ(r)) if r ∈ Rc ∈ V (Rφ,colorPair) such that R′ ∈ P ′, φ(r) otherwise 
14:if ψ(r) ∈ C then 

15:changeExists ← True 

16:end if 

17:end for 

18:if changeExists is False then 

19:allKempeIsFeasible ← False 

20:end if 

21:end for 

22:if allKempeIsFeasible then 

23:C←C ∪ φ

24:break 

25:end if 

26:end for 

27:end for 

28: until No more updates are made to C 

29: if C is the set of all (proper) 4-colorings then return True 
30: end if 

31: return False 

The AllRingColorings algorithm receives a free completion $\hat{Z}$ and its ring R as input and returns the set of all 4-colorings of R such that it can be properly extended to Z.



Algorithm A.1.2 AllRingColorings(Z, R)

Input: A free completion Z of some configuration and its ring R 
Output: The set of all 4-colorings of R such that Z as a whole can be 4-colored 
1:C←

2: C ← an empty map 

3: n← the number of vertices in Z 

4: v1, . . · , vn ← an arbitrary ordering of the vertices in Z 
5: procedure DFS(i)

6:if i > n then 

7:φ ← the restriction of C to V (R)> Extract the ring coloring from the coloring of Z 
8:C ← C ∪ {φ}

9:end if 

10:for all c ∈ {0, 1, 2,3} do 

11:isColorProper ← True 

12:for all  such that 0 ≤j < i and vi, v are adjacent in Z do 
13:if C[j] = c thn 

14:isColorProper ← False 

15:break 

16:end if 

17:end for 

18:if isColorProper is True then 

19:C[i] ← c 

20:DFS(i + 1)

21:end if 

22:end for 

23: end procedure 

24: return C 

The following algorithm generates a list of all planar Kempe chains. The matching parentheses generated in Line 2 are strings that can be constructed recursively by concatenating two matching parentheses or by adding the characters "(" and ""to each side of a matching parenthesis string,starting with an empty string.



Algorithm A.1.3 AllPlanarKempeChains(C)

Input: A cycle C of even length n.

Output: A set P of partitions of V(C) resembling the connections via planar Kempe chains 
1: n ← |C|

2: for all S: matching parentheses of length n do 
3:T ← an empty stack 

4:L ← an empty list 

5:Add 0 to top of T 

6:c←1

7:for all i = 1, . . , n do 

8:if Si ='('then 

9:Add c to top of T 

10:Append c to L 

11:c←c+ 1

12:end if 

13:if Si = ')'then 

14:Append uppermost value of T to L 

15:Pop uppermost value from T.

16:end if 

17:end for 

18:P ← P ∪ {L}

19: end for 

### A.2Homomorphism 

The program corresponding to the pseudocode in the following sections is presented in this GitHub repository https://github.com/near-linear-4ct/computer-checks. Each pseudocode is linked to the corresponding function in our C++program.



The following routine, homomorphism, finds a homomorphism $\phi^{*}$ from Z to Z* that maps eto $e^{*}$ and satisfies a specified degree constraint for all mapped pairs of vertices $(v,\phi^{*}(v))$ . If no degree constraint is imposed, it returns a standard homomorphism between pseudo-triangulations. One of the common constraints we use is that the intersection of the degree ranges to be non-empty (i.e.,$\left[\delta^{-}(v),\delta^{+}(v)\right]\cap\left[\delta^{*-}(\phi^{*}(v)),\delta^{*+}(\phi^{*}(v))\right]\neq\varnothing)$ , or the degree range $[\delta^{*-}(\phi^{*}(v)),\delta^{*+}(\phi^{*}(v))]$ includes the other degree range $[\delta^{-}(v),\delta^{+}(v)]$ . We specify these constraints using the boolean functions gintersection and ginclude, respectively. Standard applications of this routine include verifying homomorphic images of reducible configurations and determining whether a rule applies to a specific dart. For references, see Algorithms A.6.8, A.9.1, A.9.2 and A.9.15.



Note that V(Z) and D(Z) denote the sets of vertices and darts of Z,respectively, when Zis a pseudo-triangulation. We use a queue data structure. The queue supports the following operations.

•push(x): Pushes x into the queue.

•pop(): Removes and returns the oldest element from the queue.

empty(): Returns true if the queue is empty, and false otherwise.

We adopt the dot notation for these operations for data structures (e.g., T.root(x) for a unionfind instance T, Q.push(x) for a queue instance Q). For this data structure, we use std::queue in our C++program.



Algorithm A.2.1 homomorphism((Z, δ−, δ+), e, (Z, δ*−, δ*+), e, g)

Input: A pseudo configuration (Z, δ−, δ+) with a dart e and a pseudo configuration (Z*, δ*−, δ*+) with 
a dart e*, a function g that takes two degree-ranges and returns the boolean flag.
Output: The homomorphism φ* from Zto Z* mapping eto e* if it exists and further satisfies 
g(δ−(v), δ+(v), δ−(v), δ*+(v)) = true for all vertices v ∈ Z with v* = φ(v). It returns null if 
no such homomorphism exists.

1: φ* ← a map from V(Z)∪ D(Z) to V(Z*)∪ D(Z*)∪{⊥}, initially φ*(x) = ⊥for all x ∈ V(Z)∪ D(Z).
2: Q←an empty queue 

3: Q.push((e, e*))

4: while not Q.empty()do 

5:(f,f*)←Q.pop()

6:if φ*(f) ≠ ⊥ then 

7:if φ*(f ) ≠ f* then 

8:return null 

9:end if 

10:continue 

11:end if 

12:φ*(f ) ← f*

13:h ← head(f)

14:h* ←head(f*)

15:if φ*(h) (6= ⊥ and φ*(h) (c h* th 

16:return null 

17:end if 

18:φ*(h) ←h*

19:if g(δ−(h), δ+(h), δ*−(h), δ*+(h)) = false then 
20:return null > A degree constraint is not satisfied.
21:end if 

22:Q. push(rev(f), rev(f *))

23:if succ(f) (c nil and succ(f*) = nil then 

24:return null >a homomorphism from Z to Z* does not exist.
25:else if succ(f) (= nil and succ(f*) = nil then 
26:Q.push(succ(f ), succ(f*))

27:end if 

28:if pred(f) ≠ nil and pred(f*) = nil then 

29:return null >a homomorphism from Z to Z* does not exist.
30:else if pred(f) (= nil and pred(f *) 6= nil then 
31:Q.push(pred(f), pred(f *))

32:end if 

33: end while 

34: return ∅*

### A.3The free homomorphism from a pseudo-triangulation respecting identification requests  

We present the pseudocode for computing the free homomorphism of a pseudo-triangulation respecting identification requests. Although we have already described this algorithm in Section 9.3.1, we provide the pseudocode for clarity 



We employ a union-find data structure, implemented as a forest of rooted trees. We denote by uf(S)the union-find structure defined over a set S, where initially each element of S is a root. This data structure supports the following operations.



•root(x): Returns the root of the tree containing x.

 unite(x, y): Unites the two trees containing x and y by setting the parent of root(x) to root(y)

same(x, y): Returns true if the same tree contains both x and y, and false otherwise.

Algorithm A.3.1 freeHomomorphismTriangulation(Z, {(ei, fi)}k=1)

Input: A pseudo-triangulation Z, a set of pairs of darts {(ei, fi)}k=1 in D(Z).

Output: A pseudo-triangulation Z*, and a homomorphism φ*: V(Z) ∪ D(Z) → V(Z*) ∪ D(Z*) re
specting the identification requests {(ei, fi)}k=1.

1: uf_V ←uf(V(Z))

2: uf_D ← uf(D(Z))

3: Q← an empty queue 

4: for all i = 1, . . . , k do 

5:Q. push((ei, fi))

6: end for 

7: while not Q.empty() do 

8:(e, f ) ← Q.pop()

9:if uf_D.same(e, f) then 

10:continue 

11:end if 

12:if not uf_V.same(head(e), head(f)) then 

13:uf _V.unite(head(e), head(f ))

14:end if 

15:e* ←uf_D.root(e)

16:f* ←uf D.root(f )

17:uf D.unite(e*,f*)> Now,f* becomes the root representative.
18:Q.push(rev(e*), rev(f*))

19:if succ(e) = nil and succ(f*) = nil th 

20:Q.push(succ(e*), succ(f*))

21:end if 

22:if pred(e*) = nil and pred(f*) = nil then 

23:Q.push(pred(e), pred(f *))

24:end if 

25:if succ(e*) = nil and succ(f*) = nil thn 

26:succ(f*) ← succ(e*)

27:end if 

28:if pred(e*) = nil and pred(f*) = nil then 

29:pred(f*) ← pred(e*)

30:end if 

31: end while 

32: V* ← the set of v ∈ V(Z) with uf_V.root(v) = v 
33: D* ← the set of d ∈ D(Z) with uf _D.root(d) = d 
34: for all d ∈ D* do 

35:head(d) ← uf_V.root(head(d))

36:rev(d) ← uf _D.root(rev(d))

37:succ(d) ← nil if succ(d) = nil otherwise, uf _D.root(succ(d))

38:pred(d) ← nil if pred(d) = nil otherwise, uf _D.root(pred(d))

39: end for 

40: φ* : V(Z)∪ D(Z) → V*  D is a map defined φ(x) = uf_V.root(x) if x ∈ V(D), and uf D.root(x)
otherwise.

41: return Z* defined by (V*, D*) and φ*

### A.4 The free homomorphism from a pseudo-configuration respecting identification requests  

In the following, we present the pseudocode for computing the free homomorphism of a pseudoconfiguration in Algorithm A.4.3. Here, we focus on the case where vertices are assigned degree ranges, as this includes the case where vertices have single concrete degrees. Specifically, for a pseudo-configuration with single concrete degrees (Z, δ), calling the function with input (Z, δ, δ) yields the result for (Z, δ).

The algorithm requires several subroutines. First, we introduce the subroutine dartIdentification that identifies the darts of the underlying pseudo-triangulation obtained by forgetting the degree function from the input pseudo-configuration. Next, it maps the degrees, calculating the intersection of the degree ranges for each set of identified vertices. This procedure returns null if it attempts to identify vertices whose degree ranges are disjoint (a degree-mismatch error), or the resulting pseudo-configuration has a loop (a loop error).



Algorithm A.4.1 dartIdentification((Z, δ−, δ+)), {(ei, fi)}k=1)

Input: A pseudo-configuration (Z, δ−, δ+), a set of pairs of darts {(ei, i)}k=1 in D(Z).
Output: A pseudo-configuration (Z, δ*−, δ*+), a map φ*: V(Z) ∪ D(Z) →V(Z) ∪ D(Z) obtaind 
from  byidentifyingallpairsof darts{(ei,fi)}1or nullif theidentificationcausesa loop,
degree-mismatch error.

1: Z*, φ* ← FREEHOMOMORPHISMTRIANGULATION(Z, {(ei, fi)}k=1)

2: if Z* has a loop (i.e., a dart d with head(d) = head(rev(d))) exists. then 
3:return null > a loop error 
4: end if 

5: δ*−, δ*+: V(Z*) →N∪{∞}, initially defined by δ*−(v) =1, δ*+(v) = ∞ for allv ∈ V(Z*).
6: for all v ∈ V(Z) do 

7:v* ← φ(v)

8:if [δ−(v), δ*+(v)] ∼ [δ−(v), δ+(v)] =∅then > Two ranges are disjoint.
9:return null  a degree-mismatch error 
10:end if 

11:[δ*−(v*), δ*+(v)] = [δ−(v), δ*+(v)] ∼ [δ−(v), δ+(v)]> Calculate the intersection.
12: end for 

13: return ((Z*,δ*−-, δ*+), φ*)

We can optimize the dartIdentification subroutine by using a modified version of Algorithm A.3.1.Specifically, each time we identify two vertices in Line 13 of Algorithm A.3.1, we verify that the intersection of the degree-ranges associated with these vertices is non-empty. To achieve this effi ciently, the root representative of each set in uf_V maintains the intersection of the degree-ranges for all vertices in its tree. Consequently, at the end of the execution, the degree-ranges of the root representatives correspond exactly to the resulting degree-ranges δ*− and δ*+ calculated in dartIdentification subroutine. This modified procedure is presented in Algorithm A.4.2. The optimized dartIdentification subroutine calls this modified algorithm, checks for the existence of any loops, and then directly returns the resulting homomorphic image along with its degree-ranges. However, we do not implement this since the unoptimized algorithm is fast enough.



Algorithm A.4.2 freHomomorphismTriangulationWithDegreeIntersection((Z, δ−, δ+), {(ei, fi)}k=1)
1: The algorithm in Line 1-11 in Algorithm A.3.1
2: if not uf _V.same(head(e), head(f)) then 

3:
4:h←uf_V.root(head(f ))

5:uf_V.unite(h, h)> Now, h becomes the representative root.
6:if [δ−(h), δ+(h)] ∼ [δ−(h), δ+(h)] = ∅ then > Two ranges are disjoint.
7:return null  a degree-mismatch error 
8:end if 

9:[δ−(h), δ+(h)] ← [δ−(h), δ+(h)] ∼ [δ−(h), δ+(h)]> Calculate the intersection.
10: end if 

11: The algorithm in Line 15-44 in Algorithm A.3.1
12: δ*−(v) ← δ−(v) and δ*+(v) ← δ+(v) for every v ∈ V *

13: return (Z*, δ*−,δ*+)and φ*.

Algorithm A.4.3 is the main routine that creates the free homomorphism respecting identification requests, described in Section 9.3.2 and Section 9.4. We first identify the given pairs of darts using 

Algorithm A.4.1. Then, if the identifi cation is successful, we proceed to resolve potential deqree-issues by calling the resolveDegreeIssues subroutine. For a pseudo-configuration with single concrete degrees,we require that $d_{Z}(v)\;<\;\delta(v)$ for any boundary vertex, and $d_{Z}(v)\;=\;\delta(v)$ for any inner vertex v.Generalizing this into degree ranges, a vertex is said to have degree-issues if it violates the following condition.



$d_{Z}(v)<\delta^{-}(v)$ if v is a boundary vertex and 

• dZ(v) = δ−(v) = δ+(v) if v is an inner vertex.

Algorithm A.4.3 freeHomomorphismConfiguration((Z, δ−, δ+), {(ei, fi)}k=1)

Input: A pseudo-configuration (Z, δ−,δ+),asetof pairsof darts{(ei,fi)}k=1inD(Z).
Output:Asetofapairof psudoconfigurations(δ−,δ)andahomomorphismφ:V()
D(Z) →V(Z) ∪ D(Z) respecting the identification{(ei, fi)}k=1.

1: A ←DARTIDENTIFICATION((Z, δ−, δ+), {(ei, fi)}k=1)

2: if A = null then 

3:return ∅

4: end if 

5: ((Z*δ*−, δ*+), φ*) ← A 

6: Z←RESOLVEDEGREEISSUES(Z*,δ*-,δ*+)

7: return {((Z, δ−, δ+), φ φ) | ((Z, δ−, δ+), φ ∈ Z}

The resolveDegreeIssues routine in Algorithm A.4.4 is designed to resolve degree-issues by iteratively identifying or adding darts via several subroutines. idx denotes the identity map on a set X. We use the four subroutines.



First, the innerSubdegreeError subroutine detects any inner vertex v with $d_{Z}(v)<\delta^{-}(v)$ ,which implies a subdegree error. If such an error is detected, we immediately give up on resolving degree issues.We present the innerSubdegreeError subroutine in Algorithm A.4.5. Note that we decide that v is a boundary vertex if some dart e with hea $\iota d(e)=v$ satisfies $s u c c(e)=n i l$ . Otherwise, v is considered an inner vertex.



Second, the vertexSingleDegreeIssue subroutine detects a vertex with a single specified degree $(\mathrm{i.e.,}\delta(v):=\delta^{-}(v)=\delta^{+}(v))$ and degree-issue. Specifically, it searches for 

●a vertex v with $\delta(v)<d_{Z}(v)$ ,or 

 a boundary vertex v with $\delta(v)=d_{Z}(v)$ 

If no such vertex exists, then this subroutine returns null. We present the vertexSingleDegreeIssue subroutine in Algorithm A.4.6.



Third, the fixSingleDegreeIssue subroutine attempts to resolve a degree-issue found by vertexSingleDegreeIssue. If such a degree-issue cannot be resolved due to errors, such as a loop, subdegree, or degree-mismatch error, this subroutine returns null. We present the fixSingleDegreeIssue subroutine in Algorithm A.4.7. More detailed implementations are given later.

Fourth, the singleOutLowerDegree subroutine is responsible for subdividing degree ranges if it is necessary to resolve degree-issues. More precisely, this subroutine detects a vertex with $\delta^{-}(v)\;<$ $\delta^{+}(v)$ and $\delta^{-}(v)\leqslant d_{Z}(v)$ . If found, it subdivides degree range $[\delta^{-}(v),\delta^{+}(v)]$ into $[\delta^{-}(v),\delta^{-}(v)]$ and $\left[\delta^{-}(v)+1,\delta^{+}(v)\right]$ , creating two corresponding copies of the given pseudo-configuration. This is the only subroutine that performs degree range subdivision. We present the singleOutLowerDegree subroutine in Algorithm A.4.9.



We iteratively apply these subroutines. The process terminates successfully when the pseudoconfiguration is free of degree-issues: if innerSubDegreeError returns false, vertexSingleDegreeIssue returns null, and singleOutLowerDegree returns null. In this case, the resulting pseudo-configuration is added to the output set.



Algorithm A.4.4 resolveDegreeIssues(Z, δ− , δ+)

Input: A pseudo-configuration (Z, δ−, δ+) with potential degree-issues.

Output: A set of pseudo-configurations (Z, δ−, δ+) with φ: V(Z) ∪ D(Z) → V(Z) ∪ D(Z) obtained 
from (Z, δ−, δ+) by resolving degree-issues.

1:Z←∅

2: Q←an empty queue 

3: Q.push((Z, δ−, δ+), idV(Z)∪D(Z))

4: while not Q.empty() do 

5:((Z, δ− , δ+), φ) ← Q . pop()

6:if INNERSUBDEGREEERROR(Z, δ−, δ+) = true then 
7:continue 

8:end if 

9:v ←VERTEXSiNGLEDEGREEIssUE(Z, δ− , δ+)

10:if v c nul then 

11:A ← FiXSinGLeDeGeEIssuE((Z, δ−, δ+), v)

12:if A = null the 

13:((Z, δ*−,δ+), φ) ← A 

14:Q.push((Z*,δ*-, δ*+), φ φ)

15:end if 

16:continue 

17:end if 

18:B ←SINGLEOUTLOWERDEGREE(Z, δ−, δ+)

19:if B (= nul then 

20:((Z1, δ− , δ+), (Z2, δ2 , δ2)) ← B 

21:Q.push((Z1, δ− , δ+), φ)

22:Q.push((Z2, δ2 , δ2 ), φ)

23:continue 

24:end if 

25:Z ← Z ∪ {((Z, δ−, δ+), φ)}

26: end while 

27:return Z 

Algorithm A.4.5 innerSubdegreeError(Z, δ−, δ+)

Input: A pseudo-configuration (Z, δ−, δ+).

Output: true if an inner vertex v with dZ(v) < δ−(v) exists, otherwise false.

1: for all v ∈ V(Z) do 

2:if v is an inner vertex and dZ(v) < δ−(v) then 
3:return true 

4:end if 

5: end for 

6: return false 

Algorithm A.4.6 vertexSingleDegreeIssue(Z, δ−, δ+)

Input: A pseudo-configuration (Z, δ−, δ+).

Output: A vertex v with δ−(v) = δ+(v) and degree-issue if exists, otherwise null.
1: for all v ∈ V (Z) do 

2:if δ−(v) (= δ+(v) then 

3:continue 

4:end if 

5:if δ−(v) < dZ(v) then 

6:return v 

7:else if v is a boundary vertex and dZ(v) = δ−(v) then 
8:return v 

9:end if 

10: end for 

11: return null 

The following subroutine fixSingleDegreeIssue resolves a degree-issue, which occurred in a vertex with $\delta(v):=\delta^{-}(v)=\delta^{+}(v)$ ,as follows.



1.Whenv is a vertex vwith $\delta(v)<d_{Z}(v)$ :let e be a dart whose head is v. If v is a boundary vertex,we choose the first dart. Let f be the dart reached from e by following succ δ(v) times. We identify e andf via the dartIdentification subroutine.



2. When v is a boundary vertex with $\delta(v)=d_{Z}(v)$ : we make v an inner vertex by appropriately adding darts and updating pointers. We employ the addBoundaryDarts subroutine in Algorithm A.4.8 to handle this case.



In any case, it may return null, which means that a degree-issue cannot be resolved successfully.

Algorithm A.4.7 fixSingleDegreeIssue((Z, δ−, δ+), v)

Input: A pseudo-configuration (Z, δ−, δ+), a vertex v with δ−(v) = δ+(v) and degree-issue.
Output: A pair of pseudo-configuration (Z*, δ*−, δ*+) and φ*: V(Z) ∪ D(Z) →V(Z*) ∪ D(Z*) ob 
tained from (Z,δ−, δ+) by resolving degree-issue on v or null if it causes an error.
1: if δ−(v) < dZ(v) then 

2:e←a dart whose head is v. If v is a boundary vertex, we choose the first dart (i.e., pred(e)=
nil)).

3:f ← the dart reached from e by following succ pointer δ−(v) times.
4:return DARTIDENTIFICATION((Z, δ−, δ+), {(e, f)})> It may return null due to a loop,
degree-mismatch error.

5: else if v is a boundary vertex and δ−(v) = dZ(v) then 
6:A ← ADDBOUNDARYDARTS((Z, δ−, δ+), v)

7:if A c null then 

8:(Z, δ− , δ+) ← A 

9:return ((Z, δ−, δ+), idV (Z)∪D(Z))

10:else 

11:return null > Due to a boundary error.
12:end if 

13: end if 

Algorithm A.4.8 addBoundaryDarts((Z, δ−, δ+), v)

Input: A pseudo-configuration (Z, δ−, δ+), a boundary vertex v with δ−(v) = δ+(v) = dZ(v).
Output: A pseudo-configuration obtained from (Z,δ−, δ+) by adding darts and making v an inner 
vertex or null if a boundary error occurs.

1: efirst ← the first dart whose head is v (i.e., pred(efirst) = nil).

2: elast ← the last dart whose head is v (i.e., succ(elast) = nil).

3: u ←head(rev(efirst))

4: w ←head(rev(elast))

5: if u = w then 

6:return null  a boundary error 
7:end if 

8: duw ← a dart whose head is u, rev is dwu,succ is nil, pred is rev(efirst).
9: dwu ← a dart whose head is w, rev is duw, succ is rev(elast), pred is nil.
10: pred(efirst) ← elast 

11: succ(elast) ← efirst 

12: succ(rev(efirst)) ← du 

13: pred(rev(elast)) ← dwu 

14: Z ← the pseudo-triangulation defined by V (Z) and D(Z) ∪ {duw, dwu}.
15: return (Z, δ−, δ+)

Algorithm A.4.9 singleOutLowerDegree(Z, δ−, δ+)

Input: A pseudo-configuration (Z, δ−, δ+).

Output: Two pseudo-configurations (Z1, δ−, δ+), (Z2, δ2 , δ2) if a vertex v with δ−(v) < δ+(v) and 
δ−(v) ≤ dZ(v) exists, otherwise null1

1: for all v ∈ V (Z) do 

2:if δ−(v) < δ+(v) and δ−(v) ≤ dZ(v) then 

3:(Z1, δ− , δ+) ← a copy of (Z, δ−, δ+)

4:δ1 (v) ← δ−(v)

5:(Z2, δ2 , δ2) ← a copy of (Z, δ−, δ+)

6:δ2 (v) ← δ−(v) + 1

7:return ((Z1, δ−, δ), (Z2, δ2− , δ+))

8:end if 

9: end for 

10: return null 

### A.5Functions for reading configuration, rule, cartwheel files 

Our C++program reads and writes files representing configurations, rules, and cartwheels in secific formats. While we omit the detailed format descriptions here, they are provided in the documentation accompanying our program. In these formats, we do not use the dart representations to express an underlying pseudo-triangulation. Instead, we use rotations of neighbors around each vertex. Additionally, the boundary is explicitly marked. Since the configurations, rules, and cartwheels we used have no multiple darts between two vertices, this representation contains the same information as the dart representation.To construct the dart representation from the rotations around each vertex, we use the fromVRotations subroutine in Algorithm A.5.1. The fromVRotations subroutine takes the input rotations, and constructs a pseudo triangulation represented by rotations. When the size of rotations is N, the vertex set consists of $v_{0},\ldots,v_{N-1}$ When rotations[i] is a list of integers $[a_{0},\ldots,a_{k}]$ , it means that vi is adjacent to $v_{a_{0}},\ldots,v_{a_{k}}$ in this rotations. If $a_{i}=-1$ , it represents the boundary. It creates all the darts and assigns the appropriate pointers to them.



In the following, we will use list data structures whose size is changing dynamically. Let L1,L2 be instances of the list. In adding a new element x to the back of the list L1, we write L1.push_back(x). In concatenating two lists L1,L2, we write L1 L2. The size of the list L1 is denoted by L1|. For this data structure, we use std::vector for our $\scriptstyle\mathrm{C^{++}p r o g r a m}$ 



Algorithm A.5.1 fromVRotations(N,rotations)

Input: We denote the number of vertices by N and a vertex set by V = {v0, . . . , vN−1}. A list rotations,
where rotations [i] represents the rotation of indices of vertices around vi ∈ V, where −1 marks 
the boundary.

Output: The pseudo triangulation represented by V and rotations or raise an error if rotations has 
multiple darts between two vertices or the rotations of two vertices have a discrepancy.
1: darts← an N × N array of darts, initialized by nil.

2: for all a ∈{0, . . . , N − 1} do 

3:for all i ∈ {0, . . . ,|rotations[a]] − 1} do 

4:b ←rotations[a][i]

5:if b = −1 then 

6:continue 

7:end if 

8:if darts[a][b] (≠ nil then 

9:raise an error > Multiple darts between two vertices.
10:end if 

11:darts[a][b] ← a fresh dart 

12:end for 

13: end for 

14: D←∅> D becomes the dart set.
15: for all a ∈{0, . . ., N − 1} do 

16:size ← |rotations[a]

17:for all i ∈ {0, . . . ,size − 1} do 

18:b ←rotations[a][i]

19:if b = −1 then 

20:continue 

21:end if 

22:e← darts[a][]

23:head(e) ← va 

24:if darts[b][a] = nil then 

25:raise an error > The rotations of two vertices have a discrepancy.
26:end if 

27:rev(e) ← darts[b][a]

28:S ← rotations[a][i + 1] if i < size −1 otherwise rotations[a][0]
29:succ(e) ← darts[a][s] if s ≠ −1 otherwise nil 
30:p ← rotations[a][i −1] if  > 0 otherwise rotations[a][size −1].
31:pred(e) ← darts[a][p] if p (= −1 otherwise nil 
32:D ← D ∪ {e}

33:end for 

34: end for 

35: return The pseudo triangulation that consists of (V, D)

### A.6Reducible configurations in pseudo-configurations 

In this section, we present a procedure to determine if a given pseudo-configuration (Z*,δ*) with the center c* has a homomorphic image of a reducible configuration in D. The main routine is the containConf routine in Algorithm A.6.6.



Cut-vertices First, we describe the procedure to convert a configuration in D to cut-vertex-free configurations, as described in Section 10. The extendFromCutVertices routine in Algorithm A.6.1 handles this process. Because this routine is called after reading a configuration file, it takes the rotations of neighbors around each vertex as input, not the dart representation, to construct new cut-vertex-free configurations. From (Z3), each cut vertex in a configuration has two neighbors in the ring. The findCutPairs routine in Algorithm A.6.2 returns a set of pairs of ring vertices adjacent to each cutvertex. The extendFromCutVertices routine calls the findCutPairs routine to get such a set of pairs of 

ring vertices P. Since our reducible configuration in D has at most one cut-vertx,$|P|\leqslant1$ . We consider $2^{|P\widetilde{|}}$ different extensions. For each extension, we remove the vertices in the ring that are not added for the extension. The removeRing routine in Algorithm A.6.3 handles this process.

Also, we choose a special dart $f=x y$ such that both y and x have fixed degrees and maximizing $(\delta^{-}(y),\delta^{-}(x))$ lexicographically, as described in Section 10. This fixed-degree condition is satisfied when neither x nor y is an auxiliary vertex added for a cut-vertex. The maximumDartDegree procedure in Algorithm A.6.4 handles this process.



Algorithm A.6.1 extendFromCutVertices(N, R, δ−, δ+, rotations)

Input: The number of vertices N in a configuration and R in its ring; a vertex set V = {v0, . . ., vN−1}
containing the ring vertices VR = {v0, . . .,vR−1}, degree functions δ−, δ+ on V\VR, and a list 
rotations representing rotations of neighbors for each vertex in V.

Output: The set of configurations obtained by adding a neighbor for each cut-vertex, with the special 
dart.

1: P ← FINDCuTPaIRs(N,R, rotations) >In all configurations from D, the number of cut-vertices 
are at most 1, so |P | ≤ 1.

2:K←

3: for all S ←{0, . . . ,2|P} do 

4:remove ← an array of size R, initialized by true 
5:for all i ← {0, . . . , |P ] − 1} do 

6:va, vb ← P [i]

7:if the i-bit of S is 1 then 

8:remove[a] ←false 

9:else 

10:remove[b] ← false 

11:end if 

12:end for 

13:(Z, δ−, δ+)← REMOVERING(N, R, δ−, δ+,rotations,remove)

14:f ← MAXIMUMDEGREEDART((Z,δ−, δ+))

15:K ←K ∪ {((Z, δ−, δ+), f )}

16: end for 

17:return K 

In the findCutPairs routine, for each vertex $v_{i}$ in a given configuration, we check whether $v_{i}$ is a cut-vertex. If $v_{i}$ is a cut-vertex, we add a pair of neighbors in the ring to the resulting list. To check whether $v_{i}$ is a cut-vertex, we calculate the set of vertices $U_{R}$ in the ring that are adjacent to $v_{i}$ , and the number of times t that $v_{i}$ touches the consecutive vertices of the ring. By (Z3), vi must be a cut-vertex if both $\left|U_{R}\right|$ and t are 2. Also, if $t\geqslant2$ and $\left|U_{R}\right|\neq2$ ,then it would contradict (Z3). In this case, we raise an error since an input configuration is invalid, but all configurations in D satisfy (Z3), so we have no error.



Algorithm A.6.2 findCutPairs(N, R, rotations)

Input: The number of vertices N in a configuration and R in its ring; a vertex set V = {v0, . .. , vN−1}
containing the ring vertices VR = {v0,. . ., vR−1}, and a list rotations representing rotations of 
neighbors for each vertex in V.

Output: The set of pairs of vertices in the ring that are adjacent to cut-vertices of the input configura
tion, or raise an error if the input is an invalid configuration.

1: P← an empty array 

2: for all vi ∈ {vR, . . . , vN−1} do 

3:UR ← ∅> UR is the set of vertices in the ring that is adjacent to vi.
4:t ←0▷ t represents the number of times v touches the consecutive vertices of the ring.
5:d ← |rotations[i]]

6:for all j ← {0, . . . , d − 1} do 

7:k1← rotations[i][j]

8:if k1 < R then 

9:UR ← UR ∪ {vk1}

10:end if 

11:k2 ← rotations[i][(j + 1) mod d]

12:if k1 < R and k2 ≥ R then > border between rign and internal vertex.
13:t ← t + 1

14:end if 

15:end for 

16:if t ≥ 2 and |UR 6= 2 then 

17:raise an error > Invalid configuration 
18:end if 

19:if t = 2 and |UR| = 2 then  vi is a cut-vertex.
20:va, vb ← UR 

21:P.push_back((va, vb))

22:end if 

23: end for 

24: return P 

The removeRing routine in Algorithm A.6.3 removes the vertices $v_{i}$ in the ring with the input remove $[i]=\mathbf{t r u e}$ . This routine consists of three steps. First, for each remaining vertex, we assign a new vertex ID. Second, we construct new rotations of neighbors for each remaining vertex. Finally,we update the degrees of the remaining vertices. For each remaining vertex u in the ring such that the number of incident darts is $d(u)$ , we set new degrees $\delta^{\prime-}(u)=d(u)+1,\delta^{\prime+}(u)=\infty$ . For each vertex not in the ring, the degree is the same as the input degree. The routine returns the pseudo configuration constructed from new rotations and degrees by the fromVRotations routine in Algorithm A.5.1.

The mirror routine in Algorithm A.6.5 converts a given pseudo configuration into its mirror by, for every dart e, swapping pred(e) and succ(e).



Algorithm A.6.5 mirror(Z, δ−, δ+)

Input:A pseudo configuration (Z,δ−, δ+).

Output: The mirror of (Z, δ−, δ+).

1: for all e ← D(Z) do 

2:swap pred(e), succ(e)

3: end for 

4: return (Z, δ−, δ+)

By calling the extendFromCutVertices routine for each configuration in D, we get another set of configurations with the special dart. Moreover, we update this set by adding all mirrors of them. Here,the symbol D denotes this set of configurations obtained from D. In the program, we use D. Note that every configuration in D has the special dart chosen by the maximumDartDegree subroutine. Note also that every vertex of a configuration in D basically has a degree range, since auxiliary neighbors of a 

Algorithm A.6.3 removeRing(N, R, δ−, δ+, rotations, remove)

Input: The number of vertices N in a configuration and R in its ring; a vertex set V = {v0, . .., vN−1}
containing the ring vertices VR = {v0, . . .,vR−1}, degree functions δ−, δ+ on V\VR, and a list 
rotations representing rotations of neighbors for each vertex in V, and a list remove.
Output: The pseudo configuration by deleting vertices vi in VR with remove[i] = true.
 Step 1: Assign new vertex IDs 
1: old2new ← an array of length N, each element initialized by −1
2: new_id←0

3: for all i ←{0,. . . , N − 1} do 

4:if i < R and remove[i] = true then 

5:continue 

6:end if 

7:old2new[i] ←new_id 

8:new_id←new__id+1

9: end for 

10: N′ ←nw_id 

> Step 2: Construct new rotations 
11: new_rotations ← an list of N' lists 

12: for all i ← {0, . . . , N − 1} do 

13:if i < R and remove[i] = true then 

14:continue 

15:end if 

16:for all  ← rotations[i] do 

17:if j = −1 then 

18:new_rotations[old2new[i]].push_back(-1)

19:else 

20:new_rotations[old2new[i].push_back(old2new[j])

21:end if 

22:end for 

23: end for 

> Step 3: Update degrees 
24: U′ ← {u0, . . . , uN′−1}

25: δ′−, δ′+ : U′→N∪{∞}

26: for alli ←{0, . . ., R− 1} do 

27:if remove[i] = true then 

28:continue 

29:end if 

30:k ← old2new[i]

31:d← the number of elements, which are not −1 in new_rotations[k]
32:δ′−(uk) ← d + 1, δ′+(uk) ← ∞

33: end for 

34: for all i ← {R, . . . , N − 1} do 

35:k ← old2new[i ]

36:δ′−(uk) = δ−(vi), δ′+(uk) = δ+(vi)

37: end for 

38: return The pseudo configuration obtained by FRoMVRoTATions(N′, new_rotations) with degree 
functions δ′−, δ′+.

Algorithm A.6.4 maximumDegreeDart((Z, δ−, δ+)

Input: A configuration (Z, δ−, δ+).

Output: The dart  = xy such that both y and x have fixed degrees and maximizing (δ−(y), δ−(x))
lexicographically.

1: $f ← nil 

2: df ← (0,0)

3: for all e ← D(Z) do 

4:y ← head(e)

5:x ← head(rev(e))

6:if δ−(y) (c= δ+(y) or δ−(x) (c= δ+(x) thn 

7:continue 

8:end if 

9:de ← (δ−(y), δ−(x))

10:if de > df then > Compare them lexicographically 
11:f ← e 

12:df ← de 

13:end if 

14: end for 

15: return f 

cut-vertex have a degree range.

Checking configurations We use the constant CONF_DEG _MAX that depends on the configuration set D.Specifically, CONF_DEG_MAX is 12, representing the maximum value of δ for any configuration $(Z,\delta)\in{\mathcal{D}}$ 

The containConf subroutine takes an input set of configurations K. For the purpose of this algorithm,K is limited to either ∅, D, or $\bar{\mathcal{D}}\cup\{T_{7^{3}}\}$ . The final one is necessary to handle Lemma 8.6. For $T_{7^{3}}$ ,we choose the special dart in the same way as D, so they all have each special dart.

Every configuration $(Z^{\prime},\delta^{\prime-},\delta^{\prime+})$ from D has at most one vertex c with $\delta^{\prime-}(c)=\delta^{\prime+}(c)>8$ . We choose the special dart, say $f=x y$ ', of $Z^{\prime}$ by maximizing the degrees of endpoints lexicographically, so the head y is c, if such a vertex c exists. This is checked by looking $\delta^{\prime-}(y)>8$ . In the containConf routine, we only consider mapping of c to the center $c^{*}$ in $Z^{*}$ . Thus, if $\delta^{\prime-}(y)>8$ , then f must be mapped to $f^{*}$ with $\mathit{h e a d}(f^{*})=c^{*}$ 



Furthermore, we only need to consider mapping of f to some dart $f^{*}$ in $Z^{*}$ whose endpoints have the same degree values. To facilitate this, we classify the darts $e^{*}$ of $(Z^{*},\delta^{*})$ according to the values of $\delta^{*}$ of $h e a d(e^{*})$ ,$\mathit{t a i l}(e^{*})=\mathit{h e a d}(\mathit{r e v}(e^{*}))$ . This procedure is in the dartsByDegree subroutine in Algorithm A.6.7. Since K is either ∅, D, or $\bar{\mathcal{D}}\cup\{T_{7^{3}}\}$ ,we only need to classify the darts whose endpoints have degrees of at most CONF_DEG_MAX.



The procedure to determine the existence of a homomorphism from $Z^{\prime}$ to $Z^{*}$ such that f maps to a specified dart $f^{*}\in D(Z^{*})$ is in the rootedContainConf subroutine in Algorithm A.6.8.

Algorithm A.6.6 containConf((Z*, δ*), c*, K)

Input: A pseudo-configuration (Z*, δ*) with a center vertex c*, and a set of configurations K.
Output: true if there exists a configuration ((Z′, δ′−, δ′+), f) ∈ K and a homomorphism φ from 
(Z′, δ′−, δ′+) to (Z,δ*) such that all v ∈ V(Z′) with δ′−(v) = δ′+(v) > 8 satisfy φ(v) = c* ,
otherwise false.

1: darts_by_degree ← DARTsBYDEGREE((Z*,δ*))

2: for all ((Z′, δ′−, δ′+), f) ∈ K d > f is chosen by the maximumDartDegree routine.
3:y ← head(f)

4:x ← head(rev(f))

5:dy ← δ′:(y)

6:dx ← δ′−(x)

7:for all * ∈ darts_by_degree[dy][dx] do 

8:if dy > 8 and head(f *) ≠= c then 

9:continue 

10:end if 

11:if ROOTEDCONTAINCONF((Z*,δ*), *,(Z′, δ′−, δ′+), f) then 
12:return true 

13:end if 

14:end for 

15: end for 

16: return false 

Algorithm A.6.7 dartsByDegree(Z*, δ*)

Input: A pseudo-configuration (Z*, δ*).

Output:A(CONF_DEG_MAX + 1) ×(CONF_DEG_MAX + 1) array of dart sets darts_by_degree such that 
darts_by_degree[dy][dx] is the set of darts xy where δ(x) = dx, δ(y) = dy,
1: darts_by_degree←a(CONF_DEG_MAX +1)×(CONF_DEG_MAX +1) array of dart sets 
2: for all e ∈ D(Z*) do 

3:y ← head(e)

4:x ← head(rev(e))

5:dy ← δ(y)

6:dx ←δ(x)

7:if dy > CONF _DEG_MAX or dx > CONF_DEG_MAX thn 
8:continue 

9:end if 

10:darts_by_degree[dy][dx] = darts_by_degree[dy][dx] ∪{e}

11: end for 

12: return darts_by_degree 

In the rootedContainConf subroutine, we check whether the homomorphism $\phi^{*}$ from $(Z,\delta^{-},\delta^{+})$ to $(Z^{*},\delta^{*})$ with e mapping to $e^{*}$ satisfy, for every v in Z with $v^{*}=\phi^{*}(v),\;\delta^{-}(v)\leqslant\delta^{*}(v^{*})\stackrel{\cdot}{\leqslant}\delta^{+}(v)$ holds by calling Algorithm A.2.1 with the $g_{\mathsf{i n c l u d e}}$ function. If so, we return true; otherwise return false.

Algorithm A.6.8 rootedContainConf((Z*,δ*) e, (Z, δ−, δ+), e)
Input: Two pseudo-configurations (Z*, δ), (Z, δ−, δ+) with darts e* ∈ D(Z), e ∈ D(Z).Output:  true if a homomorphism φ from (Z, δ−, δ+) to (Z*, δ*) with φ(e) = e* exists, otherwise false.1: return HOMOMORPHISM((Z, δ−, δ+), e, (Z*, δ*, δ*), e, ginclude)≠null 

### A.7Configuration with degree ranges blocked by reducible configurations 

In this section, we present the routine that determines whether a pseudo-configuration with degree ranges $(Z^{*},\delta^{*-},\delta^{*+})$ with the center $c^{*}$ is blocked by a given set of reducible configurations K, as described in Section 10.1. The main routine is blockedByReducibleConfiguration in Algorithm A.7.1.

By Lemma 10.2, we first select a finite set of degrees from $[\delta^{*-}(v),\delta^{*+}(v)]$ |, for each vertex $v\in Z$ ,that are representative to check blocking by reducibleconfigurations in . We then generate all combinations of these degrees across all vertices. Specifically, we select 

•all degrees from $\left[\delta^{*-}(c^{*}),\delta^{*+}(c^{*})\right]\mathrm{~i f~}\delta^{*+}(c^{*})\leqslant\tt C O N F\_D E G\_M A X$ , otherwise use only $\delta^{*+}(c^{*})$ , or 

•all degrees from $\left[\delta^{*-}(v^{*}),\delta^{*+}(v^{*})\right]$if$\delta^{*+}(v^{*})\leqslant8$ , otherwise use only $\delta^{*+}(v^{*})$ ,if $v^{*}\neq c^{*}$ 

This procedure is in the representativeDegree subroutine in Algorithm A.7.2.

Next, for each pseudo-configuration with a single specified degree obtained by the representativeDegree subroutine, we check whether some configuration from K has a homomorphic image into it satisfying the mapping condition about $c^{*}$ using the containConf subroutine in Algorithm A.6.6.



Algorithm A.7.1 blockedByReducibleConfiguration((Z*, δ*−, δ*+), c*, K)

Input: A pseudo configuration (Z*,δ*−, δ*+), a center vertex c*, a set of configurations K.
Output:true if (Z*,δ*−, δ*+) is blocked by K, otherwise false.

1: for all (Z, δ) ∈ REPRESENTATIVEDEGREE((Z*, δ*−, δ*+), c) do 
2:if cONTAINCoNF((Z, δ), c*, K) = false then 
3:return false 

4:end if 

5: end for 

6: return true 

Algorithm A.7.2 representativeDegree((Z*,δ*−, δ*+), c)

Input:A pseudo-configuration (Z*,δ*−,δ*+) with a center vertex c*

Output:A set of pseudo-configurations {(Z*,δ′)} obtained from (Z*,δ*−,δ*+) by generating all com
binations of single representative degrees for each vertex.

1: T′ ← {δ}, where δ is any map from V(Z*) to N.

2: for all v* ∈ V(Z) one at the time do 

3:if v* = * and δ+(v*) > CONF_DEG_MAX then 
4:L ← {δ*+(v*)}

5:else if v* (= c and δ+(v) > 8 thn 

6:L ←{δ*+(v*)}

7:else 

8:L ← {d | δ*−(v) ≤ d ≤ δ*+(v)}

9:end if 

10:T←∅

11:for all δ′ ∈ T d 

12:for all d ∈ L do 

13:δ ← a copy of δ

14:δ(v) ← d 

15:T←TU{δ}

16:end for 

17:end for 

18:T{TT 

19: end for 

20: return {(Z*,δ′)  δ′ ∈ T }

### A.8 Free combination of discharging rules with degree ranges 

In this subsection, we present the pseudo-code that combines discharging rules to prove Lemma 7.2, 7.1.Although we have already described the algorithm in Section 9.4.1, we provide the pseudocode for clarity.In our C++program, a free combination $R^{*}$ of discharging rules has the flag representing the subset of 

rules $\tilde{R}\subseteq\mathcal{R}$ that lead to $R^{*}$ . The flag is represented by $f\colon\mathcal{R}\to\{\mathbf{t r u e},\mathbf{f a l s e}\}$ satisfying $f(R)=\mathbf{t r u e}$ if and only if $R\in\tilde{R}$ . This flag is used in the pruneByNonAssociatedRule subroutine in Algorithm A.9.12.

Algorithm A.8.1 addRuleToCombination(R, R, K)

Input: A combined rule R*, a rule R, a configuration set K is the set of configurations to be avoided.
Output: Finds the set of rules combined from R* and R that are not blocked by K.
1:(Z*,δ*-,δ*+,e*,r*,f*)←R 

2: (Z, δ−, δ+, e, r) ← R 

3: Z← FREEHOMOMORPHISMCONFIGURATION((Z*, δ*−,δ*+) (Z, δ−, δ+), {(e, e)})
4: f*(R) ←true 

5: R←{(Z, δ−, δ+, φ(e*), r*+r,f*)|((Z, δ−, δ+), φ) ∈ Z}

6: if K =∅ then 

7: returnR 

8: end if 

9: R*←

10: for all (Z, δ−, δ+, ε, r, f ) ∈ R do 

11:if BLOCKEDByREDUCIBLECoNFIGURATiON((Z, δ−, δ+), head(e), K) = true then 
12:continue 

13:end if 

14:R* ← R* ∪ {(Z, δ−, δ+, e, r, f )}

15: end for 

16: return R*

Algorithm A.8.2 combineRules(R, K) - Lemma 7.2, 7.1
Input: A set of rules R, a set of configurations K 

Output: The set R* of combined rules, each is a free combination of some subset $\tilde{\mathcal{R}}\subseteq\mathcal{R}$ but only 
combinations not blocked by K with the map  such that f (R) = true if and only if R ∈ R 
1: f0 : R →{true, false}, initialized by f0(R) = false for all R ∈ R 
2: R* ←{(Z0, δ−, δ, e0, 0, o)},where (Z0, δ−, δ)is a pseudo-configuration with $V(Z_{0})=\{s_{0},t_{0}\}$ 
D(Z0) = {s0t0, t0s0}, δ− (s0) = δ− (t0) = 1, δ (s0) = δ (t0) = ∞, and e0 = s0t0.
3: for all R ∈ R do 

4:R*{←R*

5:for all R ∈ R* do 

6:R*′←R*′U ADDRULETOCOMBINATION(R, R, K)

7:end for 

8:R*←R*′

9: end for 

10: return R*

By calling the combineRules routine with input R being the set of rules depicted in Figure 6 and $\mathcal{K}=\emptyset$ ., we can obtain the set $\mathcal{R}^{*}$ in Lemma 9.11. We check the following Lemma.

Lemma A.1. Let R* be the output for Alqorithm A.8.2 with inputs R being the set of rules depicted in Figure 6 and $\mathcal{K}=\emptyset$ . The maximum value of r* for all $(Z^{*},\delta^{*-},\delta^{*+},e^{*},r^{*})\in\mathcal{R}^{*}$ is 8. Moreover, if it is exactly 8, then $(Z^{*},\delta^{*-},\delta^{*+})$ is isomorphic to one of pseudo-confiqurations depicted in Fiqure 7 with $e^{*}$ mapping to the edge with the arrow.



Similarly, by calling the combineRules routine with input R being the set of rules depicted in Figure 6 and $\mathcal{K}=\bar{\mathcal{D}}$ ', we can obtain the set $\mathcal{R}^{*-\mathcal{D}}$ 'in Lemma 9.11. We check the following Lemma.

Lemma A.2. Let $\mathcal{R}^{*-\mathcal{D}}$ be the output for Alqorithm A.8.2 with inputs R beinq the set of rules depicted in Figure 6 and $\mathcal{K}=\bar{\mathcal{D}}$ . The maximum value of $r^{*}$ for all $(Z^{*},\delta^{*-},\delta^{*+},e^{*},r^{*})\in\mathcal{R}^{*}$ is 5. Moreover,if it is exactly 5, then $(Z^{*},\delta^{*-},\delta^{*+})$  is isomorphic to one of pseudo-confiqurations depicted in Fiqure 8with $e^{*}$ mapping to the edge with the arrow.



### A.9 Enumerating bad cartwheels with tail ranges 

In this section, we present the pseudocodes corresponding to the algorithm for enumerating bad cartwheels, as described in Section 11.2.



#### A.9.1 Charges along an edge and a bound on the final charge 

In this section, we introduce several algorithms for rule application, as described in Section 11.2.1. We use these routines to calculate the lower and upper bounds on the amount of charge transferred by the rules.



Recall that ginclude,gintersection are defined in Section A.2. The alwaysApply subroutine checks whether a rule R always applies to $e^{*}$ in $(Z^{*},\delta^{*-},\delta^{*+})$ .Thisroutinecalls Algorithm A.2.1withtheinlude function, and returns true if such a homomorphism $\phi^{*}$ from R to $Z^{*}$ exists. Similarly, the neverApply subroutine checks whether a rule R never applies to $e^{*}$ in $(Z^{*},\delta^{*-},\delta^{*+})$ ). This routine calls Algorithm A.2.1 with the gintersection function, and returns true if no such homomorphism exists.

The amountOfChargeSend subroutine calculates the amount of charge transferred across e by the rule set R for every $(Z_{C},\delta_{C})\in(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ 1. This value is computed as the sum of the charges associated with the rules that always apply to e in $\widetilde{(}Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ ). The amountOfPossibleChargeSend subroutine calculates the maximum possible charge transferred across e by the rule set R for any $(Z_{C},\delta_{C})\in(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ that contains no centered reducible configuration from D. This value is computed as the maximum charge associated with the combined rules in $\mathcal{R}^{*-\mathcal{D}}$ ', excluding the rules that never apply to e in $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ |.

Algorithm A.9.1 alwaysApply((Z*, δ*−,δ*+), e, R)

Input: A pseudo-configuration (Z, δ*−, δ*+) with a dart e* and a rule R.

Output:true if R applies to e* for every (Z*,δ) ∈ (Z*,δ*−, δ*+), otherwise false.
1: (Z, δ−, δ+, e, r) ← R 

2: return HOMOMORPHISM((Z, δ−, δ+)), e, (Z*,δ*−, δ*+), e, ginclude) ≠nul1
Algorithm A.9.2 neverApply((Z*, δ*−, δ*+), e, R)

Input: A pseudo-configuration (Z*,δ*−, δ*+) with a dart e* and a rule R.

Output:true if R does not apply to e for any (Z*,δ*) ∈ (Z*,δ*−,δ*+), otherwise false.
1:$(Z,\delta^{-},\delta^{+},e,r)\leftarrow R$ 

2: returnHOMOMORPHIS((Z,δ−,δ+),e,(Z*δ*−δ*+,e,gintersecion)=null 

Algorithm A.9.3 amountOfChargeSend((ZC, δC, δC), e, R)

Input: A pseudo-configuration (Zc, δ−, δ) with a dart e, a set of rules R.

Output: The sum of charges r associated with R ∈ R that always applies to e in (ZC, δC, δ).
1:a←0

2: for all R ∈ R do 

3:if ALWAYsAPPLY((ZC, δC , δC), e, R) then 

4:a← a + r(R)

5:end if 

6: end for 

7: return a 

Algorithm A.9.4 amountOfPossibleChargeSend((ZC, δC, δ), e, R*−D 
Input: A pseudo-configuration (ZC, δC, δ) with a dart e, a set of rules R.

Output: The maximum of charge r* associated with $R^{*}\in\mathcal{R}^{*-\mathcal{D}}$ except when R never applies to e in 

$(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ 

1: a ←0

2: for all R* ∈ R*-D do 

3:if NEVERAPPLY((ZC, δC, δC), e, R) then 

4:continue 

5:end if 

6:a ← max(a, r(R))

7: end for 

8: return a 

#### A.9.2 Enumerating degrees of neighbors 

In this section, we describe the procedure to enumerate degrees of neighbors of the center, described in Section 11.2.2. The main routine is the enumPossibleBadWheels routine in Algorithm A.9.7. We use the array CARTWHEEL $\_\mathrm{D E G R E E S}=[5,6,7,8,9]$ , which represents the possible degrees assigned to vertices except the center for free cartwheels with limited degrees. In the enumWheels routine in Algorithm A.9.5,given a center degree d, we enumerate all degree assignments for neighbors up to rotational equivalence.To achieve this, we generate all arrays of length d whose elements are chosen from CARTWHEEL_DEGREES,and retain only those for which every rotation is lexicographically greater than or equal to the array itself.Considering this condition, we slightly prune the search as follows: for each $d_{0}$ in CARTWHEEL _DEGREES, we first assign $d_{0}$ to degrees[0] and do not assign any element smaller than it to the remaining positions in the array. This is justified because no array containing an element strictly smaller than its first element satisfies the above condition.



Then, we call the generateCartwheel subroutine in Algorithm A.9.6 to generate a free cartwheel with limited degrees with all the second neighbors having tail ranges [5,9].

Algorithm A.9.5 enumWheels(d)

Input: A degree of the center d.

Output: A set of free cartwheels with limited degrees and tail ranges (Z, δ−, δ+) such that the center has 
degree d, the degrees of its neighbors are chosen from CARTWHEEL _DEGREES, and all the degree-ranges 
of its second neighbors are [5, 9].

1:W←

2: procedure ENUMDEGREE(degrees,i, ilowest)

3:if i = d then 

4:if some rotation of degrees is lexicographically strictly smaller than degrees then 
5:return 

6:end if 

7:(Z, δ−, δ+) ← GENERATECARTWHEEL(d, degrees)

8:W ← W ∪ {(Z, δ−, δ+}

9:return 

10:end if 

11:for all j ∈ {ilowest, . . . , 4} do 

12:degrees[i]←CARTWHEEL_DEGREES[j]

13:ENUMDEGREE(degrees,i + 1, ilowest)

14:end for 

15:return 

16: end procedure 

17: degrees  an array of size d.

18: for all j ∈ {0,. . . ,4} do 

19:degrees[O]←CARTWHEEL_DEGREES[j]

20:ENUMDEGREE(degrees, 1, j)

21: end for 

22: return W 

In the generateCartwheel subroutine in Algorithm A.9.6, we construct rotations representing the rotation of vertices around each vertex. When rotations[i] is a list of integrs $[a_{0},\ldots,a_{k}]$ , it means that $v_{i}$ is adjacent to $v_{a_{0}},\ldots,v_{a_{k}}$ in this rotation. If $a_{i}=-1$ ,it represents the boundary.

First, we compute the rotations for the vertices within the neighbors of the center. Second, we add the second neighbors of the center, if they are adjacent to the neighbor of the center of degree not 9.More precisely, for each neighbor $v_{i}$ of the center v, we add neighbors of it so that $v_{i}$ has a specified degree, if this degree is not 9. Every time we add new vertices, we extend rotations. Finally, we add -1 to all second neighbors and to neighbors of degree 9to represent the boundary. Then, we call the fromVRotations subroutine in Algorithm A.5.1 to get the pseudo triangulation represented by rotations.



Algorithm A.9.6 GENERATECARTWHEEL(d, degrees)

Input: The degree of the center d, and an array degrees specifying the degrees of its neighbors.
Output: A free cartwheel with limited degrees and tail ranges C such that the center has degree d, the 
degrees of its neighbors are specified by degrees, and all the degree-ranges of its second neighbors 
are [5, 9].

1: rotations ← a list of d + 1 lists.

2: rotations[0]←[1, . . . , d]

3: for all i ∈ {1, . . . ,d} do 

4:i′ ←i + 1 if i < d otherwise 1

i" ←i − 1 if i > 1 otherwise d 

6:rotations[i] ← [i′, 0, i"]

7: end for 

8: k ←d+ 1 k is the next vertex id to assign.
9: for all i ∈ {1, . . . ,d} do 

10:if degrees[i − 1] = 9 then > Do not add second neighbors if the degree is 9.
11:continue 

12:end if 

13:A ← degrees[i − 1] − |rotations[i]|> Number of new neighbors to add to vi 
14:repeat A times 

15:ilast ← the last element of rotations[]

16:rotations.push_back()

17:rotations[k] ← [i, last]

18:rotations[i].push_back(k)

19:rotations[ilast]←[k] ∥rotations[ilast]

20:k ← k + 1

21:end 

22:ifirst ← the first element of rotations[i]

23:ilast ← the last element of rotations[i]

24:rotations[ifirst]] .push_back(ilast)

25:rotations[ilast]← [ifirst]∥rotations[ilast]

26: end for 

27: for all i ∈ {1, . . . , k − 1} do 

28:if i > d or degrees[i − 1] = 9 then 

29:rotations[i].push_back(−1)> −1 represents the boundary 
30:end if 

31: end for 

32: Z ← FROMVRoTATIONS(k, rotation)▷ V (Z) = {v0, . . . , vk−1}
33: δ−,δ+: V(Z) →N such that δ−(v0) = δ+(v0) = d, δ−(vi) = δ+(vi) = degrees[i −1] if 0 <i ≤ d,
and δ−(vi) = 5, δ+(vi) = 9 if d < i < k.

34: return (Z, δ−, δ+)

In the enumPossibleBadWheels routine, we call the enumWheels subroutine to obtain all combinations of degrees for neighbors of the center. Then, we remove free cartwheels with limited degrees and tail ranges if (i) an upper bound of the final charge is less than 0, or (ii) blocked by reducible configurations from D by calling the prune routine in Algorithm A.9.11.



Algorithm A.9.7 enumPossibleBadWheels(d, R, R*−D, D)

Input: The center degree d, the set of rules R, the set of combined rules $\mathcal{R}^{*-\mathcal{D}}$ , the set of configurations 
D.

Output: The set of free cartwheels with limited degrees and tail ranges, where the center degree is 
d, all the second neighbors of the center have degree-ranges [5, 9], and it can contain possibly bad 
cartwheels.

1: C ← ∅

2: for all (Z, δ−, δ+) ∈ ENUMWHELS(d) do 

3:if PRUNE((Z, δ−, δ+), ∅, R, R*−D, D) then 

4:continue 

5:end if 

6:C0 ← Cd ∪ {(Z, δ−, δ+)}

7: end for 

8: return Cd 

#### A.9.3 Fixing rules applied from neighbors to the center

In this section, we present the pseudocode for fixing the set of rules applied from neighbors to the center,described in Section 11.2.3. The main routine is Algorithm A.9.8. As described in Section 11.2.3, we decide the set of rules $\mathcal{R}_{i}$ applied to (b $v_{i}v$ .Wetake a free combination $R_{i}^{*}\in\mathcal{R}^{*-\mathcal{D}}$ and update the degree-ranges of the current free cartwheel so that $\mathcal{R}_{i}$ is the set of rules that lead to the free combination 

$\mathcal{R}_{i}$ 



The updateDegreeByRule subroutine in Algorithm A.9.9 updates the degree-ranges as above. Every time we decide $\mathcal{R}_{i}$ by updating degree-ranges, we check whether the updated free cartwheel with limited degrees and tail ranges is removed by the pruning method by the prune routine in Algorithm A.9.11.

Algorithm A.9.8 fixInRules((ZC0, δ−, δρ), R, R*−D, D)

Input: A free cartwheel with limited degrees and tail ranges (Zco, δC, δC) such that all degree-ranges 
of second neighbors of the center are [5, 9], a set of rules R, a set of combined rules $\mathcal{R}^{*-\mathcal{D}}$ ',a set of 
configurations D.

Output: The set of free cartwheels with limited degrees and tail ranges obtained from $(Z_{C_{0}},\delta_{C_{0}}^{-},\delta_{C_{0}}^{+})$ 
by determining degrees by fixing a set of rules Ri applied from each neighbor vi to the center v.
1: C0 ← {((ZC0, δC0, δC0), ∅)}

2: for all i ∈ {1, . . . , d} do 

3:i←∅

4:for all ((ZC, δC, δC), {Rj}j=1) ∈ Ci−1 do 

5:for all R ∈ R*−D do 

6:C ci ← UPdATEDEGREEByRULE((ZC, δC , δC), viv, R)

7:for all (ZC′, δ′, δ′) ∈ C′ do 

8:if PRUNE((ZC′, δC, δci), {R}j=1, R, R*−D, D) then 
9:continue 

10:end if 

11:Ci← Ci∪ {((ZC′, δ, δC,),{R}j=1)}

12:end for 

13:end for 

14:end for 

15: end for 

16: return $\mathcal{C}_{d}$ 

In the updateDegreeByRule subroutine in Algorithm A.9.9, we get a homomorphism $\phi^{*}$ from $R^{*}$ to $(Z_{C},\delta_{C}^{-},\delta_{C}^{+}\bar{)}$ with $e_{R}^{*}$ mapping to e in $Z_{C}$ . We update the degree-ranges of each vertex v in the image of $\phi^{*}$ in $Z_{C}$ by calculating the intersection of the degree-ranges of $v_{R}$ with $v=\phi^{*}(v_{R})$ 1. After that, we enumerate concrete degrees except for tail ranges of updated free cartwheels with limited degrees and tail ranges by the concreteDegreesExceptTail subroutine.



Algorithm A.9.9 updateDegreeByRule((ZC, δ , δC), e, R)

Input: A free cartwheel with limited degrees and tail ranges (ZC, δ, δC), a dart e in ZC, a combined 
rule R*.

Output: The set of free cartwheels with limited degrees and tail ranges by updating degree-ranges of 
(ZC, δC , δC) so that all rules associated with R* apply to e in (ZC, δ, δ).
(Z,δ*-f*← R*

*H,δδδ

if φ* = null then 

return ∅

end if 

(ZC′ , δC, , δC′) ← a copy of (ZC, δC, δ)

for all vR ∈ V (ZR) do 

vC ← φ(vR)

[δC′(vC), δC′ (vC)] ← [δC(vC), δC(vC)] ∼ [δ−(vR), δ(vR)]

end for 

return concRETeDeGreeExcepTTaiL((ZC′ , δC ′ , δ ′)

The concreteDegreesExceptTail subroutine in Algorithm A.9.10 enumerates free cartwheels with limited degrees and tail ranges by taking combinations of concrete degrees except for tail ranges.

Algorithm A.9.10 concreteDegreeExceptTail((ZC, δC , δ))

Input: A free cartwheel with limited degrees (Zc, δC, δ) that may have degree-ranges other than tail 
range.

Output: The set of free cartwheels with limited degrees and tail ranges by taking combinations of 
concrete degrees within their degree-ranges if it is not tail range.

1: C ← {(ZC, δC, δ )}

2: for all v ∈ V(ZC) do 

3:if δC(v) = δC(v) or δC(v) = 9 then 

4:continue 

5:end if 

6:Cc∞

7:for all i ∈ {0, . . . , 3} do 

8:d ← CARTWHEEL_DEGREES[i]

9:if δ−(v) ≤ d ≤ δ+(v) then 

10:for all (ZC, δC, δC) ∈ C do 

11:(ZCc , δC, , δC′) ← a copy of (ZC, δC, δ+)

12:δC′:(v) = δc′(v) = d 

13:C′ ← C′ ∪ {(ZC′ , δc, δ )}

14:end for 

15:end if 

16:end for 

17:C ← Cc 

18: end for 

19: return c 

#### A.9.4 Pruning 

In this section, we present the pseudocode of the pruning methods described in Section 11.2.3. The prune routine in Algorithm A.9.11 is the main routine that checks whether a given free cartwheel with limited degrees and tail ranges is cut. The pruneByNonAssociatedRule subroutine in Algorithm A.9.12 checks whether a rule in $\mathcal{R}\backslash\mathcal{R}_{j}$ always applies to vjv for each $1\leqslant j\leqslant i$ .Note that for each free combination $R_{j}^{*}$ , we computed the flag $f_{j}$ such that $f_{j}(R)=\mathbf{t r u e}$ if and only if $R\in\mathcal{R}_{j}$ in the combineRules routine in Algorithm A.8.2. Thus, we can easily check $R\in\mathcal{R}\backslash\mathcal{R}_{j}$ The upperBoundOfCharge subroutine in 

Algorithm A.9.13 calculates the upper bound of the final charge of the center of a given free cartwheel with limited degrees and tail ranges, guaranteed by Lemma 11.5.



Algorithm A.9.11 prune((ZC, δC, δ), {R}j=1, R, R*−D, D)

the set of rules R, the set of combined rules R*−D, the set of configurations D.
Output: true if every free cartwheel with limited degrees in (Zc, δ, δ) such that the set of rules 
applied to vjv is exactly R associated with R for every 1≤j ≤ i either contains centered reducible 
configurations from D or has the final charge of less than 0; otherwise, false.
1: if PRUNEByNonASsOCIATEDRULE((ZC, δC , δ), {R*}j=1, R) then 
2:return true 

3: end if 

4: if UPPERBOUNDOFCHARGE((ZC, δC, δC), {R}j=1, R,R*−D)) < 0 then 
5:return true 

6: end if 

7: if BLOCKEDByREDUCiBLECoNFIGURATion((ZC, δ⊂, δ), v, D) then 
8:return true 

9: end if 

10: return false 

Algorithm A.9.12 pruneByNonAssociatedRule((ZC, δC, δ), {Rj=1, R)

Input: A free cartwheel with limited degrees and tail ranges (Zc, δC, δ) with combined rules $\{R_{j}^{*}\}_{j=1}^{i}$ 
the set of rules R.

Output: true if some R ∈ R\R always applies to vjv for some 1≤ j ≤i: otherwise false.
1: for all j ∈ {1, . . . , i} do 

2:f : R → {true,false} such that j(R) = true if and only if R ∈ Rj ⊆ R where R is a free 
combination of Rj.

3:for all R ∈ R do 

4:if fj(R) = false and ALWAYsAPPLY((ZC, δC, δ), vjv, R) then 
5:return true 

6:end if 

7:end for 

8: end for 

9: return false 

Algorithm A.9.13 upperBoundOfCharge((ZC, δC, δC), {R}j=1, R, R*−D)

the set of rules R, the set of combined rules R*−D 
Output: The upper bound of the final charge of the center v for all free cartwheels with limited degrees 
such that they are refinements of (ZC,δC, δC), the set of rules applied to vjv is exactly $\mathcal{R}_{j}$ for 
1 ≤ j ≤ i, and contains no centered configurations from D.

1: for all j ∈ {1,. . . ,i} do 

2:r*←the amount of charge associated with R 
3: end for 

4: for all j ∈{i + 1, . . . , d} do 

5:r′i ← AMOUNTOFPOSSIBLECHARGESEND(vjv, R*−D)

6: end for 

7: for all j ∈{1,. . . , d} do 

8:← AMOUNTOCHARGSEND(vv, R)

9: end for 

10: T0 ←10 · (6 − d)

−d −d 

 + ∑j=1

#### A.9.5Refinement 

In this section, we present the pseudocode regarding the refinement procedure, described in Section 11.2.4. The main routine for constructing C from $\mathcal{C}_{d}$ is given in Algorithm A.9.14. First, this routine pushes each element in $\mathcal{C}_{d}$ into the queue. While the queue is not empty, we pop one element from the queue. Then, we iterate through every rule R in R and every neighbor vi. We use the shouldRefine subroutine in Algorithm A.9.16 to check whether we should refine based on whether R always or nevr applies to vvi. If shouldRefine subroutine returns true, we assign refined_flag to true, and do therefinement procedure in the refinement subroutine in Algorithm A.9.17. For each refined free cartwheel with limited degrees and tail ranges, we call the prune subroutine to check whether it is cut.If refined_flag is false at the end of iterations of all pairs of rules and neighbors, no refinement is performed. In this case, we add it to the resulting set C.



Algorithm A.9.14 fixOutRules(Cd, R, R*−D, D)

Input: A set of free cartwheels with limited degrees and tail ranges Cd, the set of rules R, the set of 
combined rules R*−D, and the set of reducible configurations D.

Output: The set of free cartwheels with limited degrees and tail ranges C, obtained by refining the 
cartwheels in Cd based on whether a rule in R applies from the center.
1: Q ←an empty queue 

2: for all ((ZC, δC, δC), {R}j=1) ∈ Cd do 

3:Q.push(((ZC, δC , δ), {R}d=1))

4: end for 

5: C ←∅

6: while not Q.empty()do 

7:(:(C, δC, δC), {R}j=1)← Q.pop()

8:refined_flag ← false 

9:for all i ∈ [1, d] do 

10:for all R ∈ R do 

11:if sHOuLDREFiNE((ZC, δ−, δ), i, R) = false then 
12:continue 

13:end if 

14:refined_flag ← true 

15:ZC′: ← REFiNEMEnT((ZC, δC, δC), i, R)

16:for all (ZC′, δC, δC′) ∈ ZC′ do 

17:if PRUNE((ZC, δC, δ c), {Rj}d=1, R, R*−D, D) then 
18:continue 

19:end if 

20:Q.push(((ZC′, δC, δC′),{R}=1))

21:end for 

22:break 

23:end for 

24:if refined_flag = true then 

25:break 

26:end if 

27:end for 

28:if refined_flag = false then 

29:C←C ∪ {((ZC, δC, δC), {Rj}d=1)}

30:end if 

31: end while 

32: return C 

Algorithm A.9.15 dominantlyApply((Z*, δ*−, δ*+), e, R)
Input: A pseudo-configuration (Z*, δ*−, δ*+) with a dart e* and a rule R.
Output:true if R dominantly applies to e* in (Z*,δ*−, δ*+); otherwise false 1:gdominant takes two degree-ranges $[\delta^{-}(v),\delta^{+}(\stackrel{\cdot}{v})],\:[\delta^{*-}(v^{*}),\stackrel{\cdot}{\delta^{*+}}(v^{*})]$ and returns true if and only if the intersection of them is non-empty and δ+(v) = ∞ or δ*+(v) < 9 holds.

$2{:}\left(Z,\delta^{-},\delta^{+},e,r\right)\leftarrow R$ 
3: return HOMOMORPHISM((Z, δ−, δ+), e, (Z*, δ*−, δ*+)), e, gdominant) =null 

Algorithm A.9.16 shouldRefine((ZC, δC , δC), i, R)
Input: A free cartwheel with limited degrees and tail ranges $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ ,an index $1\leqslant i\leqslant d$ , a rule R.Output: true if we should refine $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ for R to always/never applies to vvi; otherwise false.1: return ALWAYsAPPLY((ZC, δC, δC), vvi, R) = false and DOMINANTLYAPPLY $((Z_{C},\delta_{C}^{-},\delta_{C}^{+}),v v_{i},R)$ =true 

The refinement routine in Algorithm A.9.17 refines $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ into $\mathcal{C}_{\mathsf{a l w a y s}}$ and $\mathcal{C}_{\mathsf{n e v e r}}$ depending on whether R always/never applies to vvi. First, we calculate the homomorphism φ from $Z_{R}$ to $Z_{C}$ with eR mapping to vv. Then, we construct the set of vertices $U_{R}$ in $Z_{R}$ .Then, we refine degrees-ranges of $U=\phi(U_{R})$ in the refineAlways and refineNever subroutines. The refineAlways subroutine in Algorithm A.9.18 generates $\mathcal{C}_{\mathsf{a l w a y s}}$ , while the refineNever subroutine in Algorithm A.9.19 generates $\mathcal{C}_{\mathsf{n e v e r}}$ . The algorithms for generating them are the same as those described in Section 11.2.4.

Algorithm A.9.17 refinement((ZC, δC , δC), i, R)

Input: A free cartwheel with limited degrees and tail ranges (ZC, δ−, δ), an index $1\leqslant i\leqslant d,$ a rule R.
Output: The set of free cartwheels with limited degrees and tail ranges by refining $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ for R 
to always/never apply to vvi.

1: (ZR, δR, δR, eR, rR) ← R 

2: φ ← HOMOMORPHISM((ZR, δR, δR), eR, (ZC, δC , δC), vvi, gintersection)

3: UR ←

4: for all uR in vertices of ZR do 

5:u ← φ(uR)

6:if δC(u) = 9 and δC(u) < δR(uR) then 

7:UR ← UR ∪ {uR}

8:end if 

9: end for 

10: return REFiNEALWaYs((ZC, δC, δC), UR, φ, R) ∪ REfiNENEveR((ZC, δC, δC), UR, φ, R)

Algorithm A.9.18 refineAlways((ZC, δC, δC), UR, φ, R)

Input:A free cartwheel with limited degrees and tail ranges $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ , the set of vertices $U_{R}$ , the 
homomorphism φ from R to (Zc, δ, δ) with mapping eR to vvi for some i.
Output: The set of free cartwheels with limited degrees and tail ranges by refining $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ for R 
to always apply to vvi.

1: (ZCc, δC, δC ′) ← a copy of (ZC, δC , δ+)

2: for all uR ∈ UR do 

3:u ← φ(uR)

4:δ c:(u) ← δR(uR)

5: end for 

6: Calways ← {(ZC ′, δC , , δ ′)}

7: return Calways 

Algorithm A.9.19 refineNever((ZC, δC , δC), UR, φ, R)

Input: A free cartwheel with limited degrees and tail ranges $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ , the set of vertices $U_{R}$ ,the 
homomorphism φ from R to (Zc, δ⊂, δ) with mapping eR to vvi for some i.
Output: The set of free cartwheels with limited degrees and tail ranges by refining $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ for R 
to never apply to vvi.

1: Cnever ←

2: for all vR ∈ UR do 

3:u ← φ(vR)

4:(ZC, δu− , δ ) ← a copy of (ZC, δC, δ+)

5:δC (u) ← δR(vR) − 1

6:Cnever ← Cnever∪ CONCRETEDEGREEEXCEPTTAIL((ZC, δu−, δu+))

7: end for 

8: return Cnever 

#### A.9.6 Overall algorithm 

The overall algorithm for constructing (c $\mathcal{C}_{\mathsf{a}||}$ to enumerate all bad cartwheels described in Section 11.2is presented in the enumAllBadCartwheels routine in Algorithm A.9.20. The enumAllBadCartwheels routine is not directly implemented as a C++function, but is implemented as a shell script. When generating $\mathcal{C}_{0}$ and $\mathcal{C}_{\mathsf{a}||}$ in the enumAllBadCartwheels routine, we execute the algorithm in parallel.Note that the parallel updates to $\mathcal{C}_{0}$ and $\mathcal{C}_{\mathsf{a}||}$ in the enumAllBadCartwheels routine do not cause race conditions. This is because, in practice,$\mathcal{C}_{0}$ and $\mathcal{C}_{\mathsf{a}||}$ are handled as directories, and each process simply writes its output cartwheel to a uniquely named file within them. The enumAllBadCartwheels routine calls the enumBadCartwheels subroutine in Algorithm A.9.21 to enumerate bad cartwheels generated from a given singleton set $\{(Z_{C_{0}},\delta_{C_{0}}^{-},\delta_{C_{0}}^{+})\}$ 



Algorithm A.9.20 enumAllBadCartwheels(R, R*−D, D)

Input: The set of rules R, the set of combined rules R*−, the set of reducible configurations D.
Output: The set of free cartwheels with limited degrees and tail ranges (ZC, δC, δC) such that the center 
degree d is in {7,8, 9, 10, 11} and at least one (ZC, δC) ∈ (ZC, δC, δC) is bad.
1: C0←

2: for all d ∈{7,8,9,10,11} in parallel do 

3:C0← C0∪ ENUMPOSSIBLEBADWHEELS(d, R,R*−D, D)

4: end for 

5: Call←∅

6: for all (ZCq, δC, δ0) ∈ C0 in parallel do 

7:Call← Cal∪ ENUMBADCARTWHEELS((ZC0, δC0, δρ), R, R*−D, D)
8: end for 

9: return Call 

Algorithm A.9.21 enumBadCartwheels((ZC0, δ−, δ+ρ), R, R*−D, D) - Lemma 8.1
Input: The set of rules R, the set of combined rules R*−D, the set of reducible configurations D.
Output: The set of free cartwheels with limited degrees and tail ranges (Zc, δC, δ) such that the center 
degree d is in {7,8,9,10, 11} and at least one (ZC, δC) ∈ (ZC, δC, δC) is bad.
1: Cd ← FIXIRULES((ZC0, δ− , δCn), R, R*−D, D)

2: C ← FiXOuTRULeS(Cd, R, R*−D, D)

3: for all(( , δc, δC), {Rj }j=1) ∈C do 

4:C← UPPERBoUNDOFCHARGE((ZC, δC, δC), {R}j=1, R, R*−D)

5:d ← δC(v), where v is the center of ZC.

6:center_darts ← CENTERDARTsByDeGREE((ZC, δC, δ))

7:assert C = 0

8:assert d = 7 or d = 8

9:assert |center_darts[7]| + |center_darts[8]| + |center_darts[9]| > 0
10: end for 

11: C′ ← {(ZC, δC, δC) | ((ZC, δC, δC), {R}j=1) ∈ C}

12: return C ′

Algorithm A.9.22 centerDartsByDegree((ZC, δC , δ))

Input: A free cartwheel (ZC, δC, δ).

Output: The array of darts so that the d-th array represents all the center darts whose tail has degree 
d.

1: center_darts ← the array of size 10

2: for all e ← each dart whose head is the center v in cyclic order do 
3:d ← δC(head(rev(e))> The values for δC, δC are the same.
4:center_darts[d].push_back(e)

5: end for 

6: return center_darts 

Lemma A.3. The assertions in Lines 7, 8, and 9 of Algorithm A.9.21 always hold for all inputs in Algorithm A.9.20.



### A.10Free combinations of free cartwheels 

In this section, we provide the pseudocodes corresponding to the algorithms described in Section 11.3.We use the deleteDegreeFromKto9 routine to convert the set of free cartwheels $\mathcal{C}_{\mathsf{a}||}$ . To prove Lemma 8.3, we convert $\mathcal{C}_{\mathsf{a}||}$ by calling deleteDegreeFromKto9 with $k=9$ .Furthermore, to prove Lemma 8.5,we convert the resulting set by calling deleteDegreeFromKto9 with $k=8$ 

Note that, for every free cartwheel $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ in $\mathcal{C}_{\mathsf{a}||}$ , the center v has a fixed degree $(\mathrm{i.e.,}\delta_{C}^{-}(v)=$ $\delta_{C}^{+}(v))$ ). Each neighbor of the center also has a fixed degree.



Algorithm A.10.1 deleteDegreeFromKTo9(C, k)

Input: A set of free cartwheels C, an positive integer k ≤ 9.

Output: The set of free cartwheels obtained from C by deleting free cartwheels containing vertices of 
fixed degree k and updating degree range [k −1,9] to fixed degree k − 1.
1: C′i∞

2: for all (ZC, δC , δC) ∈ C do 

3:remove ← false 

4:for all v ∈ V(ZC) do 

5:if δC(v) = δC(v) = k then 

6:remove ←true 

7:break 

8:else if δC(v) = k −1 and δC(v) = 9 then 
9:δC (v) ← k − 1

10:end if 

11:end for 

12:if remove = false then 

13:cC′cid← C c ∪ {(ZC, δC , δ)}

14:end if 

15: end for 

16: return C′

The combineEachCartwheel routine combines a given pseudo-configuration by identifying e with each center dart ec  of $(Z^{\prime},\delta^{\prime-},\delta^{\prime+})$ ∈C that are not blocked by an input configuration set K. Note that the input K is D or $\bar{\mathcal{D}}\cup\{T_{7^{3}}\}$ .The latter set is necessary to handle Lemma 8.6. The combineEachCartwheelTwice routine combines two free cartwheels in C by calling the combineEachCartwheel subroutine twice.

Algorithm A.10.2 combineEachCartwheel((Z, δ−, δ+), e, C, K)

Input: A pseudo-configuration (Z, δ−, δ+) with a specified dart e, a set of cartwheels C, a set of config 
urations K.

Output: The set of all pseudo-configurations obtained by combining (Z, δ−, δ+) and (Z′, δ′−, δ′+) ∈ C 
by identifying e with a center dart e′ of (Z′, δ′−, δ′+), and not blocked by K with a homomorphism 
from Z to it.

1: Z←

2: for all (Z′, δ′−, δ′+) ∈ C do 

3:for all e′ ← the dart whose head is the center v of (Z′, δ′−, δ′+) do 
4:Z* ← FREEHOMOMORPHISMCONFIGURATION((Z, δ−, δ+) ∪ (Z′, δ′−, δ′+), {(e, e′)})
5:for all ((Z*, δ*−, δ*+), φ*) ∈ Z* do 

6:c* ←an arbitrary vertex in Z*

7:if BLOCKEDBYREDUCIBLECONFIGURATION((Z*,δ*−, δ*+), c*, ) = true then 
8:continue 

9:end if 

10:Z←Z∪{((Z*,δ*−,δ*+), Z)}

11:end for 

12:end for 

13: end for 

14: return Z 

Algorithm A.10.3 combineEachCartwheelTwice((Z, δ−, δ+), e1, e2, C, K)

Input: A pseudo-configuration (Z, δ−, δ+) with two specified darts e1, e2, a set of cartwheels C, a set of 
configurations K.

Output:The set of pseudo-configurations combining(Z, δ−, δ+) and 
(Zc, δ′−, δ′+), (Z", δ"−, δ"′+) ∈ C by identifying e1 with a center dart of (Z′, δ′−, δ′+), e2 with 
a center dart of (Z", δ"−, δ"+), and not blocked by K with a homomorphism from Z to it.
1: Z* ← COMBINEEACHCARTWHEEL((Z, δ−, δ+), e1, C, D)

2: Z**←∅

3:forall((Z*δ*-,δ+), φZ∈Z*d 

4:for all((Z**,**-**+),**)∈COMBINEEACHCARTHEEL((Zδ*,δ*+), φZ(e2),,)d 
5:Z**←Z**{((Z***-**+)，*}

6:end for 

7:end for 

8: return Z**

#### A.10.1 A vertex of degree 8

The main routine to check Lemma 8.3 is checkDeg8 in Algorithm A.10.4. As explained in Section 11.3,we have a lemma below. Recall that in Lemma 8.3 (ii), we require that two neighbors of degree 7 are as close as possible in the successor order. Thus, in the check787 routine in Algorithm A.10.7, we calculate the minimum distance of the successor order, and only check pairs of neighbors satisfying this minimum distance.



Algorithm A.10.4 checkDeg8(Call, D) - Lemma 8.3
Input: The set of free cartwheels all, the set of configurations D.

1: C ← DELETEDEGREEFROMKTO9(Call, 9)

2: for all (ZC, δC, δC) ∈ C in parallel do 

3:v ← the center of ZC 

4:if δC(v) = 8 thn > δC(v) = δC(v) trivially holds.
5:center_darts ← CENTERDARTsByDeGREE((ZC, δC, δ+))

6:if |center_darts[8]| > 0 then 

7:CHECK88((ZC, δ−, δ ), center_darts[8], C, D) Lemma 8.3(i)
8:else if |center_darts[7]] = 1 then 

9:CHECK87((ZC, δC, δ+), center_darts[7], C, D)> Lemma 8.3(ii)
10:else if |center_darts[7]] > 1 then 

11:CHECK787((ZC, δC, δ), center_darts[7], C, D)> Lemma 8.3(iii)
12:end if 

13:end if 

14: end for 


<div style="text-align: center;"><html><body><table border="1"><tr><td colspan="3"></td></tr><tr><td>Algorithm A.10.5 check88</td><td>,darts8, C, D) - Lemma 8.3(i) $((Z_{C},\delta_{C}^{-},\delta_{C}^{+})$</td><td></td></tr><tr><td>Input: A free cartwheel</td><td></td><td></td></tr><tr><td>1: for all e ← each dart in darts8 do</td><td>2: assert CoMBINEEACHCARTWHEEL((Z, δ−, δ+), rev(e), C, D) = ∅</td><td>3: end for</td></tr></table></body></html></div>


$$(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$$

$$, darts7 is the set of center darts in Z_{C} where the tail has degree $$

$$((Z_{C},\delta_{C}^{-},\delta_{C}^{+}),\mathit{r e v}(e),\mathcal{C},\bar{\mathcal{D}})=\varnothing $$

Algorithm A.10.7 check787((ZC, δC , δC), darts7, C, D) - Lemma 8.3(ii)

Input: A free cartwheel (Zc, δC, δC), darts7 is the set of center darts in ZC where the tail has degre 
7, a set of free cartwheels C, the set of configurations D.

1:min_dist←8

2: dist ← an array of size darts7 filled with zeros 
3: for all i ←{0,. . . , |darts7− 1} do 

4:e1 ← darts7[i]

5:e2 ← darts7[0] if i = |darts7 −1 otherwise darts7[i + 1]

6:while e1 (c e2 do 

7:e1 ← succ(e1)

8:dist[i] ← dist[i] + 1

9:end while 

10:min_dist ← min(min_dist,dist[i])

11: end for 

12: for alli ←{0,. . .,|darts7 − 1} do 

13:if dist[i] > min_dist then 

14:continue 

15:end if 

16:e1 ← darts7[i]

17:e2 ← darts7[0] if i = |darts7| −1 otherwise darts7[i + 1]

18:Z** ← COMBINEEACHCARTWHEELTwiCE((ZC, δC , δC), rev(e1), rev(e2), C, D)
19:for all ((Z**,δ**-, δ**+)), ϕZC **←Z** do 

20:C**(v), where v is the center of ZC 
21:assert CONTAINX((Z**,**-, δ**+), c**)

22:end for 

23: end for 

Algorithm A.10.8 containX((Z, δ−, δ+), v)

Input: A pseudo-configuration (Z, δ−, δ+) with a distinguished vertex c.

Output: true if (Z,δ−,δ+) contains X such that v corresponds to the central vertex of degree 8 in X 
(See Figure 12).

1: (X, δx) ← the configuration X 

2: ez ← any dart whose head is v in Z.

3: ex ← any dart whose head is the central vertex of degree 8 in X.

4: for all i ∈ {0, . . . ,7} do 

5:if HOMOMORPHISM((X, δX, δX), eX, (Z, δ−, δ+), eZ, ginclude) c null then 
6:return true 

7:end if 

8:eX ← succ(ex)

9: end for 

10: return false 

Lemma A.4. The assertions in Algorithm A.10.5, A.10.6, and A.10.7 always hold.

#### A.10.2 Maximal degree 7

The main routine to check Lemma 8.5 is check7triangle in Algorithm A.10.9. As explained in Section 11.3, we have a lemma below.



Algorithm A.10.9 check7triangle(Call, D) - Lemma 8.5
Input: The set of free cartwheels Call, the set of configurations D.

1: C ← DELETEDEGREEFROMKTO9(Call, 9)

2: C ← DELETEDEGREEFROMKTO9(C, 8)

3: for all (Zc, δC, δC) ∈ C in parallel do 

4:v ← the center of ZC 

5:for all e ← each dart whose head is v in Zc in the cycic order do 
6:f ← succ(e)

7:ve ← head(rev(e))

8:vf ← head(rev(f ))

9:if δC(ve) = 7 and δC(vf) = 7 then 

10:assert cOMBINEEACHCARTWHEELTwicE((ZC, δC, δC), rev(e), rev(f), C, D) = ∅
11:end if 

12:end for 

13: end for 

Lemma A.5. The assertions in Algorithm A.10.9 always hold.

The main routine to check Lemma 8.6 is checkDeg7 in Algorithm A.10.10.

Algorithm A.10.10 checkDeg7(Call, D) - Lemma 8.6
Input: The set of free cartwheels Call, the set of configurations D.

1: C ← DELETEDEGREEFROMKTO9(Call, 9)

2: C ← DELETEDEGREEFROMKTO9(C, 8)

3: C ← all the free cartwheels in C that are not blocked by T73
4: for all (Zc, δC, δC) ∈ C in parallel do 

5:v ← the center of ZC ▷ δC(v) = δC(v) = 7 holds.
6:center_darts ← CENTERDARTsByDeGREE((ZC, δC, δ+))

7:if |center_darts[7]] = 1 then 

8:CHECK77((ZC, δC, δC), center_darts[7], C, D ∪ {T73}) Lemma 8.6 (i)
9:else if |center_darts[7]| > 1 then 

10:CHECK777((ZC, δC, δC), center_darts[7], C, D ∪ {T73})> Lemma 8.6 (ii)
11:end if 

12: end for 

$$(Z_{C},\delta_{C}^{-},\delta_{C}^{+}) ,darts7 is the set of center darts in where the tail has degree $$

$$\bar{\mathcal{D}}\cup\{T_{7^{3}}\}$$

$$,darts7 is the set of center darts in Z_{C} where the tail has degree $$

Input: A free cartwheel $(Z_{C},\delta_{C}^{-},\delta_{C}^{+})$ 1, darts7 is the set of center darts in $Z_{C}$ where the tail has degree 
7, a set of free cartwheels C, the set of configurations $\bar{\mathcal{D}}\cup\{T_{7^{3}}\}$ 

1: for all i ∈ {0, . . . ,|darts7| − 1} do 

2:e1 ← darts7[i]

3:for all j ∈ {0, . . . ,i − 1} do 

4:e2 ← darts7[]

5:assert COMBiNEEACHCARTwHEELTwicE((ZC, δC , δC), rev(e1)), rev(e2), C, D ∪ {T73}) = ∅
6:end for 

7: end for 

Lemma A.6. The assertions in Algorithm A.10.11 and A.10.12 always hold.

