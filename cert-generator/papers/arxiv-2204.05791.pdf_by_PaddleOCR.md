# Square coloring planar graphs with automatic discharging*

Nicolas Bousquet2, Quentin Deschamps2, Lucas de Meyer1, and Théo Pierron2

1 Département Informatique, ENS Rennes 2 Univ. Lyon, Université Lyon 1, LIRIS UMR CNRS 5205, F-69621, Lyon, France 

April 13, 2022

## Abstract 

The discharging method is a powerful proof technique, especially for graph coloring problems. Its major downside is that it often requires lengthy case analyses, which are sometimes given to a computer for verification. However, it is much less common to use a computer to actively look for a discharging proof. In this paper, we use a Linear Programming approach to automatically look for a discharging proof. While our system is not entirely autonomous, we manage to make some progress towards Wegner's conjecture for distance-2 coloring of planar graphs, by showing that 12colors are sufi cient to color at distance 2 every planar graph with maximum degree 4.

## 1 Introduction 

The Four Color Theorem, stating that every planar map can be colored with 4 colors in such a way that no adjacent regions receive similar colors, is famous for having one of the first computer assisted proofs. Even if this breakthrough from [2] encountered some philosophical opposition about the nature of proofs, using computers to prove mathematical statements became more and more popular in the last decades. In particular, many researchers followed the steps of Appel and Haken and used computed-aided proofs with the so-called discharging method, but also in various fields of mathematics and computer science such as complex analysis [23], geometry [5, 15, 22],game theory 26], logic 12] and, combinatorics 20,19, 24, 29] just to cite a few.

Most of these results make great use of the ability of computers to perform efficiently some computations, in particular exhaustive search and checks, much quicker than a human (and probably more reliably). Therefore, it is not surprising that many computer assisted proofs rely on such mechanics (either directly or using arguments that permit to reduce the proof to the study of finitely many cases), see [2, 20, 22, 24, 26, 29]. Broadly speaking, for these results,the authors prove that the statement can be reduced to checking finitely many cases and then design an ad hoc program that goes through all the required cases (often using symmetries to consider only a reasonable amount of cases).



Another way to use computers to build proofs consists in using enumeration, whose goal is to generate efficiently all possible structures (such as graphs) with specific properties. On a first hand, it permits to test some conjectures on small graphs and to discard many false statements,see e.g. [6,7]. On the other hand, one can also ask the computer to generate graphs with specific properties, which can be then used by the human as gadgets to build counterexamples (see e.g. [8]) or hardness reductions (see e.g. [25]). Again, in all these examples, most of the proof 

is still done by the human, who has to find the desirable properties, identify good patterns in the graphs output by the computer, and combine them in a suitable way. The computer is thus limited to an oracle whose power is to output quite naively some constructions, without strong warranty that they will be of any use. Some other ways to use computers have been introduced,by translating the original problem into instances of other problems such as SAT [5, 19], linear programming [15] or semi-definite programming [14, 27]. A last family of computer assisted proofs contains the ones obtained using proof assistants such as Coq. In that case, the computer work consists only in helping to check step by step a mathematical proof, and to make the writing of such a proof more comfortable.



Automatic discharging proofs. Our goal in this paper is to obtain discharging proofs using a computer. The discharging method is a very useful tool in graph theory, especially to prove coloring results on sparse classes of graphs. While powerful, this method has a major downside of often requiring lengthy case analyses. Therefore, it is not surprising that computers are used to automatically go through all the cases, see for example [16, 3]. However, in all these cases,the computer only has a passive role: the formalization of the problem and the structure of the proof is provided by the human while the computer is only used to check/generate all the cases.The examples where the human gives the statement to prove and where the machine then plays an active role in the proof construction are, as far as we know, much rarer. One can think of [12],where the computer is used to search for a proof by generating consequences of the axioms until it reaches the sought conclusion.



Regarding the discharging method, we would like to obtain a system that, after a small modelization step performed by the human, would be able to completely generate the proof by itself, instead of just checking some case analysis. Such a system has already been used,for example in [13, 18], but the underlying generative programs are not formally discussed nor published (only checkers are provided). In this paper, our main contribution consists in presenting such a program, that uses Linear Programming to construct a discharging argument and making our code available online. In particular our program gives an automatic way to find discharging rules, which is left open in [30] and considered as"a big step forward in the field of automatic proofs for planar graphs". Moreover, our approach is generic, in the sense that it can be reused for many types of problems or graph classes.



A formal description of discharging proofs and our method is provided in Section 3. From a high level perspective, our program will, at every step, either find a set of discharging rules ensuring that the result holds or output a set of substructures called configurations. When the second option occurs, the human (with the help of a second independent algorithm in this work)has to prove that one of configurations can be "reduced" (this will be formally defined later).We can then re-use our system by taking into account the reducibility of new configurations.We repeat this back and forth process until the system stabilizes. When stabilization is reached,either we get a full discharging proof, or we cannot reduce any output configuration (and we have to rethink our modeling).



A rather similar system has been used in another context in [28]for studying identifying codes in grids, except that the process is one-shot: the author simply model his problem into a Linear Program and does not use a back-and-forth procedure.



In [21], the authors very recently provided a computer assisted discharging proof. Their program allows, once a set of rules is given, to generate the configurations to reduce. The main difference with our process is that determining a suitable set of rules is done by the human in their case while this step is automatic in our approach.



While our system is not yet completely autonomous (since it needs the intervention of a human at the end of every round of our algorithm), we believe it is a first step towards a fully 

automated discharging prover, that would be able (with enough computing power) to reprove many discharging results from the literature. We discuss possible further works to reach that goal in conclusion.



Our results. As a proof of concept, we use our system to improve the best known result of the conjecture of Wegner on distance-2 chromatic number of planar graphs of maximum degree 4. A distance-2 coloring of a graph G is an assignment of colors to the vertices of G such that no two vertices within distance at most 2 receive the same color. The minimum number of colors required for such a coloring to exist is denoted by x2(G). This is equivalent to a (standard)coloring of the graph $G^{2}$ , obtained from G by adding edges between vertices with a common neighbor. Wegner's conjecture states an upper bound on $\chi_{2}(G)$ depending on the maximum degree $\Delta(G)$ 



Conjecture 1.1 (Wegner [32]). Every planar graph G with maximum degree ∆ satisfies:

