# ISOMORPH-FREE EXHAUSTIVE GENERATION

Brendan D. McKay

Computer Science Department, Australian National University,

Canberra, ACT 0200, Australia

bdm@cs.anu.edu.au

AMS Subject Numbers: 68R05, 05C30

Suggested running head: ISOMORPH-FREE EXHAUSTIVE GENERATION

##### Abstract.

We describe a very general technique for generating families of combinatorial objects without isomorphs. It applies to almost any class of objects for which an inductive construction process exists. In one form of our technique, no explicit isomorphism testing is required. In the other form, isomorph testing is restricted to within small subsets of the entire set of objects. A variety of different examples are presented, including the generation of graphs with some hereditary property, the generation of Latin rectangles and the generation of balanced incomplete block designs. The technique can also be used to perform unbiased statistical analysis, including approximate counting, of sets of objects too large to generate exhaustively.

##### Note.

This file approximately matches the published version in J. Algorithms, 26 (1998) 306–324, except for one corrected value in Table 2 and the erratum noted in Section 7.

## 1. Introduction.

Problems of exhaustive generation fall into several genres, depending on the structure of the objects being generated. The objects most easily generated seem to be characterised by having easy isomorphism problems, frequently due to a fundamentally recursive structure. There is a vast literature on the generation of subsets, permutations, partitions, trees, and similar objects. At the other extreme, we have generation problems typified by graphs. In this case the isomorphism problem tends to be difficult, and the success of efficient methods is due in large part to devices for avoiding it. These latter are the sort of problems we will be concerned with in this paper.

Most methods proposed for such problems can be classified into three types, though the boundary between them is far from clear. In the most common method, there is

a canonical labelled object in each isomorphism class and that is the one generated. This approach is usually called “orderly” generation, though the word is also used more generally. The labelling is chosen to impose restrictions on sub-objects; for example that there must be one maximal sub-object which is also canonical. This method was pioneered independently by Faradzev [12] and Read [38]. Faradzev [13] has given what is perhaps the most general description. More recent examples, of many, are Brinkmann’s generator of cubic graphs [5], Meringer’s generator of regular graphs [37], and the generation of one-factorisations of the complete graph by Dinitz, Garnick and this author [11]. An interesting theoretical extension of this idea appears in [16].

The second method, the subject of this paper, can be loosely described as generation by canonical construction path, as opposed to canonical representation. Objects are produced by somehow augmenting a smaller object, with only objects made via a canonical augmentation being accepted. Intermediate objects can even be relabelled at random with no effect. The first published use of this method was for cubic graphs in 1986 [33], but many applications have appeared since. We will give a list of known examples later. These are so diverse in nature that a very abstract setting is required to define the method in sufficient generality to cover them all. This paper is devoted to that task.

A third method, recently developed by Laue and others [18], is the “method of homomorphisms”. In this approach objects are constructed along a path of combinatorially determined sub-objects, using elementary group computations to describe the relationship between the automorphism structure of consecutive sub-objects. This description allows the use of an orderly method to construct the nonisomorphic subobjects from those at the previous level. It is necessary to use another method for the sub-objects which do not decompose further. For example, Meringer's generator for regular graphs [37] can be used as the basis for a very fast generator of graphs with a specified degree partition.

There are complicated relationships between these methods, but to a large extent they have not been explored. Of recent generation algorithms that do not precisely fit any of our three categories, perhaps the method of Brinkmann and Dress for generating fullerenes [7] is the most interesting.

In several recent papers [1, 2], Avis and Fukuda describe their “reverse search” method for generating classes of objects. Reverse search shares with our method the idea of defining a tree structure on a set of objects by means of a “parent” function, then scanning it from the root outwards. The major difference in our approach is that we allow a rich group of symmetries to be acting, whereas the examples treated by Avis

and Fukuda are essentially labelled.

The advantages of our approach are several. Most importantly, the method applies to a great number of diverse problems, as we shall demonstrate. Secondly, representatives of each isomorphism type are generated in a stream with no need to store more than a handful at a time, which allows us to generate extremely large classes. Thirdly, the method allows for very simple parallelization with near-linear speedup. Finally, a simple extension of the method (in many cases) allows unbiased sampling of the isomorphism types in a class too big to generate exhaustively.

## 2. The Algorithm.

In order to assist the reader in understanding the formal treatment, we will take an actual example and carry it along in parallel. Our example will be the generation of triangle-free graphs (TFGs) starting with a single vertex and repeatedly adding vertices. To keep the general description distinguishable from the example, we will use the labels "General" and "TFG".

General: Let $G$ be a permutation group acting on a (possibly infinite) set $\mathcal{L}$. The elements of $\mathcal{L}$ will be called labelled objects, and the orbits of $G$ in $\mathcal{L}$ will be called unlabelled objects. The set of unlabelled objects will be denoted by $\mathcal{U}$. Each labelled object $X \in \mathcal{L}$ has an order $o(X) \in \mathbb{N}$, with the restriction that $o(X)$ is constant on unlabelled objects. This restriction permits us to define $o(S)$, for $S \in \mathcal{U}$, to be the common order of the labelled objects comprising $S$.

TFG: In our example, $\mathcal{L}$ is the set of all labelled TFGs, using the labels $\{1,2,\ldots,n\}$ to label a TFG $X$ with $n$ vertices. Take $o(X)=n$. The group $G$ is the group of all relabellings of labelled TFGs, so that one orbit (an “unlabelled TFG”) consists of all the TFGs isomorphic to given TFG. Formally, we can take $G=S_1\times S_2\times S_3\times\cdots$, where the action on $\mathcal{L}$ is such that the factor $S_n$ is the symmetric group of degree $n$ permitting the labels on TFGs of order $n$.

General: The general problem we will consider is that of making a list of labelled objects, such that the list contains exactly one labelled object from each unlabelled object whose order is at most some specified value. We will see that a small amount of extra structure permits this to be done in a systematic manner.

With each labelled object $X \in \mathcal{L}$, associate a finite set $L(X)$ of lower objects and a finite set $U(X)$ of upper objects. Define $\tilde{\mathcal{L}} = \bigcup_{X \in \mathcal{L}} L(X)$ and $\hat{\mathcal{L}} = \bigcup_{X \in \mathcal{L}} U(X)$. For distinct $X_1, X_2 \in \mathcal{L}$ we require that the six sets $\{X_1\}$, $L(X_1)$, $U(X_1)$, $\{X_2\}$, $L(X_2)$ and $U(X_2)$ be mutually disjoint. The order of the elements of $L(X)$ and $U(X)$ is defined to be the same as the order of $X$, with the same notation. Furthermore, suppose there

is a relation  $ R_f \subseteq \tilde{\mathcal{L}} \times \hat{\mathcal{L}} $ and a group  $ G $ acting on  $ \mathcal{L} \cup \tilde{\mathcal{L}} \cup \hat{\mathcal{L}} $ such that axioms C1-C7 stated below hold. We will find it notationally convenient to access  $ R_f $ via two functions  $ f : \tilde{\mathcal{L}} \to 2^{\tilde{\mathcal{L}}} $ and  $ f' : \hat{\mathcal{L}} \to 2^{\tilde{\mathcal{L}}} $ defined by

 $$ f(\check{Y})=\{\hat{X}\in\hat{\mathcal{L}}\mid(\check{Y},\hat{X})\in R_{f}\}; $$ 

 $$ f^{\prime}(\hat{X})=\{\check{Y}\in\check{\mathcal{L}}\mid(\check{Y},\hat{X})\in R_{f}\}. $$ 

C1. G fixes each of $\mathcal{L}$, $\tilde{\mathcal{L}}$ and $\hat{\mathcal{L}}$ setwise.

C2. For each  $ X \in \mathcal{L} $ and  $ g \in G $ we have  $ L(X^g) = L(X)^g $ and  $ U(X^g) = U(X)^g $.