$$\chi_{2}(G)\leqslant\left\{\begin{array}{l l}{7}&{\mathit{i f}\:\Delta=3,}\\ {\Delta+5}&{\mathit{i f}\:4\leqslant\Delta\leqslant7,}\\ {\lfloor\frac{3\Delta}{2}\rfloor+1}&{\mathit{i f}\:\Delta\geqslant8.}\end{array}\right.$$

Despite many partial results, only the case $\Delta=3$ has been proven [31]. The conjecture is also known to be asymptotically true (and tight) for large values of ∆ [17, 1]. For a up-to-date overview of the best values depending on ∆, we refer the reader to [4].

In this paper, we actually focus on the case $\Delta=4$ . In that case, a greedy procedure shows that 17 colors always suffice. Brooks' theorem brings down this bound to 16 unless we consider a graph with 17 vertices and diameter 2, but this cannot hold for a planar graph. This result can again be improved to 15 by a result from [10]. The bound was then brought down successively to 14 and 13 in [9, 33]. We pursue this line of work by showing the following:

Theorem 1.2. Every planar graph G of maximum degree 4 satisfies $\chi_{2}(G)\leqslant12$ 

## 2 Preliminaries 

Given a graph G, we denote by V(G) and E(G) its vertex set and edge set, respectively. Note that the graphs we consider do not contain any loop or parallel edges. A graph G is planar if its vertices and edges can be embedded in the plane in such a way no edges cross except maybe on vertices when they have this vertex as a common endpoint. When such an embedding is fixed,we denote by F(G) the set of faces of G.



Let $v\in V(G)$ 1. We denote by $N_{G}(v)$ the neighborhood of v in G, i.e. the set of vertices adjacent to v. The degree $\deg_{G}(v)$ of v is $|N_{G}(v)|$ . We extend this notion to faces by defining degG(f) as the number of edges incident to f, counted with multiplicity.

For an integer d, a vertex is said to be a d-vertex (respectively, a d−-vertex, a d+-vertex)if its degree is equal to d (resp., at most d, at least d). Likewise, a face is said to be a d-face (resp., ε$\mathrm{~a~}d^{-}\mathit{-f a c e},\mathrm{~a~}d^{+}\mathit{-f a c e})$ if its degree is equal to d (resp., at most d, at least d).

Let $X\subseteq V(G)$ . We denote by $G[X]$ the subgraph induced by the set of vertices X. The graph obtained from G by removing a vertex v and its incident edges is denoted by $G-v$ . Note that $G{-}v{=}G[V\backslash v]$ . Let u, v in V. By $G+u v$ , we denote the graph $G^{\prime}$ such that $V(G^{\prime})=V(G)$ and $E(G^{\prime})=E(G)\cup\{u v\}$ ·,i.e., the graph obtained from G by adding an edge between u and v if it does not already exist.



We end this section with coloring-related definitions. A partial distance-2 coloring on a set of vertices X of a graph G is a coloring of $G[X]$ such that every pair of vertices at distance 2 in G are colored diferently. In particular, when $X=V(G)$ ,a partial coloring is a coloring.

For each $v\in V(G)$ ,, let $L(v)$ be a finite list of colors. We say that G is L-choosable if one can find a coloring of G where each vertex v receives a color from $L(v)$ 1.Note that when all the lists are equal, we recover the standard notion of coloring. Let $\ell:V(G)\mapsto\mathbb{N}$ bea function.We say that G is l-choosable if, for any assignment of lists of colors $v\mapsto L(v)$ with $|L(v)|=\ell(v)$ ,G is L-choosable.



## 3 Overview of the proof 

The discharging method is a widely used proof technique, especially suited for obtaining results of the form "every graph from the class F satisfies some property II" (see [11] for a survey on the discharging method). Usually, F is a class of sparse graphs. In our case, F is the class of planar graphs of maximum degree 4, and I is the property $\chi_{2}(G)\leqslant12$ 

We first consider the structure of the graphs in F to show that G must contain some patterns (usually partially induced subgraphs with degree conditions) called configurations (we say that the set of configurations is unavoidable). To this end, we use a standard method called discharging. It consists in double counting some suitable quantity defined on a graph $G\in\mathcal{F}$ . More precisely, we give some charges to some elements of G (usually vertices and faces) such that the total charge, i.e., the sum of all the charges, is negative. We then redistribute the charges in G to other vertices and faces (while preserving the total charge) with some discharging rules. We then show that if some graph G does not contain any configuration from our set of configurations, the final charge of each vertex and face of G is non-negative. Since the initial total charge is negative and we keep charge when discharging, we obtain that our set of configurations is unavoidable.



We then have to show that our set of unvoidable configurations are reducible. Informally, it means that, for every graph $G\in{\mathcal{F}}$ containing one of them, one can construct a smaller graph H such that if H has a valid coloring, then so does G. Proving that all our configurations are reducible ends the proof. Indeed, consider a smallest counterexample to the sought result, i.e.a graph $G\in{\mathcal{F}}$ such that $\chi_{2}(G)>12$ with minimum number of edges and vertices. It must then contain one of our configurations, which is reducible. This means that we can find a graph H smaller than G, which would still be a counterexample (otherwise there would be a valid coloring for H and we could extend it to G). This contradicts the minimality of G and shows that G cannot exist.



We propose two algorithms that will automatize some parts of both steps. For the discharging part, our algorithm, which is the main contribution of this paper, aims at finding an unavoidable set of configurations. More precisely, it tries to find some discharging rules using a Linear Program we will outline in Section 4. Either our algorithm proves that such rules exist or will provide a list of configurations such that at least one of them has to be reduced to be able to reach a contradiction.



As a counterpart to this program, we need to test whether the obtained configurations are reducible. We present in Section 5 an algorithm that permits to reduce configurations. This algorithm is an heuristic whose goal consists in trying to prove that a graph is list-colorable.Our heuristic permits to keep a good balance between efficiency and quality (finding an efficient algorithm is hopeless since the problem is NP-complete).



Note that the two programs are not run sequentially: we actually go back and forth between them until we reach some kind of stabilization. Essentially, when our first algorithm outputs a list of candidate of unavoidable configurations, our second algorithm tries to reduce at least one of them. We repeat this process until we converge (see Section 4.3 for more details).

In the following, we denote by G a graph from F with $\chi_{2}(G)>12$ which minimizes $(|V(G)|,|E(G)|)$ and we fix an arbitrary embedding of G. We first reduce some technical configurations to ensure 

that our process and upcoming proofs are sound. This includes connectivity issues and vertices of degree at most 2. In particular, we will assume in the following sections that all our graphs are 2-connected and have minimum degree 3.



#### Lemma 3.1. The qraph G is 2-connected

Proof. Note that G is connected, otherwise, some connected component of G would be a smaller counterexample than G. Assume now that G contains a cut vertex v, and denote by C be the vertex set of a component of $G-v$ .Note that $G_{1}=G-C\in\mathcal{F}$ and $G_{2}=G[C\cup\{v\}]\in\mathcal{F}$ Assume that they admit distance-2 12-colorings, respectively α1 and α2.

We can permute the colors of α1 in such a way $\alpha_{1}(v)=\alpha_{2}(v)$ and $\alpha_{1}(N_{G_{1}}(v))\cap\alpha_{2}(N_{G_{2}}(v))=$ . Now the union of $\alpha_{1}$ and α2 is a distance-2 12-coloring of G, which completes the proof.

The main consequence of this lemma is that for every integer d, the vertices incident to a d-face induce a cycle. In that case, we denote the face by $[v_{1},\ldots v_{d}]$ 

#### Lemma 3.2. The graph G has minimum degre 3

Proof. We only prove the result for 2-vertices, the other cases being straightforward. Assume that G contains a 2-vertex. Let $G^{\prime}$ be the graph obtained from G by adding an edge between the neighbors of v (if not already present) and removing v.



Note that $G^{\prime}\in\mathcal{F}$ . By minimality, G′ admits a distance-2 12-coloring α. Then α is a distance2 coloring of $G-v$ , and at most 8 colors are present within distance 2 from v. Therefore, there always exists an available color to extend α to v.□

## 4 Unavoidable set of configurations 

### 4.1 Encoding rules as a Linear Program 

To find the discharging rules and the corresponding set of unavoidable configurations, we implement an algorithm based on linear programming. This algorithm, given a set of configurations C, returns, if it exists, a set of discharging rules that ensures that the final charge of every face and vertex not appearing in a configuration in C is non-negative. If this set does not exist.then the set of forbidden configurations must be updated and the algorithm will give us new configurations, some of them having to be reduced and added to our set C.

We encode some discharging rules using the variables of a Linear Program to represent the amount of charge displaced. We encode the fact that the final charges are non-negative in the constraints of the program. There exists infinitely many ways to transfer rules from vertices/faces to other vertices/faces. In this paper, we focus on so-called local discharging rules where charge is transferred locally to close vertices and faces. In order to avoid combinatorial blow up, we will actually assume that we transfer charge only to adjacent vertices or faces. One can indeed consider more general rules but have to pay a price in terms of running time. Note that most of the statements using the discharging method only use this type of rules. Also note that it does not reduce the problem into a finite problem since there might exist infinitely many types of neighborhoods, and the charges are real numbers.



Initial charges. Our initial charge distribution is given as follows: each vertex and facex receives $\deg(x)-\alpha$ ,where α is a variable of our linear program we want to maximize. The constraints of the Linear Program will depend on a set of configuration C that will be formally defined later. Informally speaking, the set C will correspond to the list of reducible configurations which cannot appear in a minimal counter-example. So, for each configuration of C, we will be able to remove some constraints in the Linear Program.



Theorem 4.1. Let P be the linear program created from a set C of configurations, and $\alpha^{*}$ be the optimal value of α in P. Then there exists a set of discharging rules such that, when applied to any graph $G\in{\mathcal{F}}$ avoidinq C, all vertices and faces x end with non-negative weight if their initial weight was $\deg_{G}(x)-\alpha^{*}$ 



One may consider α as an informal measurement of how far we are from obtaining a proof.For planar graphs, if we find a set C of reducible configurations such that $\alpha\geqslant4$ , we know that the total charge is negative because of the following equality (derived from Euler's formula).

$$\sum_{x\in V(G)\cup F(G)}(\deg(x)-4)=-8$$

Assuming that Theorem 4.1 holds, we reach a contradiction by applying it to our minimal counterexample G.



The end of this section is thus devoted to defining the Linear Program so that Theorem 4.1holds.



Variables of the linear program. We need some definitions on the adjacencies of faces and vertices. An edge uv is incident to a face f if uv is an edge of the border of the face. A face f is edge-adjacent to a face fif there is an edge uv called common edge such that uv is incidet to f and f′ (see Figure 1 (c)). A face f is vertex-adjacent to a face f′if there is a unique vertex v called common vertex such that v is incident to f and f′ (see Figure 1 (b)). A face f is adjacent to a face fif  is vertex-adjacent or edge-adjacent to f′. A face  is adjacent to a vertex v if v is incident to f.



We will allow the following three types of discharging rules, where $d\geqslant5,(\ell,r,\ell^{\prime},r^{\prime})\in\mathbb{N}_{\geqslant3}^{4};$ 

• A d-face x transfers to each incident 3-vertex y a charge $\omega_{d,\ell,3v,r}$ if y is also incident to an l-face and a r-face (see Figure 1(a)).



•A d-face x transfers to each vertex-adjacent 3-face y a charge $\omega_{d,\ell,3,r}$ .if there are a l-face edge-adjacent to x and y, and also a r-face edge-adjacent to x and y (see Figure 1(b)).

• A d-face x transfers to each edge-adjacent 3-face a charge $\omega_{d,\ell,\ell^{\prime},3,r^{\prime},r}$ if x and y have the common 4-vertices u and v such that, u is incident to a l-face edge-adjacent to x and a -face vertex-adjacent to x, and v is incident to a r-face edge-adjacent to x and a r-face vertex-adjacent to x (see Figure 1(c)).



<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//bf92126c-09f7-4ce9-9246-8749c293681f/markdown_0/imgs/img_in_image_box_312_1107_881_1355.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A23%3A15Z%2F-1%2F%2F6d724676c16722cf41dbad0c6d995008243d7e410f1a997d4fd275b98ad445f2" alt="Image" width="47%" /></div>


<div style="text-align: center;">Figure 1: The three types of discharging rules.</div>


We also define the opposite rules that tell how much charge a 3-face or a 3-vertex receives according to the previous rules. Thus, we define the charges $\omega_{3v,r,d,\ell}=-\omega_{d,\ell,3v,r}$ .that a 3-vertex receives from an incident d-face, the charges $\omega_{3,r,d,\ell}=-\omega_{d,\ell,3,r}$ .that a 3-face receives from a vertex-adjacent d-face and the charges $\omega_{3,r^{\prime},r,d,\ell,\ell^{\prime}}=-\omega_{d,\ell,\ell^{\prime},3,r^{\prime},r}$ .that a 3-face receives from an edge-adjacent d-face. Note that, by the definition, the functions $(\omega_{i})_{i\in I}$ are symmetric in a sense that:$\omega_{d,\ell,d^{\prime},r}=\omega_{d,r,d^{\prime},\ell}$ and $\omega_{d,\ell,\ell^{\prime},d^{\prime},r^{\prime},r}=\omega_{d,r,r^{\prime},d^{\prime},\ell^{\prime},\ell}$ 



To each of these rules $(\omega_{i})_{i\in I}$ , we associate a variable of our Linear Program, so that a solution to the Linear Program will assign to each rule the amount of charge it transfers.

Constraints of the Linear Program Now we have the variables of the Linear Program, let us explain what are the constraints. We basically want that, at the end of the procedure, all the vertices and faces have a non negative charge.



In order to understand how the charge is modified around a vertex, we need to know the configuration of the faces and vertices around it. A confiquration around a d-face $f=[f_{1},\ldots,f_{d}]$ (see Figure 2) is a cyclic ordering.$[d_{i}]_{i\leqslant2d}\in(\{3v\}\cup\mathbb{N}_{\geqslant3})^{2d}$ such that, for every $1\leqslant i\leqslant d;$ 

•if vi is a 3-vertex,$d_{2i+1}=3v$ 

 if $v_{i}$ is a 4-vertex, the face vertex-adjacent to f with the common vertex $v_{i}$ is a $d_{2i+1}\mathrm{-f a c e}$ 

• the face edge-adjacent to f with the common edge $v_{i}v_{i+1}$ isa $d_{2i}$ -face.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//474ecd50-01f6-40b4-b050-bb47a8b36955/markdown_0/imgs/img_in_image_box_266_753_915_1012.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A16%3A58Z%2F-1%2F%2Ff9268b318e948c1fa642553b2fc4a290beba5c466391b1e1895d1cf13587cd0b" alt="Image" width="54%" /></div>


<div style="text-align: center;">Figure 2: Example of a configuration around a 5-face </div>


A configuration around a 3-vertex v is the triple of integers corresponding to the degrees of the faces incident to v.



Let us now explain what will be the constraints of our Linear Program. The goal of the proof is to transfer charges in order to get a non-negative final charge for every face and every vertex outside of configurations in C. Thus, the charge transferred $(\omega_{i})_{i\in I}$ must satisfy the following constraints.



Let f be a face of degree d. For each configuration $[d_{i}]_{i\leqslant2d}$ around f, we can construct the set of variables $I([d_{i}]_{i\leqslant2d})\subseteq I$ that will be applied on f. In order to have a non-negative final charge for f given an initial charge $d-\alpha$ , the charges transferred $(w_{i})_{i\in I}$ must verify that, for every possible configuration, we have:

$$(d-\alpha)-\sum_{i\in I([d_i]_{i\leqslant2d})}\omega_i\geqslant0\quad(\star)$$

Likewise, the constraint on a configuration around a 3-vertex is of the form:

$$(3-\alpha)-\sum_{i\in I([d_i]_{i\leqslant3})}\omega_i\geqslant0\quad(\star\star)$$

Note that the constraints () and (**) only depend to the configurations represented by a cycle of the form $[d_{i}]$ and thus the constraints are well-defined. Observe also that there is no constraint associated with vertices of degree at most 2, or 4. The former are reducible by Lemma 3.2. The latter are actually not affected by our rules: no charge is taken nor given to them (so that when $\alpha=4$ :,their initial and final charge is 0).



### 4.2 Trimming the Linear Program 

The current encoding ensures that Theorem 4.1 holds. However, in its current state, our linear program contains infinitely many variables and configurations, which is obviously problematic.We will therefore trim it to obtain a finite program that will be enough to still get a weaker version of Theorem 4.1 (by adding some hypothesis on the set C of configurations). At the end of this operation, we get a finite linear program whose solutions are solutions of the initial one.However, the converse is not necessarily true: some proof power is lost, and the harsher the trimming, the weaker our system will be. So, for the trimming, we have to find the balance between relevant information to get a proof and number of variables and constraints (and then running time). In what follows, we explain how we can trim the LP to get a proof of Theorem 1.2,it might be slightly different if we want to prove other statements.



The trimming is twofold. First, we reduce the number of variables. We do so by not considering the exact length of faces as long as they are larger than some threshold. Increasing the threshold increases the proof power of the technique, to the price of the running time. In our case, we fix the threshold to six, meaning that we do not distinguish hexagons from heptagons,octagons, etc. More precisely, when considering the variables $\omega_{d,\ell,3v,r},\omega_{d,\ell,3,r},\omega_{d,\ell,\ell^{\prime},3,r^{\prime},r}$ we now assume that $d\in\{5,6^{+}\}$ and $(\ell,r,\ell^{\prime},r^{\prime})\in\{3,4,5,6^{+}\}^{4}$ , so that our linear program now has finitely many variables.



We then reduce the number of constraints. Since the rules we consider are local (in the sense they only consider incident faces and vertices of a face or a 3-vertex), note that there are at most $4^{3}$ configurations to consider for a 3-vertex and, for each $d\geqslant3$ ,at most $5^{2d}$ of them for a d-face. Therefore, the only reason for which we get infinitely many constraints is that d can take any value greater than 2.



To solve this, we end this section by proving that only six properties imply that the final charge of 6+-faces is non-negative, provided we reduce some finite set $\mathcal{C}_{6^{+}}$ of configurations. This allows us to replace all the constraints for faces of size at least 6 by setting the value of some variables of our Linear Program and reducing some set $\mathcal{C}_{6^{+}}$ of configurations.

We define the six discharging rules T on 6+-faces as follows:

T1 A $6^{+}.$ -face gives charge $\frac{2}{3}$ to each incident 3-vertex 

T2 A6+-face f gives charge $\frac{2}{3}$ to each edge-adjacent 3-face x if there is a 3-face vertex-adjacent to f and edge-adjacent to x.



T3 A 6+-face f gives charge 

incident to two 4-faces.



T4 A 6+-face f gives charge $\frac{1}{3}$ to each edge-adjacent 3-face x if we are not in case T2 or T3.

T5 A6+-face f gives charge 1 to each vertex-adjacent 3-face x if there is a 4-face edge-adjacent to f and x.



T6 A 6+-face f gives O to each vertex-adjacent 3-face x such that T5 does not apply 

In other words, we fix some variables in our Linear Program, namely if $(\ell,r,\ell^{\prime},r^{\prime})\in\{3,4,5,6^{+}\}^{4}$ we set:

$$\begin{array}{r l}&{{\bf T1}\omega_{6^{+},\ell,3v,r}=\frac{2}{3}.}\\ &{{\bf T2}\omega_{6^{+},\ell^{\prime},\ell,3,3,r^{\prime}}=\omega_{6^{+},\ell^{\prime},3,3,3,r^{\prime}}=\omega_{6^{+},\ell^{\prime},3,3,r,r^{\prime}}=\frac{2}{3}.}\\ &{{\bf T3}\omega_{6^{+},\ell^{\prime},\ell,3,4,4}=\omega_{6^{+},4,4,3,r,r^{\prime}}=\frac{2}{3}.}\end{array}$$

T4 If (cc,)dci, (ci,  (ci,4) d , r′i)=i(,4),th 6,c′,,3,,ci 13

$$\begin{array}{r}{\omega_{6^{+},\ell,3,4}=\omega_{6^{+},4,3,r}=\frac{1}{3}.}\end{array}$$

T6 If $\ell\neq4$ $r\neq4$ ,then $\omega_{6^{+},\ell,3,r}=0$ 

We now prove that the main result of this section, namely that our trimming is correct.

Lemma 4.2. Assume the charges transferred $(\omega_{i})_{i\in I}$ satisfy T. There is a finite set of configurations $\mathcal{C}_{6^{-}}$ +such that for every graph not containing them, the final charge of every 6+-face is non-negative.



Assuming that Lemma 4.2 holds, we directly obtain Theorem 4.1 when we consider a set of configurations containing $\mathcal{C}_{6^{+}}$ . Indeed, our trimmed Linear Program satisfies T, which ensures that the rules we obtain yield non-negative weights on $6^{+}$ -faces. Moreover, the constraints corresponding to 5−-faces and 3-vertices stayed unchanged, hence these faces and vertices also end with non-negative weight. We end this section with the proof of Lemma 4.2.

Proof. Let f be a face of degree $d\geqslant6$ , with an initial charge of $d-4$ . We will analyse how much charge is lost by f when applying rules T1-T6. To this end, we will make the charge go through some intermediate stop before reaching its final destination. More precisely, we will restate the rules so that the charge goes through some edges of the boundary of f. Thus, f gives the charges to edges and then the edges will give the charges to the 3-faces and 3-vertices. This equivalent reformulation, quite standard in discharging proofs, permits to simplify the analysis of the charge leaving f.



Consider the different cases where the rules with positive charge are applied (see Figure 3):

• if f gives $\frac{2}{3}$ to an incident 3-vertex v by T1, we say that f gives $\frac{1}{3}$ to the two edges incident with v which are on the boundary of f.



•if f gives charge to an edge-incident 3-face x by T2-T4, we first give $\frac{1}{3}$ to their common edge e. If moreover T2 or T3 applies, we also split the remaining $\frac{1}{3}$ between the edges of f incident to e if their common endpoint satisfies the condition of the rule.

•if f gives charge to a vertex-incident 3-face by T5, let v be their common vertex and let y be the 4-face edge-incident to x and f. If f is vertex-incident to another 3-face sharing an edge with y, then f gives $\frac{1}{6}$ to each edge incident to f and v. Otherwise, it gives $\frac{1}{3}$ to its common edge with y.



Let $\mathcal{C}_{6^{+}}$ be the set of all structures leading to more than $\frac{1}{3}$ transiting through an edge. Note that the amount of charge transiting through an edge uv depends only on the configuration of 4−-faces incident to u and v. Therefore,$\mathcal{C}_{6^{+}}$ contains finitely many configurations.

Now, if no such configuration arises in $G$ ,then at most $\frac{\overset{\circ}{1}}{3}$ goes through each of the d edges.Therefore, the final charge of the face f is $\begin{array}{r}{d-4-\frac{d}{3}}\end{array}$ ,which is non-negative when $d\geqslant6$ . This concludes the proof.□

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//cf22354a-e7ae-4f70-8975-a4fdd4bbbf4b/markdown_0/imgs/img_in_image_box_213_143_962_589.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A16%3A51Z%2F-1%2F%2Fb5cbb47c6ef47c47c20893bf0ad77370a7ee8f0ce12d8a3ce0eb6da857aaeb3c" alt="Image" width="62%" /></div>


<div style="text-align: center;">Figure 3: Charge transfers from a 6+-face f to x passing by edges.</div>


We postpone the exact description of configurations in $\mathcal{C}_{6^{+}}$ to Section 5.4, where we show their reducibility (either manually or using our heuristic).



### 4.3 The final algorithm 

We now have all the ingredients to present our program. Let D be the set of all configurations around faces and 3-vertices represented by the cycles $[d_{i}]$ and let C be a set of forbidden configurations. For every configuration [di] of D, we have a constraint of the form () or (**). We solve the following linear program:

$$\begin{aligned}\max_{\alpha,\omega}\alpha\quad&subject to\\(d-\alpha)-\sum_{i\in I([d_i]_{i\leqslant2d})}\omega_i&\geqslant0\text{for}d\geqslant3\text{and}[d_i]_{i\leqslant2d}\in D\setminus\mathcal{C}\\(3-\alpha)-\sum_{i\in I([d_i]_{i\leqslant3})}\omega_i&\geqslant0\text{for}[d_i]_{i\leqslant3}\in D\setminus\mathcal{C}\end{aligned}$$

The linear program returns the maximum α and a set of charges $(\omega_{i})_{i\in I}$ such that the final charge of every face and vertex not in a configuration from C is non-negative after applying the rules with the charges $(\omega_{i})_{i\in I}$ 



If the maximum α is greater or equal to 4, then the constraints are in particular verified for $\alpha=4$ . This means that each vertex and face not appearing in a configuration from C ends with non-negative charge, even if the initial charges are $\deg(x)-4$ and the total charge is negative by Equation (1). We thus obtain that C is unavoidable, which ends the proof, provided that each configuration of C is reducible.



At the beginning, there is no chance that the linear program will output some α ≥ 4 since we have not set any constraint on our planar graph. So the maximum α given by our solver will be less than 4. So our Linear Program will output the maximum value of α we can obtain and for which extreme point of the polyhedron of the feasible region we can obtain it (an extreme point 

of a Linear Program being defined as the intersection of the constraints tight on this point). In particular, it ensures that if we want to improve the solution one of these constraints has to be removed.



Our algorithm returns this set of tight constraints, each of them corresponding to some configurations in D. Now, our goal is to prove that some of these configurations are reducible.If this is possible, we can remove the corresponding constraints from the linear program (the configurations are added in the set of reducible configurations C), which (hopefully) allows the maximum value of α to increase.



We now repeat the loop again and again until either we end up with $\alpha\geqslant4$ (and hence the theorem is proven), or we fail to prove that some configuration is reducible (which means the system has not enough expression power to prove the theorem, and a less harsh trimming has to be considered). To sum up, we represent on Figure 4 the behavior of our program.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//fe59bf09-ec8c-4a9d-8426-64211568711a/markdown_0/imgs/img_in_image_box_255_491_931_1069.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A16%3A58Z%2F-1%2F%2F1048d1ffd65579a1af9eebeee8d4f4a7ffb3f8d9e865ec00e7d05c9dce292c42" alt="Image" width="56%" /></div>


<div style="text-align: center;">Figure 4: Construction of a proof using the discharging method.</div>


Implementation. Our system is implemented in Pvthon and runs on a standard laptop. The code can be found at https://gitlab.com/lucas.de_meyer/square-coloring-stage.

As a pre-processing step, we generate the set D of all configurations (filtering out symmetries)as well as the initial linear program. As shown before, we just need the configurations around the 3-vertices, the 3-faces and the 5-faces, so configurations of length respectively 3, 6 and 10.Generating all these configurations takes nearly 20 minutes and it can be done just once, since we then only remove some constraints.



Afterwards, at each iteration, the program removes the reducible configurations from D,generates the corresponding linear program and solves it, in less than 2 minutes in total.

In our approach, we update manually the set C of reducible configurations. Indeed, the 

linear program returns a set of tight configurations and, among them, we choose at least one of their subgraphs which we can reduce. Note that this choice is not random, we instead aim at removing as many tight constraints as possible from D.



After a dozen iterations (for less than an hour of computation in total), we are able to get a set C of 40 configurations such that the associated Linear Program has a solution where $\alpha=4$ A more precise description of this set is provided in the next section. By Lemma 4.2, we obtain the following.



Theorem 4.3. The minimum counter-example G contains a configuration from $\mathcal{C}\cup\mathcal{C}_{6^{+}}$ 

## 5 Reducing configurations 

The goal of this section is to conclude the proof of Theorem 1.2 by reducing the configurations from $\mathcal{C}\cup\mathcal{C}_{6^{+}}$ .. We first present another program in Section 5.1 that allows us to reduce 28 out of the 40 configurations in C. We then reduce manually the 12 remaining configurations from C in Section 5.3, using some auxiliary results proved in Section 5.2. Finally, we conclude the proof in Section 5.4 by showing that if G contains a configuration from $\mathcal{C}_{6^{+}}$ ,it actually contains another configuration from C.



### 5.1 A heuristic 

How to reduce configurations. We start with a description of a generic method used to reduce a configuration C. We follow the lines of the proof of Lemma 3.2. Recall that our goal is, assuming that our counterexample G contains C, to provide a graph $G_{C}$ with less vertices (or edges) than G and such that one can extend a distance-2 coloring α of $G_{C}$ with 12 colors (which exists by minimality) to a coloring of G. For our purposes,$G_{C}$ will most of the time be defined by removing from G some vertices involved in C.



For each vertex $v\in V(C)$ , the coloring α forbids some colors for v and we can consider $L(v)$ the set of free colors of v, that is the set of colors c such that no vertex at distance at most 2 from v in $V(G_{C})$ is colored c. Each set $L(v)$ has a minimum possible size $\ell(v)$ which is the total number of colors minus the number of vertices of $V(G_{C})$ at distance at most 2fromv.Let H be the graph whose vertices are the uncolored vertices of G, with an edge between pairs of vertices within distance 2 in G. Let  be the function that asigns to every vertex $v\in H$ the integer $\ell(v)$ . Our goal is to show, that H is -choosable. If we can prove it, it ensures that any possible coloring of $G_{C}$ (and in particular a distance-2 12-coloring) can be extended to G, which proves that C is reducible.



Graph choosability is well-known to NP-hard. To improve performance, instead of solving this problem exactly, We implement an heuristic algorithm A that, given a graph H and :$V(H)\mapsto\mathbb{N}$ ,if $\mathcal{A}(H,f)$ |returns True, then H is l-choosable. And then, we apply A on each of the graphs H obtained from the 41 configurations given by our Linear Program algorithm.If A returns True, we have proved that the configuration C is reducible. Note however that a negative answer does not imply the non-choosability of the graph, nor the irreducibility of C.

In the following, we present some generic techniques that, once combined, allow to reduce 30of the 41 configurations. It is worth mentioning that the method we provide here is generic for any type of coloring problem. For the ease of exposition, we thus state the method for standard (i.e. distance-1) coloring (that is, we simply want that adjacent vertices receive distinct colors).This is not restrictive, indeed, recall that a distance-2 coloring of H is a distance-1 coloring of 

$H^{2}$ 



Happy vertices. Some vertices might be easy to color. We will get rid of them, to focus on the hardest part of the instance. Let H be a graph and $\ell:V(H)\mapsto\mathbb{N}$ . A vertex v is happy in H for   if $\ell(v)>\deg(v)$ . Let v be a happy vertex in H for . For any coloring of $H-v$ , we can extend the coloring to v for any list of length $\ell(v)$ , since we forbid at most $\deg(v)<\ell(v)$ colors.Thus, if H − v is l-choosable, H is l-choosable. Hence, instead of coloring H, it is sufficient to remove its happy vertices (without modifying the value of  for the other vertices) and color the remaining graph. This yields the following.



Lemma 5.1. Let v be a happy vertex of a qraph Hfor a function $\ell:V(H)\mapsto\mathbb{N}.\quad\mathit{I f}\quad H-v$ is l-choosable, then H is l-choosable.



Coloring a vertex. Let H be a graph, L be a list assignment and $v\in V(H)$ . Suppose that we want to color v with a color $c\in L(v)$ . For each neighbor u of v such that $c\in L(u)$ 1, the number of free colors of u decreases.



Let $\ell_{v,c}:V(H)\mapsto\mathbb{N}$ be the resulting numbers of colors, i.e.$\ell_{v,c}(u)=|L(u)\setminus c|$ if u is a neighbor of v, and $\ell_{v,c}(u)=|L(u)|$ otherwise. Since reducing the sizes of the lists only makes our task harder, we may actually assume that the list of every neighbor u of v has lost a color,so that $\ell_{v,c}(u)=\ell(u)-1$ . Therefore, if $H-v$ is (v,c-choosable, then we can color H by simply color v with c, remove c from the list of its neighbors and color $H-v$ 

Lemma 5.2. Let v be a vertex of H and $f:V(H)\mapsto\mathbb{N}$ . Let $\ell_{v}:V(H-v)\mapsto\mathbb{N}$ defined by $\ell_{v}(u)=\ell(u)-\mathbf{1}_{N(v)}$ for every vertex u = v. If $H-v$ is (y-choosable, then H is l-choosable.

Matrix of inclusion. We define a matrix of inclusion of (H, () as a square {0, 1}-matrix of size $|V(H)|$ such that, for $u,v\in V(H)$ 



$$M(u,v)=1\implies(L(v)\not\subset L(u)\implies H is\ell-chosable)$$

Note that the identity matrix is a matrix of inclusion since the implication is trivial $(L(u)\not\subseteq$ $L(u)$ being false for every u). Moreover, if $\ell(u)<\ell(v)$ ,then $L(v)\nsubseteq L(u)$ . Therefore, we get the following.



Lemma 5.3. Let M be a matrix of inclusion of (H, ) and assume that there is a pair u and v such that $M(u,v)=1$ and $\ell(u)<\ell(v)$ 1. Then H is l-choosable.



The algorithm. Let H be a graph and $\ell:V(H)\mapsto\mathbb{N}$ I be a function representing the number of free colors for each vertex. By induction on H and according to the previous paragraphs, if Algorithm 1, denoted by A, returns True, then H is l-choosable.



Computing the matrix. The algorithm A computes a matrix of inclusion M of (H, ) by induction on H. As we already noted, we can initialize the matrix M as the identity matrix of size $|V(H)|$ |. To update it, the algorithm takes some vertices u, v such that $M(u,v)=0$ and tests whether it can set $M(u,v)=1,\;i.e.\;\left(L(v)\not\subseteq L(u)\implies H\right.$ is l-choosable). When stabilization is reached, we return the matrix.



We now show how the algorithm proves that $(L(v)\not\subseteq L(u)\implies H$ is ld-choosable) for some pair u, v such that $M(u,v)=0$ 



Suppose that L(v) is not included in L(u). We can thus color v with a color $c\notin L(u)$ and then $|L(u)|$ does not decrease. Moreover, for each neighbor w of v such that $M(u,w)=1$ ,then we have two cases. Either $c\in L(w)so L(w)\not\subseteq L(u)$ and H is l-choosable since $M(u,w)=1$ Otherwise,$c\notin L(w)$ and $|L(w)|$ does not decrease either when v gets color c.

Algorithm 1: A(H, (c)

Input: A graph H and a function  : V(H) → N.

Output: If it returns True, then H is l-choosable.

1 if H is empty then 

2I return True 

3 if H has a vertex v such that l(v) ≤ 0 then 
4/return False (since v cannot be colored)

5 if H has a happy vertex v then 

6 return A(H − v, (ci)

7 Compute a matrix of inclusion M of (H, ) by induction on H (see corresponding 
paragraph).

8 if H has a pair of vertices u and v such that M(u, v) = 1 and l(u) < l(v) thn 
91return True 

10 return False 

Let $\ell^{\prime}:V(H-v)\mapsto\mathbb{N}$ be the updated lengths of the lists, i.e.$\ell^{\prime}(w)=\ell(w)-1$  when w is a neighbor of v such that $M(u,w)=0$ ,and $\ell^{\prime}(w)=\ell(w)$ otherwise. Now, if H − v is -choosable,then H is l-choosable. In particular, if $\mathcal{A}(H-v,\ell^{\prime})$ returns True, we can set $M(u,v)=1$ 

Running the program. We have applied our heuristic on each of our 40 configurations. It manages to prove that 28 of them are reducible. These are depicted in Figure 5. We prove in Section 5.3 that the 12 remaining configurations are reducible. Note that even if the algorithm A fails to reduce some configurations, we still make use of the inclusion matrix it computes to prove that the configurations are indeed reducible.



<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//e21b8113-aa57-4a03-b664-045ca2d1033f/markdown_0/imgs/img_in_image_box_168_891_1014_1166.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A23%3A28Z%2F-1%2F%2F9abce58286723524e294957a3ca197e2533fc5236dd4cf41c9b9007cbec77c4a" alt="Image" width="71%" /></div>


<div style="text-align: center;">Figure 5: The configurations reduced by our heuristic. Black vertices have degree 3, the others have degree 3 or 4. </div>


### 5.2 Separating cycles 

We now tackle auxiliary configurations whose reduction will make the other reductions easier.Note that each cycle of G separates the plane in three connected components: its boundary, its inside and its outside. We say that C is a separatinq cycle if both its inside and its outside contain at least one vertex of G. A vertex of C is unbalanced if all its neighbors in $V\setminus C$ are in the same side of $G[V\setminus C]$ and is balanced otherwise. A separating cycle is k-balanced if at most k vertices of C are balanced. The goal of this section is to show the following.

Theorem 5.4. The graph G does not contain any 4-balanced separating cycle of length at most 5.



The rest of this subsection is devoted to prove this statement. Assume that G contains such a separating cycle C. Let us denote by $X=\{x_{1},\ldots,x_{\ell}\}$ the vertices of C in a cyclic ordering (with $\ell\leqslant5)$ and denote by Y the vertices of C that are balanced (with $|Y|\leqslant4$ and following again the cyclic ordering of C). Note that $|Y|\geqslant2$ otherwise G would admit a cut vertex.

Let $G_{1}$ (resp.$G_{2})$ be the graph induced by the vertices of G inside (resp. outside) C together with their neighbors in C. Note that all the vertices of G lie either in G1 or $G_{2}$ , except for the vertices of Y that appear in both graphs. We claim that the following holds:

Claim 5.5. It is possible to add edges in $G_{1}$ and $G_{2}$ to create two graphs $H_{1}$ and $H_{2}$ in such a way that:

1. H1, H2 ∈ F 

2. for every pair of vertices yi, yj in Y , yi and yj are adjacent in $H_{1}$ or $H_{2}$ 

3. for every pair of vertices a,$b\in C$ that belong to $H_{i}\;\mathit{f o r}\;i\in\{1,2\}$ then $d_{H_{i}}(a,b)\leqslant d_{G}(a,b)$ 

Proof. All along the proof, whenever there exists 3 consecutive unbalanced vertices a, b, c in C such that a $,c\in G_{i}$ and $b\notin G_{i}$ , we add the edge ac in $G_{i}$ if it does not already exist. We cal this operation the saturation operation.



Note that in the graph $G_{i}$ , every vertex y of Y has degree at most 3. Moreover, its degree is reduced by one more for every additional neighbor of y in C which is not in $G_{i}$ . We distinguish different cases depending on how many vertices of Y are consecutive in C.

### Case 1. C contains four consecutive balanced vertices

Without loss of generality, we can assume that $Y=\{x_{1},\ldots,x_{4}\}$ . By definition, no other vertex of C is in Y.



If $C=Y$ and then, we simply add $x_{1}x_{3}$ in one graph and $x_{2}x_{4}$ in the second, which satisfies all the points. Otherwise, exactly one vertex of C is not in Y, w.l.o.g. in $G_{1}$ . Then we simply add $x_{1}x_{3}$ in $G_{1}$ and x2x4, x1x4 in $G_{2}$ 



Case 2. C contains three consecutive balanced vertices.

Without loss of generality, we can assume that Y is $x_{1},x_{2},x_{3}$ by Case 1. We can add $x_{1}x_{3}$ in both graphs in order to get (2) and (3).



Case 3. C contains two consecutive balanced vertices.

Without loss of generality, we can assume that Y contains x1, x2.

First assume that Y only contains x1, x2. Then (2) indeed holds. For every $i\leqslant2$ , let zi (resp.$|z_{i}^{\prime})$ the smallest (resp. largest) vertex of $C\setminus Y$ that is in $G_{i}$ (they might not exist and might be the same). For $i\leqslant2$ , we add the edges $z_{i}^{\prime}x_{1}$ and $x_{2}z_{i}$ in $H_{i}$ . These edges together with the saturation operation ensures that (3) also holds.



So C is a 5-cycle and the set Y must contain a third vertex which is $x_{4}$ . We add the edge $x_{2}x_{4}$ (resp. x1x4) in the graph $G_{i}$ which does not contain $x_{3}\quad(\mathrm{r e s p.}\quad x_{5})$ 1. So (2) holds. Moreover,if both $x_{3},x_{5}$ belong to the same graph $G_{i}$ , we add (ci $x_{1}x_{4}$ to $G_{i}$ which ensures that (3) also holds.

### Case 4. C does not contain consecutive balanced vertices

Without loss of generality, we can assume that $x_{1}\in Y$ . If it is the only one, the saturation property ensures that the conclusion holds. Otherwise, since $|Y|\geqslant2$ (otherwise we would have two consecutive vertices in Y), we can assume by symmetry that $Y=\{x_{1},x_{3}\}$ . We now simply add an edge $x_{1}x_{3}$ in both graphs to get (2) and (3), which completes the proof.□

Let us prove that we can conclude using Claim 5.5. Let $H_{1}$ and $H_{2}$ be the two graphs given by Claim 5.5. By minimality, they both admit a distance-2 12-coloring. We use these colorings and some recoloring steps to construct a distance-2 coloring of G with 12 colors, which ends the proof of Theorem 5.4.



Note that in both colorings, the vertices of Y receive distinct colors by (3). So, free to permute colors, we can assume that the vertices of Y are colored alike in both graphs and moreover each vertex $x_{i}$ is colored i. Moreover, we also recolor the vertices of $C\setminus Y$ in such a way that only colors $\{1,\ldots,|C|\}$ appear on C.



We first explain that, up to permuting some colors, no vertices of $N(Y)$ colored alike are within distance 2 in G. We will then see how to recolor vertices in $N(C)$ so that we obtain a valid coloring of G. Let us denote by Z the vertices z of $N(Y)\setminus C$ with multiplicity (if z is a neighbor of both y and y′ we put it twice in Z) such that the color of z is not a color of a vertex of C. And let $Z_{i}=Z\cap V(G_{i})$ for $i\leqslant2$ . Note that since $|Y|\leqslant4$ the sizes of both $Z_{1}$ and $Z_{2}$ are at most 4. Also note that only colors $\{1,\ldots,|C|\}$ - may appear on C, so we can freely use the colors 6,. . . ,12 (which contains 7 colors.



• If (at least) 2 vertices of $Z_{i}$ are colored the same for some $i\leqslant2$ , then we recolor them to color 6. Now we may recolor the at most two remaining vertices of $Z_{i}$ so that only colors {6, 7, 8} appear on $Z_{i}$ . We may now recolor the vertices of $Z_{3-i}$ with colors from {9, 10,11, 12}.



•  Otherwise, assume that that $|Z_{1}|\geqslant|Z_{2}|$ . Then we recolor the vertices of $Z_{1}$ with pairwise distinct colors from $\{6,\ldots,12\}$ ·(which is possible since the set has size at most 4). Now,we can greedily color vertices of $Z_{2}$ so that each vertex receives a different color from the previously colored vertices in $Z_{2}$ and from its distance-2 neighbors in $Z_{1}$ . Indeed, at each step, at most 4 colors are forbiddn.



Aconflict is a pair of vertices at distanceat most 2 in G that have the same colors. After applying the previous operations, there is no conflict involving vertices in $N(Y)$ anymore. There is indeed no conflict between two vertices of $G_{1}\mathrm{~(r e s p.~}G_{2}\mathrm{)}$ .Now consider a pair of vertices in $N(Y)$ ,one in each $G_{i}$ , and within distance two of each other (so that they share a common neighbor in Y). If one of them, called u, is colored with the color of some vertex y of Y the other is not since, in at least one of $H_{1}$ ,$H_{2}$ , u is at distance at most 2 from y by (2). If the common color is not in $\{1,\ldots,5\}$ , every pair of vertices in $N(Y)$ in $G_{1}$ and $G_{2}$ adjacent to the same vertex are colored differently by the above recoloring process and no vertex of N(Y) can be colored with the color of a vertex of C by assumption. So the only remaining conflicts implies some vertex in $N(C)$ and more precisely, for every vertex x of $C\backslash Y$ ,if z is a neighbor of x, then z can only be in conflict with a neighbor of x in $C\backslash Y$ which is in the other graph. In particular.we have $|Y|\leqslant3$ and z must have a color in $\{1,\ldots,|C|\}$ 



Let us now prove that if a vertex z in N(C) has the same color as some $x_{i}\in Y$ then there is no conflict involving z. Indeed, observe that each vertex of C lies within distance 2 from $x_{i}$ in either $H_{1}$ or $H_{2}$ by (2) and (3), so it cannot be colored with the color of $x_{i}$ , hence of z. Moreover,z and xi cannot be within distance 2 in G, otherwise they would also be within distance 2 in $H_{1}$ _ or $H_{2}$ . Therefore, z may only be in conflict with some vertices in $C\setminus Y$ 

We prevent that by recoloring $N(C\backslash Y)$ with colors larger than |C|. Recall that $|Y|\leqslant3$ , hence $|Z_{1}|\leqslant3$ and $|Z_{2}|\leqslant3$ . Therefore, we fixed at most three colors in $H_{1}$ (resp. H2) corresponding to the vertices in $Z_{1}$ (resp.$Z_{2})$ . So if there are at most two vertices x,x′of C\Y in $G_{1}$ (resp.$G_{2})$ , there remain four colors available to recolor their neighbors in $G_{1}$ (resp.$G_{2})$ avoiding the colors $\{1,\ldots,|C|\}$ and from $Z_{1}$ (resp.$Z_{2})$ . Finally, there cannot be three vertices in $C\setminus Y$ in $G_{1}$ and one in $C\setminus Y$ in $G_{2}$ since $|Y|\geqslant2$ , which completes the proof of Theorem 5.4.

### 5.3 Remaining configurations 

We now reduce the12 remaining configurations from C. For brevity, in what follows, when reducing a configuration C, we only give the graph $G_{C}$ (that we denote by $G^{\prime}$ when C is clear from the context). We will not explicitly check that the adjacencies at distance 2 are preserved.We only compute the number of forbidden colors for the vertices v of G that are not colored in Gc:.



Lemma 5.6. The graph G does not contain a 3-vertex incident to a 3-face.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//a2775f49-60a7-4f15-a1df-acba7245a111/markdown_0/imgs/img_in_image_box_511_402_673_504.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A16%3A49Z%2F-1%2F%2F990ae4df47c3518d610075a59ad8d823923165b54658cdfcae0d2032beedb34a" alt="Image" width="13%" /></div>


<div style="text-align: center;">Figure 6: Forbidden configuration of Lemma 5.6</div>


Proof. Assume that G contains a 3-vertex a incident to a 3-face $[a,b,c]$ and a neighbor d (see Figure 6 for an illustration). Define $G^{\prime}=G-a+b d\in\mathcal{F}$ . By minimality, G′ admits a distance-212-coloring. This coloring is a partial coloring of G and forbids at most 4$\cdot+2\cdot3=10<12$ colors for a. So it can be extended into a distance-2 12-coloring of G, which completes the proof.□

Lemma 5.7. The graph G does not contain a 4-vertex incident with two 3-faces and a 4-face,nor toa 3-face and three 4-faces.



<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//a2775f49-60a7-4f15-a1df-acba7245a111/markdown_0/imgs/img_in_image_box_447_840_737_976.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A16%3A50Z%2F-1%2F%2F062659f3dff6e64416a3bfc468feffe12f2ca7e0b2b916c6650d8420def12fa3" alt="Image" width="24%" /></div>


<div style="text-align: center;">Figure 7: Forbidden configurations of Lemma 5.7</div>


Proof. Assume that G contains such a vertex. Using that G does not contain any 3-face edgeincident to a 3-face and a 4-face (this is reduced by the heuristic), we are in one of the situations depicted in Figure 7. In both cases, define $G^{\prime}=G-a+b d+c e\in\mathcal{F}$ .By minimality, it admits a distance-2 12-coloring. This coloring is a partial coloring of G and forbids at most 11 colors for a, so it can be extended into a distance-2 12-coloring of G, which completes the proof.□

Lemma 5.8. The graph G does not contain a 3-vertex incident to two 4-faces.

Proof. Assume that G contains a 3-vertex a incident to two 4-faces [a, b, c, d] and [a, d, e, f] (see Figure 8 for an illustration). Define $G^{\prime}=G-a+b f\in\mathcal{F}$ . By minimality, it admits a distance-212-coloring.



This coloring is a partial coloring of G and forbids at most $2\cdot3+2+1+1=10<12$ colors for a, so it can be extended into a distance-2 12-coloring, which completes the proof.□

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//dc0fe229-5168-4d68-b148-d72f800dfbf8/markdown_0/imgs/img_in_image_box_508_139_679_242.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A20%3A44Z%2F-1%2F%2F5efb8f22ac4a588bc5457804196716de0de457df5d245278006ffe3997077ef4" alt="Image" width="14%" /></div>


<div style="text-align: center;">Figure 8: Forbidden configuration of Lemma 5.8</div>


The eight remaining configurations $C_{0}$ to $C_{7}$ are respectively ilustrated by Figures 9 to 16.In each drawing, 3-vertices are denoted by squares and 4−-vertices by circles (i.e. we do not know if they have degree 3 or 4). On the right, each vertex is either black, meaning we do not have to color it (these vertices will be in G′), or it is labeled with the number of available colors it has.



#### Lemma 5.9. Configuration $C_{0}$ is reducible

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//dc0fe229-5168-4d68-b148-d72f800dfbf8/markdown_0/imgs/img_in_image_box_405_575_779_678.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A20%3A46Z%2F-1%2F%2F2af4aa763c0f4f5bf8fc065ca8a03ae7251c2bb0bafee2a2edb5a08c52089cbe" alt="Image" width="31%" /></div>


<div style="text-align: center;">Figure 9: Configuration C0</div>


Proof. Assume that G contains $C_{0}$ . We use the notation of Figure 9. Let $G^{\prime}=G-a c\in\mathcal{F}$ By minimality, it admits a distance-2 12-coloring α. Uncolor a,b,c. Now observe that no two colored vertices of G within distance 2 have the same color under α.

For each vertex $v\in\{a,b,c\}$ , let $L(v)$ be the set of free colors of v and let $\ell(v)$ be the minimum possible size of $L(v)$ (see Figure 9 for an illustration). We have to show that the graph induced by a, b, c is -choosable. To this end, observe that we may color a, b, c in that order. This yields a distance-2 12-coloring of G, which completes the proof.□

To reduce configurations $C_{1}$ to $C_{6}$ depicted on Figures 10 to 15, we first apply Theorem 5.4to prove that some vertices cannot be within distance 2 in a graph containing them. This will then color them with the same color if they have a common available color, so that their common neighbors lose only one color in their lists. The following claim can be easily checked on each of the configurations:

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//dc0fe229-5168-4d68-b148-d72f800dfbf8/markdown_0/imgs/img_in_image_box_375_1158_811_1277.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A20%3A48Z%2F-1%2F%2Fc7f0c547bbcb47513362cb41b253e3a732e9bbdf9f3cd8b41c75862631926dd1" alt="Image" width="36%" /></div>


<div style="text-align: center;">Figure 10: Configuration $C_{1}$ </div>


Claim 5.10. If G contains a configuration $C\in\{C_{1},\ldots,C_{6}\}$ ,then b and c are at distance at least 3 in G.



<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//183fd9a0-dd67-48cb-b43e-d3a7c92d13bf/markdown_0/imgs/img_in_image_box_362_161_825_260.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A17%3A03Z%2F-1%2F%2F57ff55432fbbdfb27098d7801917a2f2302c64735dd7e6b195c22efabc7c64f3" alt="Image" width="38%" /></div>


<div style="text-align: center;">Figure 11: Configuration C2</div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//183fd9a0-dd67-48cb-b43e-d3a7c92d13bf/markdown_0/imgs/img_in_image_box_372_392_815_512.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A17%3A04Z%2F-1%2F%2Fd869b737dab68034fc6f9420afdcced6943f2b2d89e093e8b6852c22fb70df3e" alt="Image" width="37%" /></div>


<div style="text-align: center;">Figure 12: Configuration C3</div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//183fd9a0-dd67-48cb-b43e-d3a7c92d13bf/markdown_0/imgs/img_in_image_box_374_644_812_811.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A17%3A05Z%2F-1%2F%2F9b38e31ce0e6d3758e9b7c214a87ec5fc430bf64de813346d80ed756c756b753" alt="Image" width="36%" /></div>


<div style="text-align: center;">Figure 13: Configuration $C_{4}$ </div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//183fd9a0-dd67-48cb-b43e-d3a7c92d13bf/markdown_0/imgs/img_in_image_box_373_944_812_1079.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A17%3A06Z%2F-1%2F%2F7770acbf87299769ca1aa5ad7635e97fddc5eb4d37411d22315d38863c67ba18" alt="Image" width="36%" /></div>


<div style="text-align: center;">Figure 14: Configuration C5</div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//183fd9a0-dd67-48cb-b43e-d3a7c92d13bf/markdown_0/imgs/img_in_image_box_374_1211_812_1380.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A17%3A07Z%2F-1%2F%2F7c990db88b8c2711db7addf95813b99083a41b1174d2047fba00992a36020415" alt="Image" width="36%" /></div>


<div style="text-align: center;">Figure 15: Configuration C6</div>


We will need the following definition to conclude the reductions. Given a graph H and a function $\ell:V(H)\mapsto\mathbb{N}$ , we say that H is happy if H is empty or H contains a happy vertex v such that $H\setminus v$ is happy. Observe that if H is happy then H is l-choosable since we can color greedily its vertices from the last happy vertex to the first. Note that even if the algorithm A did not conclude to the reducibility, we make use the matrix of inclusions it computed.

#### Lemma 5.11. Configurations $C_{1}$ to $C_{6}$ are reducible

Proof. Assume that G contains such a configuration C. Define $G_{C}=G-a,$ ,which admits a distance-2 12-coloring by minimality. Uncolor all vertices v of C, except in $C\in\{C_{5},C_{6}\}$ where we keep g, h colored. Let H be the subgraph of $G^{2}$ induced by the uncolored vertex of C. For each vertex of H, denote by $L(v)$ be the set of free colors for v and let $\ell(v)$ be the minimum possible size of $L(v)$ (see Figures 10 to 15).



Applying the algorithm A on (H, ), we obtain that H is -choosable unless every vertex v withindistance 2 from a satisfies $L(v)\subseteq L(a)$ 



In particular, we have $L(b)\cup L(c)\subseteq L(a)$ and $|L(b)\cup L(c)|>|L(a)|$ , hence b and c have a common free color. By Claim 5.10, b and c are not neighbors in $G^{2}$ , So we can color them both with that common free color. Afterwards, one can easily check that the graph $H-b-c$ is happy,which provides a distance-2 12-coloring of G and concludes the proof.□

We end this section with the reduction of the last configuration $C_{7}$ 

Lemma 5.12. Confiquration $C_{7}$ is reducible.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//4721f3e3-6fb9-440f-89fa-6c1eb2165826/markdown_0/imgs/img_in_image_box_365_766_820_926.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A17%3A10Z%2F-1%2F%2F132879469676758094d76220929d095c32d964ab520f6155a556e82a69cd95c5" alt="Image" width="38%" /></div>


<div style="text-align: center;">Figure 16: Configuration C7</div>


Proof. Assume that G contains $C_{7}$ .We follow the notation of Figure 16. Let $G^{\prime}{=}G{-}b{\in}\mathcal{F}$ , and assume that $G^{\prime}$ admits a distance-2 12-coloring. Uncolor all vertices of $C_{7}$ . For each uncolored vertex v, let $L(v)$ be the set of free colors of v and let $\ell(v)$ be the minimum possible size of $L(v)$ Note that if two vertices are within distance 2 in G using edges not depicted on Figure 16, then both their lists contain one more color than what is shown in the figure.

#### Claim 5.13.$L(e),L(f),L(l)$ are equal lists of size 2

Proof. Let α, β be two colors in $L(b)\setminus L(i)$ . Let us first assume that $L(e)\neq\{\alpha,\beta\}$ . So we first can color e with another color, and then we color f,l. Observe that afterwards.$L(b)\neq L(i)$ since α or β still lies in $L(b)$ but not in $L(i)$ 1. Now,we color $a,d,h,j,g,k,c$ in that order. Each time we color a vertex, either both $L(b)$ and $L(i)$ lose a color (in which case $L(b)$ still contains αor β but not $L(i))$ 1, or one of the two does not lose a color. Therefore, at the end, when only b and i remain to be colored, we have $L(b)$ and $L(i)$ both contain at least one color, and if they both contain only one, then they are different. We may thus color b and i, which yields a coloring of G,a contradiction.



Therefore, we must have $L(e)=\{\alpha,\beta\}$ . If $L(f)\neq L(e)$ , we can color f with a color not in $L(e)$ , then e with α. Now $L(b)\neq L(i)$ since L(b) contains β but not $L(i)$ . We can then apply again the previous argument to color G in the same order. Therefore,$L(f)=L(e)$ ,and by symmetry, we get the result.□

Let H be the subgraph of $G^{2}$ induced by $\{a,\ldots,l\}$ . Applying the algorithm A on $(H,\ell)$ ,we obtain that H is -choosable unless $L(v)\subseteq L(b)$ for all v within distance 2 from b. By symmetry,the same holds for c, so we may assume that $L(b)=L(c)$ ,, and $L(b)$ contains all the other lists.

Observe that if e, h are within distance 2, then $L(e)$ has size at least 3, which is incompatible with Claim 5.13. Otherwise, if $L(e)\cap L(h)\neq\varnothing$ , we can color e and h with the same color. In that case,$H-\{e,h\}$ ·has a happy coloring. Therefore, we may assume that $L(e)$ and $L(h)$ are disjoint.



By Theorem 5.4, e and k cannot be within distance 2 in G. Moreover, if $L(e)\cap L(k)\neq\varnothing$ ,we may color them with the same color and $H-\{e,k\}$ is happy. Therefore we may assume that 

$L(e)\cap L(k)=\varnothing$ 



Since $L(a)\cup L(h)\cup L(k)\subseteq L(b)$ and $\ell(b)=10$ , there are two vertices $x,y\in\{a,h,k\}$ such that $L(x)\cap L(y)\neq\varnothing$ . By Theorem 5.4, x,y cannot be within distance 2. Therefore, we can color x and y with their common color, which does not appear on $L(e),L(f)$ or $L(l)$ . Let (ci:d:) be the updated length of the lists, so that $\ell^{\prime}(z)=\ell(z)$ for each $z\in\{e,f,l\}$ . We can then check that $H-\{x,y\}$ is happy for c′. Therefore, G admits a distance-2 12-coloring, which concludes the proof.□

### 5.4 Configurations in $\mathcal{C}_{6^{+}}$ 

In order to prove that configurations of $\mathcal{C}_{6^{+}}$ are reducible, we actually show that each configuration of $\mathcal{C}_{6+}$ gives rise to a configuration of C which is in turn reducible, as shown before. In other words, our set of reducible configurations can actually can be restricted to only C.

Consider a configuration of $\mathcal{C}_{6+}$ . By construction, this means that G contains an edge uv on a 6+-face f such that more than $\frac{1}{3}$ transits through uv when applying the rules corresponding to T (see Figure 3). Let f′ be the face sharing the edge uv with f.

We now consider several cases depending on which rules among T1-6 made some weight transit through uv.



• Assume that T1 applies, i.e. by symmetry,$\deg(u)=3$ . Note that, by Lemma 5.6, the face $f^{\prime}$ cannot be a triangle hence T4 cannot apply. Since more than $\frac{1}{3}$ transits through uv, another rule must be used. This creates one of the following configurations of C: •

$\begin{array}{r}{\mathbf{\dot{(T1)}},\bullet\mathrm{\stackrel{\Delta}{\rightarrow}}\mathbf{\dot{(T2)}},\mathrm{\stackrel{\Delta}{\rightarrow}}\mathrm{\stackrel{\Delta}{\rightarrow}}\mathbf{\dot{(T3)}},\bullet\mathrm{\stackrel{\Delta}{\rightarrow}}\mathrm{\stackrel{\Delta}{\rightarrow}}\mathrm{o r}\mathrm{\stackrel{\Delta}{\rightarrow}}\mathbf{\dot{(T5)}}.}\end{array}$ 



•Assume that T2 applies. If f′is a triangle or T3 or T4 applies, we obtain a triangle edge-incident to a triangle and a 4−-face, which is reduced by our heuristic. Therefore,$f^{\prime}$ is not a triangle and only T2 or T5 may apply. This creates $\textcircled{4}-\textcircled{4}(\mathbf{T2})\mathrm{~o r~}\textcircled{4}-\textcircled{4}$ (T5).

• Assume that T3 applies, hence by definition, T4 does not apply. We now get configuration $C_{1}\;\mathrm{o r}\;\mathbb{R}^{\frac{8}{3}-\frac{7}{3}}$ if T5 applies. Moreover, if T3 applies a second time in such a way that more than $\frac{1}{3}$ transits through uv, then we obtain configuration $C_{3}$ 



•Assumethat T4 applies. Then it cannot be appliedtwice, hence T5 is applied, which creates $\bar{\mathcal{B}}\bar{\mathcal{B}}$ 



•Finally, assume that T5 is applied twice. Then both u andv are incident to triangles (that are vertex-incident to f). In that case, only $2\times{\textstyle{\frac{1}{6}}}$ transits through uv, contradicting the hypothesis.



## 6 Further work 

A first natural question raised by our work is the extension of our techniques to distance-2choosability of planar graphs with maximum degree 4. Most of our proof technique still applies to this case (namely, the use of Linear Programming, and the heuristic that automatically reduces the configurations). However, when reducing separating cycles (Section 5.2), we permute some colors, which is typically forbidden in the choosability setting. Due to that, our reductions of $C_{1}$ to $C_{7}$ would need more involved arguments. No hope is yet lost for these configurations to stay reducible, but the task seems more painful since one would need to tackle the cases where the vertices we want to color alike are actually within distance 2 in G, which might require to consider many cases.



Our second long-term goal would consist in constructing a fully automatic system to prove coloring results using (local) discharging. This requires several important improvements of our system we describe belw.



First, we need to improve the heuristic. We could use an exact algorithm, but this indeed would have a prohibitive cost on the performances (see [16]). However, in the literature, the configurations are most of the time reduced manually using only a few methods. Implementing them would probably give enough power to obtain reasonable results and would probably allow us to have a strong enough program to prove that reducible configurations of many articles are indeed reducible. As a more concrete example, one can first implement the technique used to reduce the configurations $C_{1}$ to $C_{7}$ , where we show that some lists of colors should be disjoint (and obtain a contradiction with the inclusion matrix).



A second aspect is the choice of the rule templates. While the literature contains a wealth of different types of rules, most of the time, charge is not moved over large distances. The next step is then probably to implement several classic rule templates and see what can be proved using them.



Last, when our Linear Program returns a list of configurations such that one of them has to be shown to be reducible, we often show that a sub-configuration of this configuration is actually reducible. We recognize such configurations by experience. Reducing these sub-configurations permits to drastically fasten the convergence of our algorithm. It is not completely clear how many rounds would be needed if we only try to reduce configurations output by the Linear Program rather than sub-configurations. In a long time perspective, it might be interesting to see if learning algorithms can be used to detect sub-configurations that are likely to be reducible.

## References 

[1] Omid Amini, Louis Esperet, and Jan Van Den Heuvel. A unified approach to distance-two colouring of graphs on surfaces. Combinatorica, 33(3):253–296, 2013.[2] Kenneth Appel and Wolfgang Haken. Every planar map is four colorable. Bulletin of the American mathematical Society, 82(5):711–712, 1976.
[3] Marthe Bonamy, Théo Pierron, and Éric Sopena. Every planar graph with $\Delta\geqslant8$ is totally (∆ + 2)-choosable. arXiv preprint arXiv:1904.12060, 2019.


[4] Nicolas Bousquet, Quentin Deschamps, Lucas de Meyer, and Théo Pierron. Improved square coloring of planar graphs. arXiv preprint arXiv:2112.12512, 2021.[5] Joshua Brakensiek, Marijn Heule, John Mackey, and David Narváez. The resolution of keller's conjecture. In Nicolas Peltier and Viorica Sofronie-Stokkermans, editors, Automated Reasoning, pages 48-65, Cham, 2020. Springer International Publishing.[6] Gunnar Brinkmann, Jan Goedgebeur, Jonas Hägglund, and Klas Markström. Generation and properties of snarks. Journal of Combinatorial Theory, Series B, 103(4):468–488, 2013.[7] Gunnar Brinkmann, Jan Goedgebeur, and Brendan D. Mckay. Generation of Cubic graphs.Discrete Mathematics and Theoretical Computer Science, Vol. 13 no. 2(2):69–79, July 2011.Discrete Algorithms.
[8] Vincent Cohen-Addad, Michael Hebdige, Zhentao Li, Esteban Salgado, et al. Steinberg's conjecture is false. Journal of Combinatorial Theory, Series B, 122:452–456, 2017.[9] Daniel W Cranston. Choosability of the square of a planar graph with maximum degree four. Australasian Journal of Combinatorics, 59(1):86–97, 2014.[10] Daniel W Cranston and Landon Rabern. Painting squares in ∆2−1 shades. The Electronic Journal of Combinatorics, 23(2):2–50, 2016.
[11] Daniel W Cranston and Douglas B West. An introduction to the discharging method via graph coloring. Discrete Mathematics, 340(4):766–793, 2017.
[12] Bernd I Dahn. Robbins algebras are boolean: A revision of mccune's computer-generated solution of robbins problem. Journal of Algebra, 208(2):526–532, 1998.[13] Zdeněk Dvořák, Michael Hebdige, Filip Hlásek, Jonathan A Noel, et al. Cyclic coloring of plane graphs with maximum face size 16 and 17. European Journal of Combinatorics,
94:103287, 2021.
[14] Andrzej Grzesik. Flag algebras in extremal graph theory. PhD thesis, 2015.[15] Thomas Hales, Mark Adams, Gertrud Bauer, Tat Dat Dang, John Harrishon, Le Truong Hoang, Cezary Kaliszyk, Victor Magron, Sean Mclaughlin, Tat Thang Nguyen, and et al.
A formal proof of the Kepler conjecture. Forum of Mathematics, Pi, 5:e2, 2017.[16] Stephen G Hartke, Sogol Jahanbekam, and Brent Thomas. The chromatic number of the square of subcubic planar graphs. arXiv preprint arXiv:1604.06504, 2016.[17] Frédéric Havet, Jan van den Heuvel, Colin McDiarmid, and Bruce Reed. List colouring squares of planar graphs, 2017.
[18] Michael Hebdige and Daniel Kral'. Third case of the cyclic coloring conjecture. SIAM Journal on Discrete Mathematics, 30(1):525–548, 2016.
[19] Marijn Heule. Schur number five. In Proceedings of the AAAI Conference on Artificial Intelligence, volume 32, 2018.
[20] Marijn Heule, Oliver Kullmann, and Victor Marek. Solving and verifying the boolean pythagorean triples problem via cube-and-conquer. In International Conference on Theory and Applications of Satisfiability Testing, pages 228–245. Springer, 2016.

[21] Hoang La and Petru Valicov. Computer assisted discharging procedure on planar graphs:application to 2-distance coloring. arXiv preprint arXiv:2202.03885, 2022.[22] C. W. H. Lam, L. Thiel, and S. Swiercz. The non-existence of finite projective planes of order 10. Canadian Journal of Mathematics, 41(6):1117–1123, 1989.[23] Oscar E Lanford III. A computer-assisted proof of the Feigenbaum conjectures. Bulletin of the American Mathematical Society, 6(3):427–434, 1982.
[24] Gary McGuire, Bastian Tugemann, and Gilles Civario. There is no 16-clue sudoku: Solving the sudoku minimum number of clues problem via hitting set enumeration. Experimental Mathematics, 23(2):190–217, 2014.
[25] Wolfgang Mulzer and Günter Rote. Minimum-weight triangulation is NP-hard. Journal of the ACM (JACM), 55(2):1–29, 2008.
[26] Tomas Rokicki. God's number is 20. http://www.cube20.org/, 2010.[27] Marcel K Silva, Cristiane Maria Sato, et al. Flag algebras: A first glance. arXiv preprint arXiv:1607.04741, 2016.
[28] Derrick Stolee. Automated discharging arguments for density problems in grids. arXiv preprint arXiv:1409.5922, 2014.
[29] George Szekeres and Lindsay Peters. Computer solution to the 17-point erdos-szekeres problem. The ANZIAM Journal, 48(2):151–164, 2006.
[30] Alexandre Talon. Intensive use of computing resources for dominations in grids and other combinatorial problems. arXiv preprint arXiv:2002.11615, 2020.[31] Carsten Thomassen. Applications of tutte cycles. Technical report, 2001.[32] Gerd Wegner. Graphs with given diameter and a coloring problem. Technical report, 1977.[33] Junlei Zhu, Yuehua Bu, and Hongguo Zhu. Wegner's conjecture on 2-distance coloring.
In International Conference on Algorithmic Applications in Management, pages 400–405.
Springer, 2021.