C3. For each  $ \check{Y} \in \check{\mathcal{L}} $,  $ f(\check{Y}) \neq \emptyset $.

C4. For any  $ \check{Y} \in \check{\mathcal{L}}, g \in G $,  $ \hat{X}_1 \in f(\check{Y}) $ and  $ \hat{X}_2 \in f(\check{Y}^g) $, there exists  $ h \in G $ such that  $ \hat{X}_1^h = \hat{X}_2 $.

C5. For any  $ \hat{X} \in \hat{\mathcal{L}} $,  $ g \in G $,  $ \check{Y}_1 \in f'(\hat{X}) $ and  $ \check{Y}_2 \in f'(\hat{X}^g) $, there exists  $ h \in G $ such that  $ \check{Y}_1^h = \check{Y}_2 $.

C6. For each  $ X \in \mathcal{L} $ and  $ g \in G $, we have  $ o(X^g) = o(X) $.

C7. For each  $ \check{Y} \in \check{\mathcal{L}} $ and  $ \hat{X} \in f(\check{Y}) $, we have  $ o(\hat{X}) < o(\check{Y}) $.

A corollary of C4 is that the elements of $f(Y)$ are equivalent under $G$. However, we do not require that $f(\check{Y})$ is an orbit of $G$. Similarly for C5.

TFG: We are making TFGs by adding a new vertex to a smaller TFG, and a lower object contains the information needed to go backwards one step. We can define it as a pair  $ \langle X, v \rangle $, where  $ X $ is a TFG and  $ v \in V(X) $. This provides a route “remove v from X” from a larger TFG to a smaller one. The set  $ L(X) $ contains all such pairs, except for the special case  $ L(K_1) = \emptyset $. Conversely, an upper object contains the information needed to go from a smaller object to a larger one. So, we define  $ U(X') $ to be the set of all pairs  $ \langle X', W \rangle $, where  $ W \subseteq V(X') $ is an independent set of  $ X' $. It provides a route “add a new vertex to  $ X' $, and join it to  $ W $” to increase the order. (W must be an independent set in order to prevent the creation of triangles.)

The action of $G$ is easily extended to upper and lower objects: just take $\langle X, v \rangle^g = \langle X^g, v^g \rangle$ and $\langle X', W \rangle^g = \langle X''^g, W^g \rangle$. This reasonable consistency of the action of $G$ on $\mathcal{L}$, $\tilde{\mathcal{L}}$ and $\hat{\mathcal{L}}$ is all that we need for C2 to be satisfied.

Condition C3 can be seen as a design feature of  $ \tilde{\mathcal{L}} $. The graph  $ K_1 $ has  $ L(K_1) = \emptyset $, so C3 is irrelevant there.

Clearly, the upper and lower objects are complementary:  $ \langle X, v \rangle \in L(X) $ is related to  $ \langle X - v, W \rangle $, where  $ W $ is the neighbourhood of  $ v $ in  $ X $. If we add the principle that we are not interested in the actual labelling of the vertices, we have  $ R_f $. This is formalized by the function  $ f: \langle X, v \rangle \mapsto \{\langle X - v, W \rangle^g \mid g \in G\} $.

General: We will say that two labelled objects  $ X_1, X_2 \in \mathcal{L} $ are isomorphic if  $ X_2 = X_1^g $ for some  $ g \in G $. Similarly, for any labelled object  $ X \in \mathcal{L} $, the automorphism group

Aut(X) of X is the stabiliser  $ \{g \in G \mid X^g = X\} $. From condition C2 we see that Aut(X) fixes each of  $ L(X) $ and  $ U(X) $ setwise.

An unlabelled object $S \in \mathcal{U}$ will be called $irreducible$ if $L(X) = \emptyset$ for each $X \in S$. Other unlabelled objects are $reducible$. (Note that the condition $L(X) = \emptyset$ is invariant under $G$, by condition C2.) Define $\mathcal{U}_0$ to be the set of irreducible unlabelled objects, and $\mathcal{U}_1$ to be the set of reducible unlabelled objects. Thus, $\mathcal{U} = \mathcal{U}_0 \cup \mathcal{U}_1$.

TFG: In our example, the concepts of isomorphism and automorphism are just the usual ones. We have only a single irreducible object, namely the unlabelled graph  $ K_{1} $.

General: Our final requirement is a function  $ m : \mathcal{L} \to 2^{\mathcal{L}} $ satisfying the following conditions.

M1. If  $ L(X) = \emptyset $, then  $ m(X) = \emptyset $.

M2. If  $ L(X) \neq \emptyset $, then  $ m(X) $ is an orbit of the action of  $ \mathrm{Aut}(X) $ on  $ L(X) $.

M3. For each $X \in \mathcal{L}$ and $g \in G$ we have $m(X^g) = m(X)^g$.

The properties of the mappings $f$ and $m$ enable us to define a nilpotent mapping $p$ from $\mathcal{U}_1$ to $\mathcal{U}$ that imposes a structure on $\mathcal{U}$ in the form of a forest of disjoint trees.

Lemma 1. There is a unique mapping  $ p: \mathcal{U}_1 \to \mathcal{U} $ with the following property.

P1. For each  $ S \in \mathcal{U}_1 $,  $ X \in S $ and  $ \check{X} \in m(X) $, we have  $ f(\check{X}) \subseteq U(Y) $ for some  $ Y \in p(S) $.

Proof. Choose $S \in \mathcal{U}_1$ and $X_1, X_2 \in S$. For $i = 1,2$ choose $\tilde{X}_i \in m(X_i)$ and $\tilde{Y}_i \in f(\tilde{X}_i)$, and define $Y_i$ by $\hat{Y}_i \in U(Y_i)$. It will suffice to show that $Y_1$ and $Y_2$ are isomorphic. Since $X_1, X_2 \in S$, there is $g \in G$ such that $X_2 = X_1^g$. From conditions M2 and M3, this implies the existence of $h \in G$ such that $\tilde{X}_2 = \tilde{X}_1^h$, which in turn implies that $\hat{Y}_2 = \hat{Y}_1^k$ for some $k \in G$, by condition C4. Finally, condition C2 implies that $Y_2 = Y_1^k$.

TFG: The definition of  $ m(X) $ is the most onerous requirement for any practical application. A possible definition of  $ m(X) $ would be this: consider all the labellings of X, and choose the one which is greatest under some ordering of labelled graphs (such as a lexicographic ordering). Let  $ v^{*} $ be the vertex whose label is “1” in this maximal labelling. Then define  $ m(X) $ to be the set of lower objects  $ \langle X, v \rangle $ such that v is equivalent to  $ v^{*} $ under  $ \text{Aut}(X) $.

It is easy to see that conditions M2 and M3 are satisfied, but we are faced with the problem of computing  $ m(X) $. In practice, we can do better using sophisticated tools for canonical labelling, with judicious screening beforehand using combinatorial invariants. We will discuss this in more detail in Sections 3 and 4; meanwhile we can continue with the definition above for the sake of the example.

The nilpotent function $p$ predicted by Lemma 1 is now easily identified. Starting with a reducible unlabelled object (isomorphism class of nontrivial TFGs) $S$, choose any labelled graph $X \in S$, then any lower object $\langle X, v \rangle \in m(X)$, then any $\langle X', W \rangle \in f(\langle X, v \rangle)$ then, finally, note the unlabelled object (isomorphism class) $S'$ containing $X'$. The point of Lemma 1 is that the same $S'$ is reached no matter how the three arbitrary choices are made.

General: The unlabelled object $p(S)$ will be called the parent of the unlabelled object $S$, and the set $\{S, p(S), p(p(S)), \ldots\}$ will be called the ancestors of $S$. The inverse concepts $child$ and $descendant$ are defined in the obvious way. It is clear from condition C7 that $p$ is nilpotent, in other words that no object has more than finitely many ancestors.

The relation $\{(S, p(S)) \mid S \in \mathcal{U}_1\}$ on $\mathcal{U}$ is a set of disjoint directed rooted trees with the edges directed towards the roots. The roots are precisely the irreducible unlabelled objects. In order to achieve our aim of generating a transversal for $\mathcal{U}$, we can scan these trees in some systematic way. We will use a preorder traversal (also called depth-first search). This is achieved by the following algorithm.

procedure scan(X : labelled object, n : integer)
output X
for each orbit $A$ of the action of Aut$(X)$ on $U(X)$ do
select any $\hat{X} \in A$
if $f'(\hat{X}) \neq \emptyset$ then
select any $\check{Y} \in f'(\hat{X})$, and suppose $\check{Y} \in L(Y)$
if $o(Y) \leq n$ and $\check{Y} \in m(Y)$ then scan$(Y,n)$ endif
endif
endfor
endprocedure

Theorem 1. Suppose  $ X_0 \in S_0 \in \mathcal{U} $ with  $ o(X_0) \leq n $. Then the call  $ \text{scan}(X_0, n) $ will output exactly one labelled object belonging to each unlabelled object of order at most  $ n $ which is descended from  $ S_0 $.

Proof. Let us say that a descendant $S$ of $S_0$ belongs to generation $i$ if $S$ has $i+1$ ancestors. Recall that an unlabelled object is an ancestor of itself, so generation 0 is the set $\{S_0\}$.

Suppose as an induction hypothesis that the theorem is true for all objects of order at most n and generation at most i. This statement is clearly true for i = 0.

Now suppose $S$ is an arbitrary descendant of $S_{0}$ which has order at most $n$ and belongs to generation $i+1$. Let $T=p(S)$.

Take an arbitrary  $ Y' \in S $, choose  $ \tilde{Y}' \in m(Y') $, and  $ \tilde{X}' \in f(\tilde{Y}') $. By the induction hypothesis and the nature of the for condition, there is some  $ X \in T $ and some  $ \tilde{X} \in U(X) $ such that there is a call  $ \mathbf{scan}(X, n) $,  $ \tilde{X} $ is 'selected' inside the for, and  $ \tilde{X}^g = \tilde{X}' $ for some  $ g \in G $. Hence, by condition C5,  $ \tilde{Y}^h = \tilde{Y}' $ for some  $ h \in G $ and so  $ Y^h = Y' $ by condition C2, implying that  $ Y \in S $. Furthermore, since  $ \tilde{Y}' \in m(Y') $, by assumption, we have  $ \tilde{Y} \in m(Y) $ by condition M3. Therefore, the call  $ \mathbf{scan}(Y, n) $ is made and  $ Y $ is output.

We are left with the question of whether the unlabelled object $S$ can be represented more than once in the output. Suppose that distinct $Y_1, Y_2 \in S$ are both output, and choose $g \in G$ such that $Y_2 = Y_1^g$. Let $\check{Y}_1 \in m(Y_1)$ and $\check{Y}_2 \in m(Y_2)$ be the lower objects presented to the $\mathbf{if}$ preceding the calls $\mathbf{scan}(Y_1, n)$ and $\mathbf{scan}(Y_2, n)$, respectively. Now, $\check{Y}_2 \in m(Y_2) = m(Y_1^g) = m(Y_1)^g$ by condition M3, and so $\check{Y}_2 = \check{Y}_1^h$ for some $h \in G$, by condition M2. Suppose $\hat{X}_1 \in f(\check{Y}_1)$ and $\hat{X}_2 \in f(\check{Y}_2)$. Then $\hat{X}_2 = \hat{X}_1^k$ for some $k \in G$, by condition C4, and if $\hat{X}_1 \in U(X_1)$ and $\hat{X}_2 \in U(X_2)$ we have $X_2 = X_1^k$ by condition C2. By the induction hypothesis, since both $X_1$ and $X_2$ are output, we must have $X_1 = X_2$ and so $k \in \mathrm{Aut}(X_1)$. But this shows $\hat{X}_1$ and $\hat{X}_2$ to be in the same orbit of $\mathrm{Aut}(X_1)$, implying that $\hat{X}_1 = \hat{X}_2$ by the $\mathbf{for}$ condition, and hence that $Y_1 = Y_2$ contrary to assumption.

TFG: In informal terms, given an isomorphism class of TFGs (represented by any labelling), we make a set of potential children by applying  $ f' $. These are tested using m to see which are real children and which are not. The former are accepted, the latter rejected. Theorem 1 states that exactly one member of each isomorphism class is accepted.

General: For some practical purposes, it is convenient to have use a modified version of procedure scan which replaces an orbit computation by explicit isomorph testing. It has the same external properties as procedure scan, as can prove by similar means.

procedure scan2(X : labelled object, n : integer)
    output X
    C := \emptyset
    for each  $ \hat{X} \in U(X) $ such that  $ f'(\hat{X}) \neq \emptyset $ do
        select any  $ \tilde{Y} \in f'(\hat{X}) $, and suppose  $ \tilde{Y} \in L(Y) $
        if  $ o(Y) \leq n $ and  $ \tilde{Y} \in m(Y) $ then  $ C := C \cup \{Y\} $ endif
    endfor
    remove isomorphs from the set C
    for each  $ Y \in C $ do scan2(Y, n) endif
endprocedure

Theorem 2. Suppose  $ X_0 \in S_0 \in \mathcal{U} $ with  $ o(X_0) \leq n $. Then the call  $ \text{scan2}(X_0, n) $ will output exactly one labelled object belonging to each unlabelled object of order at most  $ n $ which is descended from  $ S_0 $.

It is clear from Theorems 1 and 2 that, if we make either the call  $ \text{scan}(X_0, n) $ or the call  $ \text{scan2}(X_0, n) $ for exactly one representative of each irreducible unlabelled object of order at most  $ n $, we will obtain exactly one representative of every unlabelled object of order at most  $ n $.

One way to quantify the efficiency of algorithm  $ \text{scan} $ is to compare the number of executions of the body of the  $ \text{for} $ loop to the number of objects output. Since we cannot make general precise statements about how  $ o(Y) $ compares to  $ o(X) $ (in the notation of the procedure), we concentrate our attention on the test “ $ \tilde{Y} \in m(Y) $”.

Theorem 3. Consider the computations initiated by calling  $ \text{scan}(X_0, n) $ for exactly one representative of each irreducible unlabelled object of order at most  $ n $. Let  $ N_1 $ be the number of times the test  $ \tilde{Y} \in m(Y) $ is made, and let  $ N_2 $ be the number of times it is passed. Then  $ N_1 \leq cN_2 $, where  $ c $ is the average number of orbits of  $ \text{Aut}(X) $ on  $ L(X) $, with the average taken over one representative from each reducible unlabelled object of order at most  $ n $.

Proof. Suppose $S \in \mathcal{U}_1$ and $o(S) \leq n$. Let $Y_1, Y_2 \in S$, $\tilde{Y}_1 \in L(Y_1)$ and $\tilde{Y}_2 \in L(Y_2)$. Suppose $\tilde{X}_1 \in f(\tilde{Y}_1)$ and $\tilde{X}_2 \in f(\tilde{Y}_2)$. If $\tilde{Y}_1^g = \tilde{Y}_2$ for some $g \in G$, then $\tilde{X}_1^h = \tilde{X}_2$ for some $h \in G$, by condition C4. As in the proof of Theorem 1, this implies that $\tilde{X}_1 = \tilde{X}_2$ if $\tilde{X}_1$ and $\tilde{X}_2$ both occur as the value of $\tilde{X}$ during some invocation of scan. Therefore, at most one of the pairs $(\tilde{Y}_1, Y_1)$ and $(\tilde{Y}_2, Y_2)$ is passed to the test “$\tilde{Y} \in m(Y)$”. Hence, the number of times the test “$\tilde{Y} \in m(Y)$” is performed for any $Y \in S$ is at most the number of orbits of the action of $G$ on $\bigcup_{Y \in S} L(Y)$, which is the same as the number of orbits of the action of $\text{Aut}(Y)$ on $L(Y)$ for any given $L \in S$.

TFG: Theorem 3 is usually very easy to apply. In our TFG example, it is clear that each class $L(X)$ of lower objects except $L(K_1)$ contains exactly $n = |V(X)|$ members, and thus at most $n$ orbits. Thus, generating all the TFGs up to order $n$ (supposing there are $N$ of them) requires less than $N$ automorphism group computations and at most $nN$ computations of the function $m$.

Generally speaking, objects for which the isomorphism and automorphism problems have polynomial-time algorithms (such as many types of planar graphs) will have generation schemes with polynomial amortised time per output. More precise statements are hard to make in this generality.

## 3. Graphs and nauty.

A large number of applications of our methods can be found in the fields of graphs and hypergraphs. Efficient implementation of the function  $ m $ and the computation of orbits are nontrivial tasks, but they can be accomplished with existing tools. In our applications, we have used the program \textit{nauty} described in [24]. Most of the mathematical foundations of \textit{nauty} can be found in [23]. For our purposes here, it will suffice to give a functional overview.

Let $X$ be a graph with vertex-set $V = V(X) = \{1,2,\ldots,n\}$. A partition of $V$ is a sequence $\pi = (V_1, V_2, \ldots, V_k)$ of non-empty disjoint subsets (called cells) of $V$ whose union is $V$. A permutation $g$ of $V$ acts on $\pi$ cell-wise; i.e., $\pi^g = (V_1^g, V_2^g, \ldots, V_k^g)$. Similarly, $g$ acts on $X$ by permuting the names of the vertices, so that $v$ and $w$ are adjacent in $X$ if and only if $v^g$ and $w^g$ are adjacent in $X^g$. The automorphism group of $(X,\pi)$ is $\mathrm{Aut}_{\pi}(X) = \{g \in S_n \mid X^g = X \text{ and } \pi^g = \pi\}$. For the special partition $\pi_0 = (V)$, we will abbreviate $\mathrm{Aut}_{\pi_0}(X)$ as $\mathrm{Aut}(X)$. If $\pi = (V_1, V_2, \ldots, V_k)$ is a partition of $V$, then $c(\pi)$ is the partition ($\{1,2,\ldots,|V_1|\}$, $\{\vert V_1\vert+1,\ldots,\vert V_1\vert+\vert V_2\vert\}$, $\ldots$,\{n-\vert V_k\vert+1,\ldots,n\})$. Thus, $c(\pi)$ depends only on the sizes of the cells of $\pi$ and their order. A canonical labelling map is a function $C$ such that for any graph $X$ with vertex set $V$, and partition $\pi$ of $V$, we have

N1.  $ C(X,\pi) = X^g $ for some  $ g \in S_n $ such that  $ \pi^g = c(\pi) $.

N2.  $ C(X^h, \pi^h) = C(X, \pi) $ for every  $ h \in S_n $.

The behaviour of \textit{nauty} can now be described. For input  $ (X,\pi) $, there are three outputs. One is the value of  $ C(X,\pi) $ for some fixed canonical labelling map  $ C $, the second is a permutation  $ g\in S_n $ such that  $ X^g=C(X,\pi) $ and  $ \pi^g=c(\pi) $, and the third is a set of generators for  $ \text{Aut}_{\pi}(X) $. The map  $ C $ computed by \textit{nauty} is designed to be efficiently computed rather than easily described. Fortunately, we will only need to know that it satisfies properties N1 and N2.

## 4. Graphs with a vertex-hereditary property.

In Section 2, we used the example of generating triangle-free graphs. It is clear that the same idea works for generation of graphs that possess some arbitrary vertex-hereditary property $\mathcal{P}$. Here, the adjective vertex-hereditary indicates that, for any graph $X$ with property $\mathcal{P}$, every induced subgraph of $X$ also has property $\mathcal{P}$. It will easily be seen that the requirement that $\mathcal{P}$ be vertex-hereditary can be relaxed to the requirement that $\mathcal{P}$ is held by at least one vertex-deleted subgraph of any non-trivial graph which holds it. In all cases, we will assume that $\mathcal{P}$ is invariant under isomorphism.

In this section we will look a little harder at this problem.

Let $X$ be any labelled graph with property $\mathcal{P}$. The order of $X$ is $o(X) = |V(X)|$, as usual. We will assume for definiteness that $V(X) = \{1, 2, \ldots, o(X)\}$ as in the previous section. If $o(X) > 1$, then the lower objects $L(X)$ are the pairs $\langle X, v \rangle$ for $v \in V(X)$. The trivial graph $K_1$ has $L(K_1) = \emptyset$; its isomorphism class is the only irreducible unlabelled object. The upper objects $U(X)$ are the pairs $\langle X, W \rangle$, where $W \subseteq V(X)$ is such that the graph $X_W$ formed by appending a new vertex to $X$ and joining it to the elements of $W$ has property $\mathcal{P}$.

The function $f$ is defined as follows. Suppose $\langle X, W \rangle \in U(X)$ and $\langle Y, v \rangle \in L(Y)$. Then $f(\langle Y, v \rangle) = \{\langle X, W \rangle^g \mid g \in G\}$, where $W$ is such that $Y = X_W$.

Since we are dealing with standard graph isomorphismisms, we can take the group $G$ to be any group which acts on the graphs of each order $n$ as the symmetric group of degree $n$, represented as the set of all possible permutations of the vertex set. The manner in which the actions on graphs of different orders are related in $G$ is immaterial; in practice there is little need to even define it.

We can now define a function $m$ satisfying conditions M1–M3. For purposes of computational efficiency, of which more in a moment, we begin with a function $\lambda$ defined on labelled graphs $X$ with property $\mathcal{P}$, such that

L1.  $ \emptyset \neq \lambda(X) \subseteq V(X) $;

L2. for any  $ g \in S_n $, we have  $ \lambda(X^g) = \lambda(X)^g $.

These conditions imply that $\lambda(X)$ is a nonempty union of orbits of Aut$(X)$. We could in fact take $\lambda(X) = V(X)$ for all $X$, but it will be more efficient to choose a smaller value—for example, the set of vertices of $X$ of maximum degree, or a set defined by some more stringent invariant property. In practice there is a trade-off between the time required to compute $\lambda(X)$ and the size of it.

Now define the function m as follows.

Let $X$ be a labelled graph with property $\mathcal{P}$. If $X$ has only one vertex, define $m(X) = \emptyset$. Otherwise, let $\pi = (\lambda(X), V(X) - \lambda(X))$ where the second cell is omitted if it is empty. Let $g \in S_n$ be such that $X^g = C(X, \pi)$ and $\pi^g = c(\pi)$, and let $W$ be the orbit of Aut$(X)$ which contains the vertex $1^{g^{-1}}$. Then define $m(X) = \{(X, v) \mid v \in W\}$.

Lemma 2. Under the conditions just described,  $ m(X) $ is well-defined and satisfies requirements M1–M3.

Proof. It is obvious that M1 and M2 are satisfied. To see that $m(X)$ is well-defined, suppose that $h$ is another permutation such that $X^h = C(X, \pi)$ and $\pi^h = c(\pi)$. Then $g^{-1}h$ is an automorphism of $X$ and so $1^{g^{-1}}$ and $1^{h^{-1}}$ lie in the same orbit of $X$. Finally, condition M3 follows from N2 and L2.

With some tuning, this method can be made quite fast. In Tables 1 and 2, we give



<table border=1 style='margin: auto; word-wrap: break-word;'><tr><td style='text-align: center; word-wrap: break-word;'>n</td><td style='text-align: center; word-wrap: break-word;'>general</td><td style='text-align: center; word-wrap: break-word;'>$ C_{3} $-free</td><td style='text-align: center; word-wrap: break-word;'>$ C_{4} $-free</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>1</td><td style='text-align: center; word-wrap: break-word;'>1</td><td style='text-align: center; word-wrap: break-word;'>1</td><td style='text-align: center; word-wrap: break-word;'>1</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>2</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>3</td><td style='text-align: center; word-wrap: break-word;'>4</td><td style='text-align: center; word-wrap: break-word;'>3</td><td style='text-align: center; word-wrap: break-word;'>4</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>4</td><td style='text-align: center; word-wrap: break-word;'>11</td><td style='text-align: center; word-wrap: break-word;'>7</td><td style='text-align: center; word-wrap: break-word;'>8</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>5</td><td style='text-align: center; word-wrap: break-word;'>34</td><td style='text-align: center; word-wrap: break-word;'>14</td><td style='text-align: center; word-wrap: break-word;'>18</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>6</td><td style='text-align: center; word-wrap: break-word;'>156</td><td style='text-align: center; word-wrap: break-word;'>38</td><td style='text-align: center; word-wrap: break-word;'>44</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>7</td><td style='text-align: center; word-wrap: break-word;'>1044</td><td style='text-align: center; word-wrap: break-word;'>107</td><td style='text-align: center; word-wrap: break-word;'>117</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>8</td><td style='text-align: center; word-wrap: break-word;'>12346</td><td style='text-align: center; word-wrap: break-word;'>410</td><td style='text-align: center; word-wrap: break-word;'>351</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>9</td><td style='text-align: center; word-wrap: break-word;'>274668</td><td style='text-align: center; word-wrap: break-word;'>1897</td><td style='text-align: center; word-wrap: break-word;'>1230</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>10</td><td style='text-align: center; word-wrap: break-word;'>12005168</td><td style='text-align: center; word-wrap: break-word;'>12172</td><td style='text-align: center; word-wrap: break-word;'>5069</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>11</td><td style='text-align: center; word-wrap: break-word;'>1018997864</td><td style='text-align: center; word-wrap: break-word;'>105071</td><td style='text-align: center; word-wrap: break-word;'>25181</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>12</td><td style='text-align: center; word-wrap: break-word;'>165091172592</td><td style='text-align: center; word-wrap: break-word;'>1262180</td><td style='text-align: center; word-wrap: break-word;'>152045</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>13</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>20797002</td><td style='text-align: center; word-wrap: break-word;'>1116403</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>14</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>467871369</td><td style='text-align: center; word-wrap: break-word;'>9899865</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>15</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>14232552452</td><td style='text-align: center; word-wrap: break-word;'>104980369</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>16</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>1318017549</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>17</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>19427531763</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>speed</td><td style='text-align: center; word-wrap: break-word;'>42000/sec</td><td style='text-align: center; word-wrap: break-word;'>21000/sec</td><td style='text-align: center; word-wrap: break-word;'>18000/sec</td></tr></table>

<div style="text-align: center;"><div style="text-align: center;">Table 1. Counts of general,  $ C_{3} $-free and  $ C_{4} $-free graphs</div> </div>


some examples of graph types generated by the author's program geng. In each case, the number of graphs produced per second on a Sun SPARCstation 20/71 computer at 75MHz is given. This number is approximately independent of the order of the graph for the practical range, though for much larger orders a linear time per graph is expected. geng is many times faster than earlier published methods [10, 20], and somewhat faster than other recent graph generators [17, 18].

Other published examples of this approach to graphs have included several types of Ramsey graph [14, 26, 32, 36].

## 5. Other examples for graphs and hypergraphs.

Instead of constructing graphs one vertex at a time, we could do it one edge at a time. The details are very similar: the upper objects consist of a graph and a distinguished pair of non-adjacent vertices, while the lower objects consist of a graph with a distinguished



<table border=1 style='margin: auto; word-wrap: break-word;'><tr><td style='text-align: center; word-wrap: break-word;'>n</td><td style='text-align: center; word-wrap: break-word;'>$ (C_3, C_4) $-free</td><td style='text-align: center; word-wrap: break-word;'>bipartite</td><td style='text-align: center; word-wrap: break-word;'>$ C_4 $-free bipartite</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>1</td><td style='text-align: center; word-wrap: break-word;'>1</td><td style='text-align: center; word-wrap: break-word;'>1</td><td style='text-align: center; word-wrap: break-word;'>1</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>2</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>3</td><td style='text-align: center; word-wrap: break-word;'>3</td><td style='text-align: center; word-wrap: break-word;'>3</td><td style='text-align: center; word-wrap: break-word;'>3</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>4</td><td style='text-align: center; word-wrap: break-word;'>6</td><td style='text-align: center; word-wrap: break-word;'>7</td><td style='text-align: center; word-wrap: break-word;'>6</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>5</td><td style='text-align: center; word-wrap: break-word;'>11</td><td style='text-align: center; word-wrap: break-word;'>13</td><td style='text-align: center; word-wrap: break-word;'>10</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>6</td><td style='text-align: center; word-wrap: break-word;'>23</td><td style='text-align: center; word-wrap: break-word;'>35</td><td style='text-align: center; word-wrap: break-word;'>21</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>7</td><td style='text-align: center; word-wrap: break-word;'>48</td><td style='text-align: center; word-wrap: break-word;'>88</td><td style='text-align: center; word-wrap: break-word;'>39</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>8</td><td style='text-align: center; word-wrap: break-word;'>114</td><td style='text-align: center; word-wrap: break-word;'>303</td><td style='text-align: center; word-wrap: break-word;'>86</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>9</td><td style='text-align: center; word-wrap: break-word;'>293</td><td style='text-align: center; word-wrap: break-word;'>1119</td><td style='text-align: center; word-wrap: break-word;'>182</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>10</td><td style='text-align: center; word-wrap: break-word;'>869</td><td style='text-align: center; word-wrap: break-word;'>5479</td><td style='text-align: center; word-wrap: break-word;'>440</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>11</td><td style='text-align: center; word-wrap: break-word;'>2963</td><td style='text-align: center; word-wrap: break-word;'>32303</td><td style='text-align: center; word-wrap: break-word;'>1074</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>12</td><td style='text-align: center; word-wrap: break-word;'>12066</td><td style='text-align: center; word-wrap: break-word;'>251135</td><td style='text-align: center; word-wrap: break-word;'>2941</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>13</td><td style='text-align: center; word-wrap: break-word;'>58933</td><td style='text-align: center; word-wrap: break-word;'>2527712</td><td style='text-align: center; word-wrap: break-word;'>8424</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>14</td><td style='text-align: center; word-wrap: break-word;'>347498</td><td style='text-align: center; word-wrap: break-word;'>33985853</td><td style='text-align: center; word-wrap: break-word;'>26720</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>15</td><td style='text-align: center; word-wrap: break-word;'>2455693</td><td style='text-align: center; word-wrap: break-word;'>611846940</td><td style='text-align: center; word-wrap: break-word;'>90883</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>16</td><td style='text-align: center; word-wrap: break-word;'>20592932</td><td style='text-align: center; word-wrap: break-word;'>14864650924</td><td style='text-align: center; word-wrap: break-word;'>340253</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>17</td><td style='text-align: center; word-wrap: break-word;'>202724920</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>1384567</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>18</td><td style='text-align: center; word-wrap: break-word;'>2322206466</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>6186907</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>19</td><td style='text-align: center; word-wrap: break-word;'>30743624324</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>30219769</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>20</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>161763233</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>21</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>946742190</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>22</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>6054606722</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>speed</td><td style='text-align: center; word-wrap: break-word;'>13000/sec</td><td style='text-align: center; word-wrap: break-word;'>19000/sec</td><td style='text-align: center; word-wrap: break-word;'>5500/sec</td></tr></table>

<div style="text-align: center;"><div style="text-align: center;">Table 2. Counts of  $ (C_{3}, C_{4}) $-free, bipartite, and  $ C_{4} $-free bipartite graphs</div> </div>


edge. An example from 1984 (but not published until 1995, see [9]) was a step in the generation of all cubic cages of girth 9.

More complicated operations than simple addition of elements can be used too. For example, the first construction of the cubic graphs on 20 vertices [33] used the operations of adding a path of arbitrary length between two vertices of degree 2, and of attaching a path of arbitrary length to one vertex of degree two with an arbitrary cycle fixed onto the other end of the path. This complicated process worked but was not very efficient. The main reason for the inefficiency was that the operation did not keep us within the class

of cubic graphs. We needed to also consider some graphs with degrees 2 and 3, which greatly expanded the search space. A much better approach [34] uses the operation of subdividing two edges and joining the two new vertices. The resulting algorithm is more than competitive with Brinkmann's totally different approach to cubic graph generation [5].

In some cases, careful choice of the function $m$ can have importance beyond mere efficiency. In [25], we show that no two graphs on 11 vertices have the same set of 11 vertex-deleted subgraphs. Since there are more than $10^9$ graphs to compare to each other, simply being able to generate them quickly is not enough. However, defining $m$ according to the isomorphism types of the vertex-deleted subgraphs, we can arrange that any pair of graphs forming a counterexample must appear as children of the same 10-vertex graph. This enables the comparisons to be done in small groups.

An example of hypergraph generation appeared in [27], and an example of digraph generation in [19].

A number of applications to graph generation, some with chemical motivation, have been implemented by Brinkmann and others [4, 6, 15].

Avis [1] states as a problem the generation of unrooted triangulations of the plane. It is clear (see [3]) that one can use the operation of deleting a vertex and triangulating the resulting face to reduce any triangulation to the smallest one ( $ K_4 $). With the help of linear-time isomorphism and automorphism algorithms, an amortised complexity of  $ O(n^2) $ per triangulation (or better) can be achieved. This process is ideal for our method, and results in a very fast generator (more than 70,000 graphs per second) [8].

## 6. Examples for non-graph objects.

A number of other applications of this method have been implemented. For example, [28] describes a method for generating block designs. The intermediate objects are the partial designs induced by a subset of the vertices. If  $ \langle W \rangle $ is that object defined by  $ W \subseteq V $, where  $ V $ is the set of all the points, then the lower objects have the form  $ (\langle W \cup \{v\} \rangle, v, 0) $ for  $ v \in V - W $ and the upper objects have the form  $ (\langle W \rangle, v, 1) $ for  $ v \in W $. The mapping  $ f $ merely takes  $ (\langle W \cup \{v\} \rangle, v, 0) $ to  $ (\langle W \cup \{v\} \rangle, v, 1) $. In plain terms, we proceed by adding one point at a time until we have them all. We have an implementation that will generate small designs efficiently. For example, the set of all 1508 2-(7,3,7) designs is made in about 2.5 minutes.

A much more extensive computation, using a similar method for some steps, succeeded in eliminating some classes of 2-(22, 8, 4) designs [29, 30]. (These are the smallest design parameters for which the question of existence remains unsettled.)

A similar approach makes Latin rectangles by augmenting with one row at a time.

The upper objects consist of pairs  $ \langle R, x \rangle $, where  $ R $ is a Latin rectangle and  $ x $ is a permutation disjoint from  $ R $ (i.e. a potential new row). The lower objects consist of Latin rectangles with a distinguished row. This was used in 1991 (unpublished) to verify all the tables presented in [22] as well as some additional results. More recently, to support the theoretical investigation in [35], the same method was used to generate Latin rectangles without intercalates (Latin subsquares of order 2). In Table 3, we give the numbers  $ L(k, n) $ and  $ L_0(k, n) $ for  $ n \leq 9 $, with a few exceptions. These are, respectively, the number of isotopy classes of  $ k \times n $ Latin rectangles and  $ k \times n $ intercalate-free Latin rectangles. An isotopy is an isomorphism induced by independent permutation of row, column and symbol names. Typical computation speeds were 700/second for  $ L(4, 9) $ and 60/second for  $ L_0(6, 9) $ (corrected to the same machine as before). Values of  $ L(k, n) $ for  $ n = 8, k \leq 5 $ were computed before (see [22]) but not published.

A special case of our method is described in [40], with examples as diverse as finding non-equivalent cliques in a graph and arcs, caps and flocks in finite geometries.

## 7. Estimation and Random Generation.

As described above, our method defined a set of rooted trees whose nodes are the unlabelled objects. Using standard methods we can estimate the sizes of the trees without generating them completely. One such method is the celebrated algorithm of Knuth [21] using random paths through the tree.

Another one involves assigning a probability $p_0, p_1, \ldots$ to each generation in the trees $(p_0$ for the roots, $p_1$ for the children of roots, etc.). Then we can add a stochastic filter to our generation: as each object of generation $i$ is made, reject it with probability $1 - p_i$. It is easily seen that each object of generation $i$ is constructed and accepted with probability exactly $p_0 p_1 \cdots p_i$, so the number of objects accepted divided by $p_0 p_1 \cdots p_i$ is an unbiased estimator of the total number of that generation.

For example, by this means the number of Steiner systems 2-(19,3,1) was estimated to be probably between  $ 1.1 \times 10^{10} $ and  $ 1.2 \times 10^{10} $, about 10 times larger than previously believed [41]. Another example was the estimation of the numbers of (4,5)−Ramsey graphs in [29].

If it is not true that all the objects of a given order appear at the same generation, this process needs to be extended before it is useful. We will leave out the details, but it is not hard to assign rejection probabilities based on the difference in order of an object and its parent, in such a way that the overall probability of appearance is an invariant of the order. In principle this covers all cases where the orders of the irreducible objects do not differ too much. Practical issues such as efficiency need to be considered for each application.



<table border=1 style='margin: auto; word-wrap: break-word;'><tr><td style='text-align: center; word-wrap: break-word;'>k</td><td style='text-align: center; word-wrap: break-word;'>n</td><td style='text-align: center; word-wrap: break-word;'>$ L(k,n) $</td><td style='text-align: center; word-wrap: break-word;'>$ L_{0}(k,n) $</td><td style='text-align: center; word-wrap: break-word;'>k</td><td style='text-align: center; word-wrap: break-word;'>n</td><td style='text-align: center; word-wrap: break-word;'>$ L(k,n) $</td><td style='text-align: center; word-wrap: break-word;'>$ L_{0}(k,n) $</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>1</td><td style='text-align: center; word-wrap: break-word;'>0</td><td style='text-align: center; word-wrap: break-word;'>5</td><td style='text-align: center; word-wrap: break-word;'>7</td><td style='text-align: center; word-wrap: break-word;'>6941</td><td style='text-align: center; word-wrap: break-word;'>129</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>3</td><td style='text-align: center; word-wrap: break-word;'>1</td><td style='text-align: center; word-wrap: break-word;'>1</td><td style='text-align: center; word-wrap: break-word;'>6</td><td style='text-align: center; word-wrap: break-word;'>7</td><td style='text-align: center; word-wrap: break-word;'>3479</td><td style='text-align: center; word-wrap: break-word;'>14</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>3</td><td style='text-align: center; word-wrap: break-word;'>3</td><td style='text-align: center; word-wrap: break-word;'>1</td><td style='text-align: center; word-wrap: break-word;'>1</td><td style='text-align: center; word-wrap: break-word;'>7</td><td style='text-align: center; word-wrap: break-word;'>7</td><td style='text-align: center; word-wrap: break-word;'>564</td><td style='text-align: center; word-wrap: break-word;'>4</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>4</td><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>1</td><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>8</td><td style='text-align: center; word-wrap: break-word;'>7</td><td style='text-align: center; word-wrap: break-word;'>3</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>3</td><td style='text-align: center; word-wrap: break-word;'>4</td><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>0</td><td style='text-align: center; word-wrap: break-word;'>3</td><td style='text-align: center; word-wrap: break-word;'>8</td><td style='text-align: center; word-wrap: break-word;'>370</td><td style='text-align: center; word-wrap: break-word;'>95</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>4</td><td style='text-align: center; word-wrap: break-word;'>4</td><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>0</td><td style='text-align: center; word-wrap: break-word;'>4</td><td style='text-align: center; word-wrap: break-word;'>8</td><td style='text-align: center; word-wrap: break-word;'>93561</td><td style='text-align: center; word-wrap: break-word;'>5378</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>5</td><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>1</td><td style='text-align: center; word-wrap: break-word;'>5</td><td style='text-align: center; word-wrap: break-word;'>8</td><td style='text-align: center; word-wrap: break-word;'>4735238</td><td style='text-align: center; word-wrap: break-word;'>43011</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>3</td><td style='text-align: center; word-wrap: break-word;'>5</td><td style='text-align: center; word-wrap: break-word;'>3</td><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>6</td><td style='text-align: center; word-wrap: break-word;'>8</td><td style='text-align: center; word-wrap: break-word;'>29163047</td><td style='text-align: center; word-wrap: break-word;'>28968</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>4</td><td style='text-align: center; word-wrap: break-word;'>5</td><td style='text-align: center; word-wrap: break-word;'>3</td><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>7</td><td style='text-align: center; word-wrap: break-word;'>8</td><td style='text-align: center; word-wrap: break-word;'>13302311</td><td style='text-align: center; word-wrap: break-word;'>1194</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>5</td><td style='text-align: center; word-wrap: break-word;'>5</td><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>1</td><td style='text-align: center; word-wrap: break-word;'>8</td><td style='text-align: center; word-wrap: break-word;'>8</td><td style='text-align: center; word-wrap: break-word;'>1676267</td><td style='text-align: center; word-wrap: break-word;'>14</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>6</td><td style='text-align: center; word-wrap: break-word;'>4</td><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>9</td><td style='text-align: center; word-wrap: break-word;'>8</td><td style='text-align: center; word-wrap: break-word;'>4</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>3</td><td style='text-align: center; word-wrap: break-word;'>6</td><td style='text-align: center; word-wrap: break-word;'>16</td><td style='text-align: center; word-wrap: break-word;'>6</td><td style='text-align: center; word-wrap: break-word;'>3</td><td style='text-align: center; word-wrap: break-word;'>9</td><td style='text-align: center; word-wrap: break-word;'>2877</td><td style='text-align: center; word-wrap: break-word;'>692</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>4</td><td style='text-align: center; word-wrap: break-word;'>6</td><td style='text-align: center; word-wrap: break-word;'>56</td><td style='text-align: center; word-wrap: break-word;'>7</td><td style='text-align: center; word-wrap: break-word;'>4</td><td style='text-align: center; word-wrap: break-word;'>9</td><td style='text-align: center; word-wrap: break-word;'>8024046</td><td style='text-align: center; word-wrap: break-word;'>440310</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>5</td><td style='text-align: center; word-wrap: break-word;'>6</td><td style='text-align: center; word-wrap: break-word;'>40</td><td style='text-align: center; word-wrap: break-word;'>5</td><td style='text-align: center; word-wrap: break-word;'>5</td><td style='text-align: center; word-wrap: break-word;'>9</td><td style='text-align: center; word-wrap: break-word;'>-</td><td style='text-align: center; word-wrap: break-word;'>36922345</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>6</td><td style='text-align: center; word-wrap: break-word;'>6</td><td style='text-align: center; word-wrap: break-word;'>22</td><td style='text-align: center; word-wrap: break-word;'>1</td><td style='text-align: center; word-wrap: break-word;'>6</td><td style='text-align: center; word-wrap: break-word;'>9</td><td style='text-align: center; word-wrap: break-word;'>-</td><td style='text-align: center; word-wrap: break-word;'>288988221</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>7</td><td style='text-align: center; word-wrap: break-word;'>4</td><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>7</td><td style='text-align: center; word-wrap: break-word;'>9</td><td style='text-align: center; word-wrap: break-word;'>-</td><td style='text-align: center; word-wrap: break-word;'>145462959</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>3</td><td style='text-align: center; word-wrap: break-word;'>7</td><td style='text-align: center; word-wrap: break-word;'>56</td><td style='text-align: center; word-wrap: break-word;'>18</td><td style='text-align: center; word-wrap: break-word;'>8</td><td style='text-align: center; word-wrap: break-word;'>9</td><td style='text-align: center; word-wrap: break-word;'>-</td><td style='text-align: center; word-wrap: break-word;'>2807766</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>4</td><td style='text-align: center; word-wrap: break-word;'>7</td><td style='text-align: center; word-wrap: break-word;'>1398</td><td style='text-align: center; word-wrap: break-word;'>112</td><td style='text-align: center; word-wrap: break-word;'>9</td><td style='text-align: center; word-wrap: break-word;'>9</td><td style='text-align: center; word-wrap: break-word;'>-</td><td style='text-align: center; word-wrap: break-word;'>9802</td></tr></table>

<div style="text-align: center;"><div style="text-align: center;">Table 3. Counts of Latin rectangles and intercalate-free Latin rectangles</div> </div>


Beyond approximate counting, we can make an unbiased estimate of the expectation of any random variable defined on a class of unlabelled objects suitable for our method. If we have arranged that every object of a given order has the same probability of appearing, it is also true that the expectation over accepted objects is the same as the expectation over all unlabelled objects of that order.

More formally, suppose that  $ \mathcal{X} $ is the set of all possible output objects, but that we have installed a stochastic filter such that each member of  $ \mathcal{X} $ has probability  $ p $ of appearing in the output. Suppose  $ f(X) $ is some numerical property we wish to investigate. Applying the filtered generation process, we obtain a set of output objects, say  $ \mathcal{X}_1 $. It is easy to see that  $ |\mathcal{X}_1|/p $ is an unbiased estimator of  $ |\mathcal{X}| $, and that

 $$ \sum_{X\in\mathcal{X}_{1}}f(X)/|\mathcal{X}_{1}| $$ 

is an unbiased estimator of the expectation  $ E(f) $ if  $ \mathcal{X}_1 \neq \emptyset $. Estimation of the variance

of $f$ is not so easy, as the elements of $\mathcal{X}$ do not have pairwise independent probability of appearing in $\mathcal{X}_{1}$. We can solve this problem by running the generation process again, to obtain a second set $\mathcal{X}_{2}$. Since $\mathcal{X}_{1}$ and $\mathcal{X}_{2}$ were obtained independently, we have that

 $$ \frac{\sum_{X_{1}\in\mathcal{X}_{1}}\sum_{X_{2}\in\mathcal{X}_{2}}\left(f(X_{1})-f(X_{2})\right)^{2}}{2|\mathcal{X}_{1}||\mathcal{X}_{2}|} $$ 

is an unbiased estimator of  $ var(f) $, provided  $ \mathcal{X}_1, \mathcal{X}_2 \neq \emptyset $. Obviously these estimates can be sharpened by repetition. No analysis of the quality of this method of estimation has been done in a general setting, though it should be possible.

ERRATUM: The two claims just above (given by the displayed equations) are not correct. What is true is that  $ \sum_{X \in \mathcal{X}_1} f(X)/p $ is an unbiased estimator of  $ E(f)|\mathcal{X}| $. Dividing this by an unbiased estimator of  $ |\mathcal{X}| $ (the case of  $ f(X) = 1 $ always) does not give an unbiased estimator of  $ E(f) $. However, if we have a sequence of estimates of  $ E(f)|\mathcal{X}| $ and a sequence of estimates of  $ |\mathcal{X}| $, their ratio converges to  $ E(f) $ almost surely. So the claims are true in a certain asymptotic sense.

This approach does not immediately lead to an algorithm for random generation of unlabelled objects in the usual sense (one at a time). Techniques exist which can do this in principle [39], but efficiency is likely to be a severe drawback for the type of problem we are considering.

## 8. Parallelization.

Since our method divides the computation into a clean forest structure, parallelization on a MIMD computer is easy. Non-intersecting subtrees are completely independent, and so can be generated on separate processors if desired.

In most practical applications, adequate partitioning can be obtained by drawing a line across the search forest at some level such that the number of objects at that level is significantly larger than the number of processors, but small enough for them to be computed quickly. For example, if we are generating all 11-vertex graphs, we can draw a line at 8 vertices. It takes less than one second to generate all 12346 8-vertex graphs, so this can be done independently by each processor. Each processor counts the 8-vertex graphs 0,1,2,\ldots as they are made, and proceeds to generate all the descendants of those whose ordinals are congruent to  $ i \mod p $, where i is the index of the processor and p is the number of processors. In the 11-vertex example, the wastage from repeated computations is much less than one percent, and the elapsed time for 20 processors is about 18 times less than for one processor.

In some rare cases, there may be no “line” satisfying the above criteria. Those cases can usually be handled by using two lines several levels apart. It is also possible to

devise a strategy where the line dynamically adjusts its own level, but we shall leave such topics for another time.

## 9. Closing remarks.

The current version of nauty, as well as the program geng and similar utilities will always be available via the author's home page: http://cs.anu.edu.au/~bdm.

I wish to thank Gunnar Brinkmann, Mark Ellingham, Reinhard Laue and Gordon Royle for very helpful discussions.

#### References.

[1] D. Avis, Generating rooted triangulations without repetitions, Algorithmica, 16 (1996) 618–632.

[2] D. Avis and K. Fukuda, Reverse search for enumeration, Discrete Appl. Math., 6 (1996) 21–46.

[3] V. Batagelj, Inductive classes of cubic graphs, in “Collection: Finite and infinite sets”, Colloq. Math. Soc. Janos Bolyai, 37 (Eger, 1981) 89–101.

[4] S. Brandt, G. Brinkmann and T. Harmuth, The generation of maximal triangle-free graphs, submitted.

[5] G. Brinkmann, Fast generation of cubic graphs, J. Graph Theory, 23 (1996) 139–149.

[6] G. Brinkmann, The combinatorial enumeration of hydrocarbon structures, in preparation.

[7] G. Brinkmann and A. W. M. Dress, A constructive enumeration of fullerenes,  $ J.\ Algorithms, 23\ (1997)\ 345-358 $.

[8] G. Brinkmann and B. D. McKay, Fast generation of non-isomorphic planar cubic graphs, in preparation.

[9] G. Brinkmann, B. D. McKay and C. Saager, The smallest cubic graphs of girth nine, Combinatorics Probability and Computing, 4 (1995) 317–330.

[10] R. D. Cameron, C. J. Colbourn, R. C. Read and N. C. Wormald, Cataloguing the graphs on 10 vertices, J. Graph Theory, 9 (1985) 551–562.

[11] J. H. Dinitz, D. Garnick and B. D. McKay, There are 526,915,620 nonisomorphic one-factorizations of  $ K_{12} $, J. Combinatorial Designs, 2 (1994) 273–285.

[12] I. A. Faradzev, Generation of nonisomorphic graphs with a given degree sequence (Russian), in “Algorithmic Studies in Combinatorics” (Nauka, Moscow, 1978) 11–19.

[13] I. A. Faradzev, Constructive enumeration of combinatorial objects. Problemes Combinatoires et Theorie des Graphes Colloque Internat. CNRS 260. CNRS Paris (1978)

131-135.

[14] R. J. Faudree and B. D. McKay, A conjecture of Erdős and the Ramsey number  $ r(W_6) $, J. Combinatorial Math. and Combinatorial Comput., 13 (1993) 23–31.

[15] P. W. Fowler, D. Mitchell and G. Brinkmann, Electronic and Steric factors in the stability of proto-fullerene hydrocarbons, in “The chemical physics of the fullerenes 10 (and 5) years later” (ed. W. Andreoni; Kluwer, 1995).

[16] L. A. Goldberg, Efficient algorithms for listing unlabeled graphs, J. Algorithms, 13 (1992) 128–143.

[17] R. Grund, Konstruktion molekularer Graphen mit gegebenen Hybridisierung und überlappungsfreien Fragmenten, Bayreuther Math. Schriften, 49 (1995) 1–113.

[18] T. Grüner, R. Laue and M. Meringer, Algorithms for group actions: homomorphism principle and orderly generation applied to graphs, preprint 1995.

[19] Jun Hu, A. H. MacDonald and B. D. McKay, Correlations in two-dimensional vortex liquids, Physical Review B, 149 (1994) 15263–15270.

[20] A. Kerber, R. Laue, R. Hager and W. Weber, Cataloging graphs by generating uniformly them at random, J. Graph Theory, 14 (1990) 559–563.

[21] D. E. Knuth, Estimating the efficiency of backtrack programs, Mathematics of Computation, 29 (1975) 121–136.

[22] G. Kolesova, C. W. H. Lam and L. Thiel, On the number of  $ 8 \times 8 $ Latin squares,  $ J $. Combinatorial Theory, Ser. A, 54 (1990) 143–148.

[23] B. D. McKay, Practical graph isomorphism, 10th. Manitoba Conference on Numerical Mathematics and Computing (Winnipeg, 1980); Congressus Numerantium, 30 (1981) 45–87.

[24] B. D. McKay, nauty User's Guide (version 1.5), Tech. Rpt. TR-CS-90-02, Dept. Computer Science, Austral. Nat. Univ. (1990).

[25] B. D. McKay, Small graphs are reconstructible, Australasian J. Combin., **15** (1997) 123–126.

[26] B. D. McKay and S. P. Radziszowski, A new upper bound for the Ramsey number  $ R(5,5) $, Australasian  $ J.\ Combinatorics, \mathbf{5} $ (1991) 13–20.

[27] B. D. McKay and S. P. Radziszowski, The first classical Ramsey number for hypergraphs is computed, Proceedings of the Second Annual ACM-SIAM Symposium on Discrete Algorithms, SODA'91, San Francisco, (1991) 304–308.

[28] B. D. McKay and S. P. Radziszowski, There are no 4-(12,6,6) designs, in Computational and Constructive Design Theory (ed. W. Wallis) (Kluwer Academic, 1996).

[29] B. D. McKay and S. P. Radziszowski, Towards deciding the existence of 2-(22,8,4) designs, J. Combin. Math. and Combin. Computing, 22 (1996) 211–222.

[30] B. D. McKay and S. P. Radziszowski, 2-(22,8,4) designs have no blocks of type 3, J. Combin. Math. and Combin. Computing, to appear.

[31] B. D. McKay and S. P. Radziszowski,  $ R(4,5) = 25 $, J. Graph Theory, 19 (1995) 309–322.

[32] B. D. McKay and S. P. Radziszowski, Subgraph counting identities and Ramsey numbers, J. Combinatorial Theory, Ser. B, 69 (1997) 193–209.

[33] B. D. McKay and G. F. Royle, Constructing the cubic graphs on up to 20 vertices, Ars Combinatoria, 21A (1986) 129–140.

[34] B. D. McKay and S. Sanjmyatav, Fast generation of cubic graphs by edge addition, in preparation.

[35] B. D. McKay and I. M. Wanless, Most Latin squares have many subsquares, in preparation.

[36] B. D. McKay and Zhang K. M., The value of the Ramsey number  $ \mathbb{R}(3,8) $, J. Graph Theory,  $ \mathbf{16} $ (1992) 99–105.

[37] M. Meringer, Erzeugung regulärer Graphen, Diplomarbeit, Univ. Bayreuth, 1996.

[38] R. C. Read, Every one a winner, Annals Discrete Math., 2 (1978) 107–120.

[39] P. R. Rosenbaum, Sampling the leaves of a tree with equal probabilities, J. Amer. Stat. Assoc., 88 (1993) 1455–1457.

[40] G. F. Royle, An orderly algorithm and some applications in finite geometry, Discrete Math., to appear.

[41] D. R. Stinson and H. Ferch, 2000000 Steiner triple systems of order 19, Math. Comp., 44 (1985), 533–535.

