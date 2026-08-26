# Computer assisted discharging procedure on planar graphs: application to 2-distance coloring 

Hoang La1 and Petru Valicov1

1LIRMM, Université de Montpellier, CNRS, Montpellier, France 

February 15, 2022

## Abstract 

Using computational techniques we provide a framework for proving results on subclasses of planar graphs via discharging method. The aim of this paper is to apply these techniques to study the 2-distance coloring of planar subcubic graphs. Applying these techniques we show that every subcubic planar graph G of girth at least 8 has 2-distance chromatic number at most 6.
The discharging method is a very common tool used for proving coloring results on sparse graphs. At heart, it is a counting argument that guarantees the existence of (easily) colorable structures in a given sparse graph. Such structures are commonly named reducible configurations as they cannot appear in a minimal counterexample to a desired theorem. A typical counting argument in the discharging method consists in translating the global sparseness of the graph into local weights, called charges. For instance, a charge can be the degree of a vertex or the size of a face (when the graph is planar). The goal then is to obtain, through a clever redistribution of these charges, a contradiction by showing that there exists a reducible configuration in a minimal counterexample.This redistribution is done via discharging rules. See the survey of Cranston and West [6] for more detailed explanation.
The limit of this method is achieved when one needs to consider a large amount of case distinctions in a proof. This happens essentially for two main reasons: the coloring of a configuration involves a complicated case analysis, or the set of reducible configurations needed in the proof is (too) large. Hence, using computer assistance seems to be the most natural way to overcome this hurdle. Showing that a configuration is reducible is very dependent on the type of coloring. On the other hand, generating a set of unavoidable configurations is more dependent on the class of graphs. The most famous example of computer assistance in discharging is the proof of the Four Color Theorem [1,2,9]. In this paper, we present an algorithm that, given a particular set of discharging rules, generates all to-be-reduced configurations for planar graphs. We implemented this algorithm and applied it to show the 2-distance colorability of a subclass of subcubic planar graphs. The source code can be found at https://gite.lirmm.fr/discharging/planar-graphs.
Before going into the details of 2-distance coloring problems, we wish to highlight that, even though the majority of the paper deals with the technicality of this particular problem, our algorithm is independent from the coloring problem.
A 2-distance k-coloring of a graph $G=(V,E)$ is a map φ$:V\rightarrow\{1,2,\ldots,k\}$ such that no pair of vertices at distance at most 2 receives the same color $c\in\{1,2,\ldots,k\}$ . Wegner [11] conjectured that subcubic planar graphs are 7-colorable. This conjecture was proved by two independent group of authors, the first one using a graph decomposition (Thomassen [10]), the second one using a computer-assisted discharging method (Hartke et al. [7]). The authors in [7] used computer assistance to 2-distance color a given set of large configurations.Our approach differs as we use the computer in order to generate the set of configurations needed to be reduced (according to the discharging rules) instead. Moreover, for our specific problem, the reducible configurations are not always colorable by computer with a naive exhaustive precoloring extension algorithm (see discussion after Lemma 10).
The 2-distance colorability of planar graphs with high girth is extensively studied in the literature. See [8]for a detailed state of art. We focus on the case of subcubic graphs. In 2008, Cranston and Kim proved the following result:

Theorem 1 ([5]). Let G be a planar subcubic graph with girth $g\geq9$ . Then $\chi^{2}(G)\leq6$ 

Note that their result also applies for the list version of the problem. We improve Theorem 1 by lowering the bound on the girth. Our proof relies heavily on the assumption that the colors are taken from the same set of six colors, thus it does not seem to be extendable to the list version of the problem.

#### Theorem 2. Let G be a planar subcubic graph with girth $g\geq8$ . Then $\chi^{2}(G)\leq6$ 

The proof is done by induction on the order of the graph using the discharging method. We will assume a minimum counterexample and show a set of reducible configurations which it cannot contain (Section 2)Then, using Euler's formula, we define a distribution of charges on the vertices and faces of this hypothetical counterexample such that the total amount of charges is negative. In order to obtain a non-negative total amount of charges on the vertices, we use the same distribution of charges on the vertices as in the proof of Theorem 1 (Section 3.1). With this distribution, the only faces with negative charge are of length 8. With the assistance of a computer program, we list each possible close neighbourhoods around a face of length 8. For each of these neighborhoods, our algorithm shows that either it contains a reducible configuration or it can get enough charge from its incident vertices (Section 3.2). This leads to a contradiction.

In Section 4, we discuss the tightness of Theorem 2 and possible extensions. Finally, in Section 5, we explain how to use our algorithm to solve problems on other subclasses of planar graphs.

Notations: In the following, we only consider plane graphs that is planar graphs together with their embedding into the plane. For a plane graph G, we denote V, E, F the sets of vertices, edges and faces respectively. We denote $d(v)$ (resp.$d(f))$ the degree of vertex $v\in V$ (resp. the size of face $f\in F)$ 1.

Some more notations:

• A d-vertex is a vertex of degree d.

• A d-face is a face of size d.

•A k-path is a path of length $k+1$ where the k internal vertices are 2-vertices.

A $(k_{1},k_{2},k_{3})$ |-vertex is a 3-vertex incident to a $k_{1}\mathrm{-p a t h}$ , a k2-path and a $k_{3}\mathrm{-p a t h}$ .

Recall that in the whole paper we do a 2-distance 6-coloring. Thus, for a vertex v, we denote $L(v)$ the set of available colors from $\{a,b,c,d,e,f\}$ . For convenience, in the figures a vertex v will be represented by a circle labeled v. Additionally, when a lower bound on $|L(v)|$ is known, it will be depicted on the figure. For example,the graph depicted in Figure li is a path v1v2v3v4 with the following size of lists of available colors:$|L(v_{1})|\geq2$ 

$\left|L(v_{2})\right|\geq3,\left|L(v_{3})\right|\geq2,\left|L(v_{4})\right|\geq2$ 



We will also say that a vertex u sees another vertex v if v is at distance at most 2 from u.

## 1 Useful observations and lemmata 

Here we show some colorable and non-colorable configurations, that is graphs together with lists of available colors for each vertex. These observations will be extensively used in Section 2.

### Lemma 1. The graphs depicted in Fiqures 1i to 1xv are 2-distance colorable

Proof. In the proofs of this section, whenever the size of a list $|L(v)|\geq k$ we assume that $|L(v)|=k$ by arbitrarily removing the extra colors from the list. One can easily observe that these proofs will hold for the case when 

$|L(v)|>k$ 



We will give the proofs for each figure in order:

Proof of Figure 1i.${\mathrm{I f~}}v_{1}$ and v4 can be colored with the same color, then finish by coloring $v_{2}$ , v3 in this order.Otherwise, since $L(v_{1})\cap L(v_{4})=\emptyset$ we have $|L(v_{1})\cup L(v_{4})|\geq4$ , so one can apply Hall's Theorem.()

Proof of Figure 1ii. If $L(v_{4})\neq L(v_{5})$ , then color $v_{5}$ with $x\notin L(v_4)$ and get Figure li, so we are done.Otherwise, color $v_{3}$ with a color $y\notin L(v_{5})\cup L(v_{4})$ . Then color $v_{1}$ , v2, v4,$v_{5}$ , in this order.()

Proof of Figure 1iii. If $L(v_{1})\neq L(v_{3})$ ,then we color $v_{1}$ with $x\notin L(v_{3})$ and get Figure lii. Otherwise, color $v_{2}$ with a color $y\notin L(v_{3})\cup L(v_{1})$ ,then color v3, v4, v5,$v_{6}$ using Figure li and finish by coloring vertex v1.()

Proof of Figure 1iv. Observe that $L(v_{3})=L(v_{4})$ because if not we color $v_{4}$ with $x\notin L(v_{3})$ and we get Figure 1i.Thus color $v_{3}^{\prime}$ with $y\notin L(v_{3})$ and get Figure li again ()

Proof of Figure 1v. If $L(v_{2})\neq L(v_{4})$ , then one could color $v_{4}$ with $x\notin L(v_{2})$ , then by Figure li we are done.Otherwise, since $|L(v_{3}^{\prime})|\geq3$ , color $v_{3}^{\prime}$ with a color $y\notin L(v_{4})\cup L(v_{2})$ . Then again by Figure li we are done. ()Proof of Figure 1vi. Observe that there exists $x\in L(v_{3}^{\prime})\setminus L(v_{2})$ . Thus $x\in L(v_{4})$ as otherwise one could color $v_{3}^{\prime}$ with x and get Figure lii. Hence $x\in L(v_{5})$ , as otherwise one could color $v_{4}$ with $x.$ color vertices $v_{1},v_{2},v_{3},v_{3}^{\prime}$ ;by Figure li and finish by coloring vertex $v_{5}$ . Therefore, we color $v_{3}^{\prime}$ and $v_{5}$ with x and we get Figure i. ()

Proof of Figure 1vii. First observe that $L(v_{1})\subset L(v_{2}^{\prime})$ 1. Otherwise, by coloring $v_{3}$ with $x\notin L(v_{1})$ and coloring v4,$v_{3}^{\prime}$ and $v_{2}$ in this order, one could finish with vertices $v_{1}$ and $v_{2}^{\prime}$ which see the same colored vertices while $L(v_{1})\not\subset L(v_{2}^{\prime})$ . Now, suppose $L(v_{3})\neq L(v_{2}^{\prime})$ and color vertex v3 with y $L(v_{2}^{\prime})\supset L(v_{1})$ 1. Then color v4,$v_{3}^{\prime}$ , v2,v1,$v_{2}^{\prime}$ in this order. Therefore $L(v_{3})=L(v_{2}^{\prime})\supset L(v_{1})$ and we color $v_{2}$ with $z\notin L(v_{3})$ and finish by coloring v4,$v_{3}^{\prime},v_{3},v_{1},v_{2}^{\prime}$ in this order.()

Proof of Figure 1viii.First note that $L(v_{4})=L(v_{5})$ as otherwise by coloring v5 with $x\notin L(v_{4})$ we get Figure 1vii. If $L(v_{5})\subset L(v_{3}^{\prime})$ ,then we color vertex v3 with $y\notin L(v_{3}^{\prime})$ and v1, v2, v2, v4, v5,$v_{3}^{\prime}$ in this order. We conclude that $|L(v_{3}^{\prime})\setminus L(v_{5})|\geq2$ . Thus by replacing $L(v_{3}^{\prime})$ with $L(v_{3}^{\prime})\setminus L(v_{5})$ and $L(v_{3})$ with $L(v_{3})\setminus L(v_{5})$ ,we can color vertices $v_{1},v_{2},v_{2}^{\prime},v_{3},v_{3}^{\prime}$ by Figure lv and finish by coloring vertices $v_{4}$ and v5.(□)

Proof of Figure 1ix. Suppose $L(v_{2})\neq L(v_{3}')$ .  Then restrict the list of colors of $v_{3}$ to $L(v_{3})\setminus L(v_{1})$ ,color vertices v3, v4, v4, v5 and v6 by Figure 1v and finish by coloring $v_{3}^{\prime}$ ,$v_{2}$ and $v_{1}$ in this order. Therefore, we have $L(v_{2})=L(v_{3}^{\prime})$ . Now, if $L(v_{5})\neq L(v_{6})$ ,then we color vertex $v_{4}$ with $x\notin L(v_{3}^{\prime})$ ,color $v_{5}$ and $v_{6}$ (because theirs lists are different) and finish by coloring $v_{4}^{\prime}$ , v3, v1,$v_{2}$ and $v_{3}^{\prime}$ in this order. Thus we have $L(v_{5})=L(v_{6})$ . Color vertex $v_{3}$ with $y\notin L(v_{2})=L(v_{3}^{\prime})$ . If $y\in L(v_{6})$ ,then color vertex $v_{6}$ with y and finish by coloring v5, v4, v4, v1,v2,$v_{3}^{\prime}$ in this order. If $y\notin L(v_{6})=L(v_{5})$ , then color $v_{4}^{\prime}$ , v4, v5, v6 by Figureliandfinishby coloringv1, v,$v_{3}^{\prime}$ in this order.()

Proof of Fiqure 1x. If $L(v_{1})\not\subset L(v_{2})$ 1, then by coloring v1 with $y\notin L(v_{2})$ we get Figure 1viii. Hence, we have w.l.o.g.$L(v_{1})=\{a,b\}$ and $L(v_{2})=\{a,b,c\}$ 



If $L(v_{2})\not\subset L(v_{3})$ 1, then we restrict $L(v_{3}){~}{\operatorname{t o}}{~}L(v_{3})\setminus L(v_{2})$ . Observe that $|L(v_{3})\setminus L(v_{2})|\geq3$ . Now, we look at the two following cases:

•When $L(v_{3}^{\prime})=L(v_{3}^{\prime\prime})$ , we color v3 with x $L(v_{3}^{\prime})$ and then v5, v4, v4, v3, v′, v2, v1 in this order.

• When $L(v_{3}^{\prime})\neq L(v_{3}^{\prime\prime})$ ,we color $v_{3}^{\prime\prime}$ with $y\notin L(v_{3}^{\prime})$ and we obtain Figure 1v. We color v2 and v1 last.

So,$L(v_{2})\subset L(v_{3})$ . We can thus assume w.l.o.g. that $L(v_{3})=\{a,b,c,d,e\}$ 

If $d\notin L(v_{3}^{\prime})\cup L(v_{3}^{\prime\prime})$ ,then we color $v_{3}$ with $d,$ thenv5, v′, v4, v3, v′, v2, v1 in this order. The same holds for e. So, we must have $\{d,e\}\subseteq L(v_{3}^{\prime})\cup L(v_{3}^{\prime\prime})$ 



If $L(v_{3}^{\prime})=L(v_{3}^{\prime\prime})$ , then due to the previous observation,$L(v_{3}^{\prime})=L(v_{3}^{\prime\prime})=\{d,e\}$ . In this case, we color v with $c,$ then $v_{5},v_{4}^{\prime},v_{4},v_{3}^{\prime},v_{3}^{\prime\prime},v_{2},v_{1}$ in this order. As a result,$L(v_{3}^{\prime})\neq L(v_{3}^{\prime\prime})$ 



If $L(v_{3}^{\prime})\subset L(v_{2})$ , then we must have $L(v_{3}^{\prime\prime})=\{d,e\}$ ·. We then color v3 with , then v′, v5, v′4, v4, v′3, v2, v1in this order.



If $L(v_{3}^{\prime})\not\subset L(v_{3})$ ,then $f\in L(v_{3}^{\prime})$ 1. We color $v_{3}^{\prime}$ with f, then $v_{3}^{\prime\prime}$ and $v_{5}$ . We can then finish coloring $v_{1}$ , v2,v3, v4,$v_{4}^{\prime}$ by Figure 1ii. We can thus assume w.l.o.g that $d\in L(v_{3}^{\prime})$ 



If $c\notin L(v_{3}^{\prime})$ 1, then we color v2 with c, v4 with $x\in L(v_{4})\setminus L(v_{3}^{\prime})$ 1, and v5, v4, v3, v1 in this order. We can finish by coloring $v_{3}^{\prime}$ and $v_{3}^{\prime\prime}$ since $L(v_{3}^{\prime})\neq L(v_{3}^{\prime\prime})$ . So,$c\in L(v_{3}^{\prime})$ 1.



To summarize the previous observations, we have $L(v_{1})=\{a,b\},\:L(v_{2})=\{a,b,c\},\:L(v_{3})=\{a,b,c,d,e\}$ $L(v_{3}^{\prime})=\{c,d\}$ and $e\in L(v_{3}^{\prime\prime})$ 1. We color $v_{3}^{\prime\prime}$ with e. We restrict $L(v_{3})$ to $\{c,d\}$ . We color $v_{3}^{\prime}$ , v3, v4, v4, v5 by Figure lv. Finally, we finish by coloring $v_{2}$ and $v_{1}$ in this order.()

Proof of Figure 1xi. If $L(v_{2})\neq L(v_{1})$ ,then color v2 with $x\notin L(v_{1})$ , color vertices $v_{4}^{\prime}$ , v4, v5, v6 by Figure 1i and finish with v3 and v1.$\operatorname{I f}\;L(v_{2})=L(v_{1})$ i, then by restricting the list of colors of v3 to $L(v_{3})\setminus L(v_{2})$ 1, we color vertices v3, v4,$v_{4}^{\prime}$ , v5, v6 by Figure 1v and finish with $v_{2}$ and $v_{1}$ .(□)

Proof of Figure 1xii. Observe that $L(v_{1})=L(v_{2})$ since otherwise one could color $v_{1}$ with $x\notin L(v_{2})$ and get Figure 1vi. Therefore, we restrict the list of colors of $v_{3}$ to $L(v_{3})\setminus L(v_{2})$ 1. We color then $v_{3}$ , v4,$v_{4}^{\prime}$ , v5, v6 by Figure lv and fi nish with $v_{2}$ and $v_{1}$ .()

Proof of Figure 1xiii. If $L(v_{5})\neq L(v_{6})$ ,then by coloring $v_{6}$ with $x\notin L(v_{5})$ , one could finish by Figure lii. Thus $L(v_{5})=L(v_{6})$ and we restrict the list of colors of $v_{4}$ to $L(v_{4})\setminus L(v_{5})$ , color vertices v1, v2, v3,$v_{4}$ by Figure 1i and finish with $v_{5}$ and v6.()

Proof of Figure 1xiv. Observe that $L(v_{1})=L(v_{2})$ as otherwise by coloring v2 with $x\notin L(v_1)$ ,one could color v3, v4, v5, v6, v7 by Figure lii and finish by coloring v1. Therefore, color v3 with $y\notin L(v_{2})\cup L(v_{1})$ , color v4, v5, v6, v7 by Figure li and finish by coloring v2, v1 in this order.()

Proof of Fiqure 1xv.Note that $L(v_{6})=L(v_{7})$ as otherwise by coloring v7 with $x\notin L(v_{6})$ one could finish by Figure 1xiii. Hence color $v_{5}$ with $y\notin L(v_{7})\cup L(v_{6})$ , then color v1, v2, v,$v_{4}$ by Figure li and finish with v, v7.()



Proof of Figure 1xvi. If it is possible to color $v_{1}$ and v5 with the same color, then after coloring $v_{6}$ , we get Figure 1x. Hence $L(v_{1})\cap L(v_{5})=\emptyset$ . If it is possible to color $v_{5}$ and $v_{2}^{\prime}$ with a common color,then after coloring v6, we get again Figure 1x. Hence $L(v_{2}^{\prime})\cap L(v_{5})=\emptyset$ . Symmetrically, we have $L(v_{3}^{\prime\prime})\cap L(v_{5})=\emptyset$ and 

$L(v_{3}^{\prime\prime\prime})\cap L(v_{5})=\emptyset$ 



Now, since we are considering a 6-coloring, we restrict the list of colors of $v_{3}$ to $L(v_{3})=L(v_{5})$ and color vertices v3, v4, v4, v5, v6 by Figure 1v. We finish by coloring the remaining vertices in the following order:$v_{1}$ v2,$v_{2}^{\prime},v_{3}^{\prime},v_{3}^{\prime\prime},v_{3}^{\prime\prime\prime}$ ()

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//170ee3b6-2f3e-4cf9-9341-bc503153126f/markdown_0/imgs/img_in_image_box_29_539_1160_1505.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A17%3A41Z%2F-1%2F%2F0f565d4366a2edf8649f759396c53722d64028a237f8daf3d189bd72f4af6afa" alt="Image" width="95%" /></div>


<div style="text-align: center;">Figure 1: Useful 2-distance colorable configurations (Lemma 1)</div>


In Figures 2 to 5 we provide several useful non-colorable configurations. The important fact is that the non-colorable configurations can force the lists of colors on some vertices.



Lemma 2. The graphs depicted in Figures 2 to 5 are 2-distance colorable unless their lists of available colors are exactly as indicated.



<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//fafed474-7c40-4eea-bb3e-0564fad76b4c/markdown_0/imgs/img_in_image_box_331_266_859_432.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A17%3A14Z%2F-1%2F%2Fde7b4035d9b6716ed89ae63f3cfb2bf7b59bf5056c82203c963da7064d465c22" alt="Image" width="44%" /></div>


<div style="text-align: center;">Figure 2: A non-colorable path on 3 vertices </div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//fafed474-7c40-4eea-bb3e-0564fad76b4c/markdown_0/imgs/img_in_image_box_609_523_892_658.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A17%3A16Z%2F-1%2F%2Fa990abe9b6fa653c47a43af3373fc18940edbba8f1c3934182f3d1bb098f36d9" alt="Image" width="23%" /></div>


<div style="text-align: center;">(ii) Forced lists of colors </div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//fafed474-7c40-4eea-bb3e-0564fad76b4c/markdown_0/imgs/img_in_image_box_299_528_563_658.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A17%3A17Z%2F-1%2F%2F3e6d7ad00f49e76b3b109bf1015b52431f7a8259f706df6d915d8971306180e3" alt="Image" width="22%" /></div>


<div style="text-align: center;">(i) Initial configuration </div>


<div style="text-align: center;">Figure 3: A non-colorable graph </div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//fafed474-7c40-4eea-bb3e-0564fad76b4c/markdown_0/imgs/img_in_image_box_616_794_1002_930.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A17%3A18Z%2F-1%2F%2Fa36f2ddd2ecf436466d2b91d160e418314a2791662656094e0b1d0cbc70ba304" alt="Image" width="32%" /></div>


<div style="text-align: center;">(ii) Forced lists of colors </div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//fafed474-7c40-4eea-bb3e-0564fad76b4c/markdown_0/imgs/img_in_image_box_191_799_569_939.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A17%3A20Z%2F-1%2F%2Ff397394a43217c65304ae9616db3c8ef133067563f9ab6c62ccd73e343cff0a1" alt="Image" width="31%" /></div>


<div style="text-align: center;">(i) Initial configuration </div>


<div style="text-align: center;">Figure 4: A non-colorable graph </div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//fafed474-7c40-4eea-bb3e-0564fad76b4c/markdown_0/imgs/img_in_image_box_637_1067_942_1118.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A17%3A21Z%2F-1%2F%2F2dc3ab3e221bc7767160a9a3d35198224288b79a7ca44a499231dc4cd6e51c9d" alt="Image" width="25%" /></div>


<div style="text-align: center;">(ii) Forced lists of colors </div>


<div style="text-align: center;">Figure 5: A non-colorable graph </div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//fafed474-7c40-4eea-bb3e-0564fad76b4c/markdown_0/imgs/img_in_image_box_248_1069_550_1122.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A17%3A22Z%2F-1%2F%2Fc8fd11832b676bfac76a79751b5e2324c11c09237454b2b785b7a12059d03509" alt="Image" width="25%" /></div>


<div style="text-align: center;">(i) Initial configuration </div>


Proof of Figure 2. By Hall's Theorem, i $\operatorname{i f}\left|L(v_{1})\cup L(v_{2})\cup L(v_{3})\right|\geq3$ ,then the graph is 2-distance colorable.Hence the forced lists in Figure 2ii follow.(□)

Proof of Figure 3. By Hall's Theorem, if |L(v1) U $|L(v_{2})\cup L(v_{3})\cup L(v_{4})|\geq4$ ,then the graph is 2-distance colorable. Hence the forced lists in Figure 3ii follow.()

Proof of Figure 4. First, observe that if $|L(v_{1})|\geq4{~}{\operatorname{o r}}{~}|L(v_{2})|\geq4$ , we can color the other vertices by Figure li and finish with v1 or $v_{2}$ respectively. If $L(v_{4})\geq4$ , then we obtain Figure liv. Similarly, if $|L(v_{3})|\geq4$ , then we obtain Figure 1v.



Also note that if $|L(v_{5})|\geq3$ , then either v1, v2, v3, v4 can be colored and we color $v_{5}$ last. Or they cannot be colored and by Figure 3ii,we have Figure 4ii.



We will show that if v1, v2, v3, v4 are colorable, then the whole configuration is colorable (v5 included).Thus, they cannot be colored and by Figure 3 (since all four vertices see each other at distance two), we obtain Figure 4ii.



So, let us assume that v1, v2, v3, v4 are colorable, in which case,$|L(v_{1})\cup L(v_{2})\cup L(v_{3})\cup L(v_{4})|{\geq}4$ : and 

$|L(v_{5})|=2$ 



$\mathrm{I f}\;L(v_{5})\subseteq L(v_{4})$ ,then we restrict L(v3) to $L(v_{3})\setminus L(v_{5})$ and observe that $|L(v_{1})\cup L(v_{2})\cup(L(v_{3})\setminus L(v_{5}))$ U $|L(v_{4})|=|L(v_{1})\cup L(v_{2})\cup L(v_{3})\cup L(v_{4})|\geq4$ :since $L(v_{5})\subseteq L(v_{4})$ . So, we can color v1, v2, v3, v4 and finish by coloring v5.



If $L(v_{5})\not\subseteq L(v_{4})$ , then we restrict L(v4) to $L(v_{4})\setminus L(v_{5})$ 1.$\operatorname{I f}\lvert{L(v_{1})\cup L(v_{2})\cup L(v_{3})\cup(L(v_{4})\setminus L(v_{5}))}\rvert\geq4$ then we can color v1, v2, v3, v4 and finish with v5. Thus,$|L(v_{1})\cup L(v_{2})\cup L(v_{3})\cup(L(v_{4})\setminus L(v_{5}))|=3$ and we can assume w.l.o.g. that $L(v_{1})\subseteq L(v_{2})=L(v_{3})=\{a,b,c\}$ and $d\in L(v_{4})\cap L(v_{5})$ 1. Now, it sufices to color $v_{4}$ with d, then color v5, v1, v3, v2 in this order.()

Proof of Figure 5. First, observe that if $|L(v_{1})|\geq3$ , then we can color the other vertices by Figure li and color v1 last. If $|L(v_{2})|\geq3$ ,then we obtain Figure lii. Symmetrically, the same holds for $L(v_{4})$ and $L(v_{5})$ ).If $|L(v_{3})|\geq5$ , we can color v1, v2, v4, v5, v3 in this order.



Now, let us try to color the configuration. If $L(v_{1})\neq L(v_{2})$ ,then color $v_{1}$ with $a\notin L(v_{2})$ and get Figure li.Therefore we have $L(v_{1})=L(v_{2})$ and symmetrically $L(v_{4})=L(v_{5})$ Finally, if $L(v_{1})\cup L(v_{5}){\neq}L(v_{3})$ ,then one could color v3 with $b\notin L(v_{1})\cup L(v_{5})$ and finish by coloring v1, v2, v4, v5 in this order. Hence the lists in Figure 5ii follow.()

Lemma 3. If there exists a coloring φ of the configuration from Figure 5i where $\phi(v_{1})\neq\phi(v_{5})$ ,then there exists a colorinq φ′ such that $\phi(v_{1})\neq\phi^{\prime}(v_{1})\quad{o r}\quad\phi(v_{5})\neq\phi^{\prime}(v_{5})$ 



Proof. Suppose that the configuration from Figure 5i is colorable with φ where $\phi(v_{1})=a,\;\phi(v_{5})=b$ and $a\neq b$ Suppose by contradiction that for every coloring $\phi^{\prime}$ of Figure 5i,$\phi^{\prime}(v_{1})=a$ and $\phi^{\prime}(v_{5})=b.$ 

Let $L(v_{1})=\{a,x\}$ We color v1 with x. Since there exists no valid coloring φ′ where $\phi^{\prime}(v_{1})\:=\:x$ ,the remaining configuration must not be colorable. So $x\in L(v_{2})$ , otherwise, we can color v2, v3, v4, v5 by Figure li.Let $L(v_{2})=\{x,y\}$ . Moreover,$x,y\in L(v_{3})$ 1. Otherwise, we color v1 with x, v2 with y and finish by coloring v4,v5, v3 in this order.



Symmetrically, the same holds for v5. Let $L(v_{5})=\{b,x^{\prime}\}$ ·, then we must have $L(v_{4})=\{x^{\prime},y^{\prime}\}$ and $x^{\prime},y^{\prime}\in$ 

$L(v_{3})$ 



Observe that when we color v1 with x and v2 with y, the remaining configuration is not colorable so by Figure 2, we must have $L(v_{3})=\{x,y,b,x^{\prime}\}$ . Symmetrically, if instead we color v5 with $x^{\prime}$ and $v_{4}$ with $y^{\prime}$ , then we must have $L(v_{3})=\{x',y',a,x\}$ ·. We conclude that $\{x,x^{\prime},b,y\}{\mathrm{~=~}}\{x,x^{\prime},a,y^{\prime}\}$ . In other words,$a=y$  and $b=y^{\prime}$ . Thus, we have $L(v_{1})=L(v_{2})=\{a,x\},L(v_{4})=L(v_{5})=\{b,x'\}and L(v_{3})=\{a,x,b,x'\}$ . By Figure 2,we know that this configuration is not colorable, which is a contradiction as there exists a valid coloring φ.

## 2 Structural properties of a minimal counterexample 

Let G be a counterexample to Theorem 2 with the minimum number of vertices. We show some properties of G.



### Lemma 4. Graph G is connected

Proof. If G is not connected, then we consider one of its connected component that is not 2-distance colorable (which exists since G is a counterexample to Theorem 2). This component is also a planar subcubic graph with girth at least 8 that is a counterexample to Theorem 2, which contradicts G's minimality.□

### Lemma 5. Graph G has minimum degree at least 2

Proof. If G has a 0-vertex,since G is connected, it is a single vertex which is colorable. Assume by contradiction that G has a 1-vertex v. We remove such vertex and 2-distance color the resulting graph which is possible due to the minimality of G. Then, we add the vertex back then choose a color for v different from all of its 2-distance neighbors' as v has at most 3 neighbors at distance 2 and we have 6 colors.□

By Lemma 4 and Lemma 5,the graph G has only 2-vertices and 3-vertices.

### Lemma 6. Graph G has no k-path with $k\geq2$ 

Proof. Assume by contradiction that G has a k-path with $k\geq2$ . We remove the 2-vertices of this path and color the resulting graph. One can easily see that such coloring is greedily extendable to the removed 2-vertices.

In what follows we show a set of subgraphs of G that are reducible, that is none of these subgraphs can appear in G as otherwise it would contradict the choice of G. All these configurations are depicted in Figure 6, Figure 8and Figure 24. In order to simplify the reading of the paper, the captions of the corresponding configurations of these figures will be explained later in Section 3.2 as they are not used in this section. In each of the sub-figures,we define S as the set of all vertices labeled vi, vc′,$v_{i}^{\prime\prime}$ or $v_{i}^{\prime\prime\prime}$ , where i is a positive integer. The degree of these vertices are given by their incident edges. In order to prove the reducibility of S we consider a 2-distance coloring φ of $G-S$ (by induction hypothesis) and show how to extend φ to G leading to a contradiction. In each figure, the number drawn next to a vertex of S in the figure corresponds to the number of available colors in the precoloring extension of $G-S$ 



Since G has girth $g\geq8$ , one can easily observe that $G[S]^{2}=G^{2}[S]$ for each configuration in Figure 6. In other words, there are no extra conflicts between vertices in S than the conflicts in G[S]. Unlike the configurations of Figure 6, in those of Figure 8, some pair of vertices may see each other in G while they are at distance at least 3 in the subgraph induced by S, that is sometimes $G[S]^{2}\neq G^{2}[S]$ 



### Lemma 7. Graph G does not contain the configurations depicted in Figure 6

Proof. We will give the proofs for each figure in order:

Proof of Figure 6i. Color arbitrarily vertex $v_{2}^{\prime}$ and then get Figure 1ii.

Proof of Figure 6ii. Direct implication of Figure 1viii.

Proof of Figure 6iii. Direct implication of Figure 1vii.

Proof of Fiqure 6iv. To prove this configuration, we redefine the set S to be $\{v_{1},v_{2},v_{3}\}$ . Consider a 2-distance coloring φ of $G-S$ . If φ is extendable to G, then we are done. Thus the available colors of vertices in S correspond to Figure 2. More precisely,$L(v_{2})\subseteq L(v_{1})=L(v_{3})=\{a,b\}$ . Now, uncolor vertices v4, v5, v6 and $v_{5}^{\prime}$ and observe that the numbers of available colors of the non-colored vertices of G are the ones depicted in Figure 6iv.



Without loss of generality we may assume that $\phi(v_{4})=c{\mathrm{~a n d~}}\phi(v_{5})=d$ . Consequently, after the uncoloring of vertices $v_{4}$ , v5, v6 and $v_{5}^{\prime}$ , we have $L(v_{3})=\{a,b,c,d\}$ and $L(v_{1})=\{a,b\}$ ·. If we can choose a color $x\notin\{c,d\}$ for c $v_{4}$ and color vertices $v_{5}$ ,$v_{6}$ and $v_{5}^{\prime}$ , then due to Figure 2, we can finish the coloring of $v_{1}$ , v2 and v3. Thus,$|L(v_{5})|=3$ and the available colors for $v_{5}$ $v_{6}$ and $v_{5}^{\prime}$ are $\{x,y,z\}\in\{a,b,c,d,e,f\}$ (again due to Figure 2).Note that $\phi(v_{4})=c\notin\{x,y,z\}$ , otherwise φ would not be a valid coloring of $G-S$ . We can assume w.l.o.g that x c: d  nd  w d o or $v_{4},v_{5},v_{6},v_{5}^{\prime}$ with c, x, y,z respectively. Finally, due to Figure 2 we can finish by coloring v1, v2,$v_{3}$ since the lists of available colors for $v_{1}$ and $v_{3}$ are not the same anymore.()

Proof of Figure 6u. Direct implication of Figure 1xi.

Proof of Figure 6vi. Color $v_{3}^{\prime}$ with a color a $L(v_{3}^{\prime\prime})$ , and color $v_{4}$ ,$v_{5}$ in order. Then color vertices $v_{1}$ ,$v_{2}$ , v3,$v_{2}^{\prime}$ '$v_{2}^{\prime\prime}$ ,$v_{2}^{\prime\prime\prime}$ by Figure 1vii and finish by coloring $v_{3}^{\prime\prime\prime}$ and $v_{3}^{\prime\prime}$ in this order.()

Proof of Fiqure 6vii and Fiqure 6viii. Direct implication of Figure 1xvi for Figure 6viii. As for Figure 6vii,it suffices to see that by adding an imaginary vertex $v_{6}$ adjacent to $v_{5}$ with any list of colors that verifies $|L(v_{6})|\geq2$ , Figure lxvi gives us a valid coloring for vertices of Figure 6vii.()

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//1826efed-37a9-4bc2-a917-38ea195a2000/markdown_0/imgs/img_in_image_box_193_107_992_931.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A17%3A14Z%2F-1%2F%2F6bd2e9d3e5cdfc1aaa8882fd017ab771e49a6c6bab2c0908b09bd6e9e253ff69" alt="Image" width="67%" /></div>


<div style="text-align: center;">Figure 6: Reducible configurations (Lemma 7).</div>


### Lemma 8. Graph G does not contain the confiqurations depicted in Fiqure 7

Proof. Proof of Fiqure 7i. Here, we redefine $S=\{v_{0},v_{1},v_{2},v_{3},v_{4}\}$ .By Figure 5,$L(v_{0})=L(v_{1})=\{a,b\}$ $L(v_{3})=L(v_{4})=\{c,d\}$ and $L(v_{2})=\{a,b,c,d\}$ ·. Therefore, we can assume w.l.o.g that v6 is colored e. Since $|L(v_{0})|=2$ , all of the colored vertices that v0 sees must be colored differently. The same holds for $v_{4}$ . However,it means that v2 does not see the color e, which is impossible since $L(v_{2})=\{a,b,c,d\}$ ()

Proof of Figure 7ii. Note that $G[S]^{2}=G^{2}[S]$ . We first prove three important observations.

$L(v_{7})\neq L(v_{6}^{\prime})$ 1. Suppose the contrary and color v7, v6,$v_{6}^{\prime}$ , v5,$v_{5}^{\prime}$ , v4, v3 by Figure 1viii. Now if v0, v1 and v2are colorable, then we are done. Thus according to Figure 2, we can assume that $L(v_{1})\subset L(v_{0})=L(v_{2})$ But then since by our assumption $L(v_{7})=L(v_{6}^{\prime})$ 1, we permute the colors of $v_{6}^{\prime}$ and $v_{7}$ so that $L(v_{0})\neq L(v_{2})$ |and we are done.



$L(v_{3})\subset L(v_{2})\supset L(v_{4})$ . If not, color $v_{3}$ and $v_{4}$ such that $|L(v_{2})|\geq3$ . Recall that $L(v_{7})\neq L(v_{6}^{\prime})$ . Hence we color $v_{5}^{\prime}$ , v5, v6, v6, v7 by Figure 4. Wefinish by coloring v1, v0,$v_{2}$ in this order.

$L(v_{1})\cap L(v_{4})=\emptyset$ . By contradiction, suppose $a\in L(v_{1})\cap L(v_{4})$ . We will show the following observations.

− a ∈ L(v6). If $a\in L(v_{6}^{\prime})$ ), we color $v_{1}$ ,$v_{4}$ and $v_{6}^{\prime}$ with a. Then, we color $v_{3}$ . After that, we color $v_{5}^{\prime}$ $v_{5}$ ,v6, v7 by Figure li and we finish by coloring $v_{0}$ and $v_{2}$ in this order.

$a\in L(v_{7})$ .If $a\notin L(v_{7})$ , we color $v_{1}$ and $v_{4}$ with a. Then, we color $v_{3}$ . After that, we color $v_{5}^{\prime}$ $v_{5}$ v6,$v_{6}^{\prime},$ , v7 by Figure 4 (recall that $L(v_{6}^{\prime})\neq L(v_{7}))$ Iand finish by coloring $v_{0}$ and $v_{2}$ in this order.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//f961b051-5741-4c41-8a31-615fc7d8c652/markdown_0/imgs/img_in_image_box_182_316_1051_1315.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A16%3A54Z%2F-1%2F%2F7030293e1669e2456c3ec0aabf62f36b69e26a250a29658a2aac507ebb270fe4" alt="Image" width="73%" /></div>


<div style="text-align: center;">Figure 7: Reducible configuration in Lemma 8</div>


$-a\in L(v_{5}^{\prime}).\mathrm{~I f~}a\notin L(v^{\prime}5)$ , we color $v_{4}$ and v7 with a. Then, we color v3. Finally, we finish by coloring v1, v2, v0, v6, v5, v6, v5in this order.



$|L(v_{3})\setminus\{a\}|=1$ . Otherwise, we color $v_{4}$ and v7 with a. Then, we color $v_{5}$ in such a way that $v_{3}$ has at least 2 colors left. After that, we color $v_{5}^{\prime}$ , v5, v6, v7 in this order. Finally, we finish by coloring v3, v2, v1, v0 by Figure li.



Thus, we color $v_{5}^{\prime}$ , v3 and $v_{7}$ with a, then we color the remaining vertices in the following order:$v_{4}$ , v2,

$v_{1},v_{0},v_{6},v_{5},v_{6}^{\prime}$ 



Since $L(v_{1})\cap L(v_{4})=\varnothing$ , we assume w.l.o.g. that $L(v_{4})\subseteq\{a,b,c\}$ and $L(v_{1})\:=\:\{d,e,f\}$ .As $L(v_{3})\;\subset$ $L(v_{2})\supset L(v_{4})$ , there exists a color, say d, in $L(v_{1})$ such that after coloring $v_{1}$ with $d.$ we have $|L(v_{2})|\geq4$ and $|L(v_{3})|,|L(v_{3})|\geq2$ . In conclusion, we color v1 with d, v, v6,$v_{6}^{\prime}$ , v5, v′5, v4, v3 by Figure 1viii and finish by coloring v0 and v2 in this order.



Proof of Figure 7iii. If $v_{2}^{\prime}$ sees $v_{6}^{\prime}$ , then the are at distance exactly 2 and share a common neighbor, say v.Then vertices $v_{6}^{\prime}$ , v8,$v_{2}^{\prime}$ , v2, v3, v4, v5, v6 correspond to the reducibleconfigurationof Figure .

Therefore, we can assume that $G[S]^{2}=G^{2}[S]$ . Color $v_{2}$ with $x\notin L(v_{2}^{\prime})$ and color greedily $v_{1}$ . Then color vertices $v_{4}$ , v5,$v_{5}^{\prime}$ , v6,$v_{6}^{\prime}$ , v7, v0 by Figure 1vii and finish by coloring $v_{3}$ and $v_{2}^{\prime}$ in this order.()

Proof of Figure 7iv. If $v_{5}^{\prime\prime}$ sees $v_{1}$ by sharing a common neighbor, say $v_{8}$ ,thenvrtisv′′v,′,v,1,,v0 form the reducible configuration of Figure 6iv. The case when $v_{5}^{\prime\prime\prime}$ sees v1 is symmetric.

Therefore, we can suppose that $G[S]^{2}=G^{2}[S]$ . First we show that $L(v_{1})\cap L(v_{7})=\emptyset$ . Suppose the contrary and color $v_{1}$ and $v_{7}$ with a same color. Then restrict $L(v_{5})$ |to $L(v_{5})\setminus L(v_{5}^{\prime\prime})$ and color vertices v6, v5, v4,$v_{4}^{\prime}$ , v3by Figure1v. Finishby coloring vertices v5, v′, v′, v7, v2, v0 in this order.



Observe that $L(v_{1})\subset L(v_{0})$ 1. Therefore, since $L(v_{1})\cap L(v_{7})=\emptyset$ and since we are doing a 6-coloring, we conclude that $L(v_{7}^{\prime})\not\subset L(v_{0})$ 



We color $v_{5}^{\prime}$ with $x\notin L(v_{5}^{\prime\prime})$ and $v_{6}$ , v5, v4,$v_{4}^{\prime}$ , v3 by Figure liv. Then we color $v_{5}^{\prime\prime\prime}$ and $v_{5}^{\prime\prime}$ in this order.Observe the remaining uncolored vertices are $v_{7}^{\prime}$ , v7, v0, v1 and v2. If the lists of available colors of these vertices,do not correspond to Figure 5, then we are done. And it is indeed the case, since the only colored vertex seen by both $v_{0}$ and $v_{7}^{\prime}$ is v6, and since initially $L(v_{7}^{\prime})\not\subset L(v_{0})$ ()

Proof of Fiqure 7v. We have $G[S]^{2}=G^{2}[S]$ . Color vertices $v_{0}$ and $v_{4}$ with the same color by pigeonhole principle and then v3, v1 and $v_{2}$ in this order. The remaining vertices can be colored by Figure 1x.

Proof of Figure 7vi. If $v_{3}^{\prime}$ sees v, then they must be at distance exactly 2 since G has girth 8. Say $v_{8}$ is their common neighbor, then v0, v7, v′7, v8,$v_{3}^{\prime}$ , v3, v2 and $v_{1}$ form the reducible configuration from Figure 7i.

Thus, we have $G[S]^{2}=G^{2}[S]$ . First, observe that $|L(v_{7}^{\prime})|=|L(v_{5}^{\prime})|=|L(v_{6}^{\prime})|=3$ and we will prove the following:

$L(v_{6})=L(v_{7}^{\prime})$ . Otherwise, color $v_{6}$ differently from $L(v_{7}^{\prime})$ ,then color $v_{1}$ and $v_{2}$ in this order. Color $v_{5}^{\prime}$ v5, v4, v3, and $v_{3}^{\prime}$ by Figure 1xiii. Finish by coloring v7, v0, and $v_{7}^{\prime}$ in this order.

$L(v_{6})=L(v_{5}^{\prime})$ . Otherwise, color $v_{6}$ diff erently from $L(v_{5}^{\prime})$ ,then color $v_{7}^{\prime}$ , v7, v0, v1, and $v_{2}$ by Figure lii.Finish by coloring $v_{3}^{\prime}$ , v3, v5,$v_{4}$ , and $v_{5}^{\prime}$ in this order.



$L(v_{1})\cap L(v_{7}^{\prime})=\emptyset$ . Otherwise, color $v_{1}$ and $v_{7}^{\prime}$ with $x\in L(v_{1})\cap L(v_{7}^{\prime})$ . Then, color $v_{2}$ and v6. Color $v_{5}^{\prime}$ ,v5, v4, v3, and $v_{3}^{\prime}$ by Figure 1xii. Finish by coloring $v_{7}$ and $v_{0}$ in this order.

Using the equalities above, we have the following. Color $v_{7}$ differently from $L(v_{6})$ and $L(v_{7}^{\prime})$ . Now, color $v_{1}$ and $v_{4}$ with the same color, which is possible since $v_{4}$ has all six colors available. Observe that, since $L(v_{1})\cap L(v_{7}^{\prime})=\emptyset$ and $L(v_{7}^{\prime})=L(v_{6})=L(v_{5}^{\prime})$ ,v6 and $v_{5}$ still have the same amount of available colors remaining. Finish by coloring v2, v, v3, v5, v6, v5, v0, and $v_{7}^{\prime}$ in this order.



Proof of Figure 7vii. Note that $G[S]^{2}=G^{2}[S]$ . Here, we redefine $S=\{v_{0},v_{1},v_{1}^{\prime},v_{2}\}$ . Consider φ a coloring of $G-S$ . Note that if φ is extendable to G, then we have a contradiction. Thus,$L(v_{0})=L(v_{1})=L(v_{1}^{\prime})=L(v_{2})=$ $\{a,b,c\}$ ·by Figure 3. Now, we uncolor v3, v4,$v_{4}^{\prime}$ , v5, v6,$v_{6}^{\prime}$ , v7 and note that the number of available colors correspond to what is depicted in Figure 7vii. We assume w.l.o.g. that $L(v_{0})=\{a,b,c,d,e\}$ ·where $d=\phi(v_{7})$ 

and $e=\phi(v_{6})$ 1. Observe that $L(v_{6}^{\prime})\neq L(v_{7})$ 1, otherwise, we can permute the colors of $v_{6}^{\prime}$ and v7 in φ and extend φ to G as $L(v_{0})$ would no longer be $\{a,b,c\}$ .Symmetrically,$L(v_{3})\neq L(v_{4}^{\prime})$ 



If d $L(v_{6}^{\prime})$ ,then we can color v7 with d, v6 with x = e, v5, then v3, v4,$v_{4}^{\prime}$ by Figure 2 since $L(v_{3})\neq L(v^{\prime}4)$ and finish by coloring $v_{6}^{\prime}$ . As $L(v_{0})\neq\{a,b,c\}$ , φ is extendable to G.



Now,$d\in L(v_{6}^{\prime})$ 1. In which case, there exists $y\in L(v_{7})\setminus L(v^{\prime}6)$ |so we color v7 with y, v6 with z ≠ d, v5, then v3, v4,$v_{4}^{\prime}$ and finish by coloring $v_{6}^{\prime}$ . Finally, φ is extendable to G because $L(v_{0})\neq\{a,b,c\}$ 

### Lemma 9. Graph G does not contain the configurations depicted in Figure 8

Proof. Proof of Figure 8i. If $v_{1}$ does not see v7. Then the proof is a direct implication of Figure 1xv. If $v_{1}$ sees v7, then they must be at distance exactly 2 since G has girth at least 8 and therefore $|L(v_1)|\geq3$ and $|L(v_{7})|\geq3$ . We color $v_{1}$ such that $v_{2}$ has at least 2 colors left. We then obtain Figure lxiii.()

Proof of Figure 8ii. If $v_{1}$ sees $v_{6}^{\prime}$ ,then they must be at distance exactly 2 since G has girth at least 8. Say $v_{0}$ is their common neighbor, then $v_{6}^{\prime},v_{0},v_{1},\ldots,v_{6}$ form the reducible configuration from Figure 7i. If $v_{1}$ sees $v_{7}$ ,then they share a common neighbor v0 and v1, v2, v3, v4, v5, vc, v6, v6, v7, v8, v0 form the reducible configuration from Figure ii. If $v_{2}$ sees $v_{8}$ , then they share a common neighbor $v_{2}^{\prime}$ and v8, v2, v2, v1, v3, v4, v5, v′, v6, v6, v7form the reducible configuration from Figure 7ii.



If $v_{1}$ sees $v_{8}$ ,they must be at distance exactly 2 since both are 2-vertices and there are no 2-paths due to Lemma 6. Thus,$3\leq|L(v_{1})|,|L(v_{8})|\leq4$ .  If we can color v2 such that $v_{1}$ has at least 3 colors left,then we can color v4, v5, v5, v6,$v_{6}^{\prime}$ , v7, v8 by Figure lviii and finish by coloring $v_{3}$ and $v_{1}$ in this order. Therefore,$|L(v_{1})|=3$ and $L(v_{2})\subseteq L(v_{1})$ 1.We color v3 with $x\notin L(v_{1})$ . Then, we color v4, v5,$v_{5}^{\prime}$ , v6,$v_{6}^{\prime}$ , v7 by Figure 1vii and finish by coloring vs, v2 and $v_{1}$ in this order.



Now,$G[S]^{2}=G^{2}[S]$ . If we can color $v_{2}$ such that $v_{1}$ has at least 2 colors left, then we can color $v_{4}$ , v5,$v_{5}^{\prime}$ _,v6,$v_{6}^{\prime}$ ,v7,v8bFiguv,nihboloring $v_{3}$ and $v_{1}$ in this order. Therefore,$L(v_{1})=L(v_{2})$ and $|L(v_{1})|=2$ . We restrict $L(v_{3})$ to $L(v_{3})\setminus L(v_{1})$ 1. Then, we color v3, v4, v5, v, v6, v6, v7, v8 by Figure lix and finish by coloring $v_{2}$ and v1 in this order.



Proof of Figure 8iii. If $v_{3}^{\prime\prime}$ sees v7, then they must be at distance exactly 2 since G has girth 8. Say $v_{8}$ is their common neighbor, then v′ , v3,$v_{3}^{\prime\prime\prime}$ , v8, v7, v6,$v_{6}^{\prime}$ form the reducible configuration from Figure 8i. Note that the cases when $v_{3}^{\prime\prime\prime}$ sees $v_{7}$ , or $v_{3}^{\prime\prime}$ sees $v_{6}^{\prime}$ , or $v_{3}^{\prime\prime}$ sees $v_{7}$ are symmetric.



Observe that since v1 cannot see both $v_{6}^{\prime}$ and v7, we can assume that v1 does not see $v_{6}^{\prime}$ . Note that in this case $|L(v_{6}^{\prime})|=3$ . Thus we restrict $L(v_{5})$ |to $L(v_{5})\setminus L(v_{6}^{\prime})$ and $L(v_{4})$ to $L(v_{4})\setminus L(v_{4}^{\prime\prime})$ . We color vertices $v_{5}$ , v4,v3, v2, v1,v,′,v′byFigure1x.Thenfinishbycoloring $v_{5}^{\prime}$ , v4, v′, v′4, v6, v7,$v_{6}^{\prime}$ in this order.()

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//09cc29ec-baa2-4958-9946-2fc8916f7008/markdown_0/imgs/img_in_image_box_132_1094_1053_1487.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A21%3A11Z%2F-1%2F%2F67e4275922fa816434b57c6bd44acab8a5920c8109abf7a004775560885cccc3" alt="Image" width="77%" /></div>


<div style="text-align: center;">Figure 8: Reducible configurations in Lemma 9.</div>


### Lemma 10. Graph G does not contain the 8-faces depicted in Figure 24 in the Appendix

The proof of Lemma 10 is also in the Appendix. It follows the same scheme as Lemma 8 and uses Section 1as well as the previous lemma. There are a lot of configurations and their proofs are quite tedious and do not contribute extra value to what we already know, even though they are necessary.

We have started out by coloring these configurations by computer (by testing all precoloring of the set of vertices separating our configuration from the rest of the graph) but this proves to be very time consuming.Moreover, there are tricks that can be done manually (restricting the considered set of vertices in the confi gurations, uncoloring then recoloring part of the configuration) that can hardly be replicated by computer.Concretely, it means that not all precoloring is a possible precoloring of a proper subgraph of G and we cannot know which precoloring to test, which not to with our naive approach.



Lemma 11. Consider the configuration in Figure 9. If v3, v4, v5, v6, and v7 are colorable, but the configuration as a whole is not, then $L(v_{3})=L(v_{4})=L(v_{6})=L(v_{7})=L(v_{1})\setminus L(v_{1}^{\prime})$ and $|L(v_{3})|=2$ 

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//c100a922-5bdf-4107-abd7-e663d1559295/markdown_0/imgs/img_in_image_box_460_508_727_779.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A20%3A37Z%2F-1%2F%2Fab7c780cc3a2860a53b682c03cd1f35490c812f71aab10a572faa2c37208f930" alt="Image" width="22%" /></div>


<div style="text-align: center;">Figure 9: 1c1a0a1a0a </div>


Proof. First, observe that we have $G[S]^{2}=G^{2}[S]$ . We color v3, v4, v5, v6, and $v_{7}$ . Observe that $|L(v_{0})|=$ $|L(v_{2})|=|L(v_{1}')|=3$ and $|L(v_{1})|\geq3$ . So, the remaining vertices are not colorable if and only if $L(v_{0})=$ $L(v_{1})=L(v_{1}^{\prime})=L(v_{2})=\{a,b,c\}$ ·w.l.o.g. due to Figure 3.



Now, let $\{d,e\}=L(v_{1})\setminus L(v_{1}^{\prime})$ and uncolor v3, v4, v5, v6, and $v_{7}$ . Due to our previous observations, we can assume w.l.o.g. that v3 and v7 must have been colored d and e respectively. Moreover, due to Lemma 3, since we know that v3, v4, v5, v6, and $v_{7}$ are colorable, there exists another coloring of these vertices where $v_{3}$ is not colored d or $v_{7}$ is not colored e. As v0, v1,$v_{1}^{\prime}$ , and $v_{2}$ must remain uncolorable, we know that $v_{3}$ must have been colored e and v7 colored d.$\mathrm{S o}.$ we know that $\{d,e\}\subseteq L(v_{3})$ and $\{d,e\}\subseteq L(v_{7})$ . In addition, when $v_{3}$ was colored d (e), d (e) must be in $L(v_{2})$ or we would have had $|L(v_{2})|\geq4$ : after the coloring of v3, v4, v5, v6, and v7. In other words,$L(v_{2})=\{a,b,c,d,e\}$ . Symmetrically, the same holds for $L(v_{0})$ .Knowing that $L(v_{2})=\{a,b,c,d,e\}$ when v3 was colored d (e), v4 must have been colored e (d). So we get $\{d,e\}\subseteq L(v_{4})$ . Similarly, the same holds for $L(v_{6})$ 1. Finally, if any of v3, v4, v6, or v7 has another available color than d and e, we could have colored them with one vertex not colored d, nor e, and finish coloring the rest of the configuration due to Figure 5 and Figure 3,which is impossible. Consequenly, we have $L(v_{3})=L(v_{4})=L(v_{6})=L(v_{7})=L(v_{1})\setminus L(v_{1}^{\prime})=\{d,e\}$ □

Lemma 12. The confiqurations in Fiqure 10 are colorable.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//c4b3c77e-1bc2-4684-bfd1-6c21e5edff7a/markdown_0/imgs/img_in_image_box_188_108_1006_879.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A17%3A27Z%2F-1%2F%2Fbf3845c5335db314b4590f94e47c038016031a49840bfb9b8666f1430ab3e003" alt="Image" width="68%" /></div>


<div style="text-align: center;">Figure 10: Reducible configurations in Lemma 12.</div>


Proof. The outline of each proof uses the same conventions as before.

Proof of Figure 10i. If $v_{1}^{\prime}=u_{8}$ ,then $|L(v_{1}^{\prime})|=|L(v_{8})|=|L(v_{1})|=6$ . Now, consider the two following cases:

• If there exists $x\in L(v_3)\cap L(v_7)$ ,then color $v_{3}$ and v7 with x. Color $v_{6}^{\prime\prime}$ such that $u_{6}^{\prime\prime}$ still has 3 colors remaining, then $v_{6}^{\prime}$ and v6inthisorder. Colorv4,v4, v4′, and $u_{4}^{\prime\prime}$ by Figure li. Finish by coloring v,$u_{6}^{\prime\prime}$ ,$v_{1}^{\prime}~(=u_{8})$ , v0, v2, and $v_{1}$ in this order.



 If $L(v_{3})\cap L(v_{7})=\emptyset$ ,then it suffices to show that we can color $v_{3},\thinspace v_{4},\thinspace v_{5},\thinspace v_{6},\thinspace v_{7},\thinspace v_{4}^{\prime},\thinspace v_{4}^{\prime\prime},\thinspace u_{4}^{\prime\prime},\thinspace v_{8},\thinspace v_{6}^{\prime},\thinspace v_{6}^{\prime\prime}$ ,and 

$u_{6}^{\prime\prime}$ 



Indeed, say they are colorable with $\phi,$ then after coloring v′, v′, u′, v8, v′,$v_{6}^{\prime\prime}$ , and $u_{6}^{\prime\prime}$ with φ, we obtain the configuration from Figure 7vii where v3, v4, v5, v6, and $v_{7}$ are colorable (with φ) but $L(v_{3})\cap L(v_{7})=\emptyset$ so the whole configuration can be colored.



It remains to show that there exists such a coloring φ. Start by coloring $v_{4}^{\prime\prime}$ such that $u_{4}^{\prime\prime}$ still has 3 colors remaining. Similarly, color $v_{6}$ such that $v_{7}$ still has 3 colors remaining. Finish by coloring $v_{4}^{\prime}$ , v4, v3, v5,$v_{6}^{\prime}$ _, v7,$v_{6}^{\prime\prime}$ , u6, v , and $u_{4}^{\prime\prime}$ in this order.



Now, observe that $v_{1}^{\prime}$ might see $u_{4}^{\prime\prime}$ and if it does, then they must be at distance exactly 2 since G has no 2+-paths due to Lemma 6. Symmetrically, the same holds if $v_{1}^{\prime}$ sees $u_{6}^{\prime\prime}$ . The following colorings will still work when $v_{1}^{\prime}$ sees $u_{4}^{\prime\prime}$ or $u_{6}^{\prime\prime}$ 



Consider the two following cases:

$\operatorname{I f}\left|L(v_{3}){\cap}L(v_{7})\right|\geq2$ , say $\{d,e\}\subset L(v_{3}){\cap}L(v_{7})$ , then let $x\in L(v_{3})\backslash\{d,e\}$ . We restrict $L(v_{4}^{\prime})$ to $L(v_{4}^{\prime})\backslash\{x\}$ and we color $v_{6}^{\prime}$ differently from $\{d,e\}$ . Color v′4, v′, u′, v8, u8, v′, an $u_{6}^{\prime\prime}$ by Figure 1viii.

Observe that we obtain the configuration from Figure 7vii where v3, v4, v5, v6, and v7 are colorable by Figure 5 since $L(v_{3})$ and $L(v_{7})$ will have at least one color in common. Moreover, we will have either 

$L(v_{7})=\{d,e\}$ ·and $x\in L(v_{3})\backslash\{d,e\}$ ·,or $|L(v_{7})|\geq3$ , both of which means that the remaining configuration is colorable by Lemma 11.



●  If $|L(v_{3})\cap L(v_{7})|\leq1$ ,then it suffices to show that we can colorv3,v4, v5, v6,v7,v4, v′, u′, v8, u8, v6,$v_{6}^{\prime\prime}$ ,and $u_{6}^{\prime\prime}$ 



Indeed, say they are colorable with φ, then after coloring $v_{4}^{\prime}$ ,$v_{4}^{\prime\prime}$ , u′, v8, u8, v, v′i, and $u_{6}^{\prime\prime}$ with φwe obtain the configuration from Figure 7vii where v3, v4, v5, v6, and v7 are colorable (with φ) but $|L(v_{3})\cap L(v_{7})|\leq1$ , so the whole configuration can be colored.



It remains to show that there exists such a coloring φ. Start by coloring $v_{4}^{\prime\prime}$ such that $u_{4}^{\prime\prime}$ still has 3 colors remainin.imlarly,lovucthatllacolormiThlo $v_{6}^{\prime}$ . Color u′ci:),$v_{6}^{\prime\prime}$ , v8,and us by Figure li. Finish by coloring $v_{4}^{\prime}$ ,$u_{4}^{\prime\prime}$ , v4, v3, v5, and $v_{7}$ in this order.

Proof of Figure 10i. If $v_{1}^{\prime}$ sees $v_{4}^{\prime\prime}$ , then they must be at distance exactly 2 since G has girth 8. Say $v_{8}$ is their common neighbor, then $v_{1}^{\prime}$ , v1, v0, v2, v3, v4, v5, v4, v′, and $v_{8}$ form the reducible configuration from Figure 7vii. Symmetrically, the same holds if $v_{1}^{\prime}$ sees $v_{6}^{\prime\prime}$ 



So we have $G[S]^{2}=G^{2}[S]$ 

We redefine $S=\{v_{0},v_{1},v_{1}^{\prime},v_{2}\}$ and let φ be the coloring of the rest of the graph. Now we uncolor the rest of the configuration and we have the corresponding list of colors as in Figure 10ii.

After coloring $v_{4}^{\prime},\:v_{4}^{\prime\prime},\:v_{8},\:v_{6}^{\prime\prime}$ ,and $v_{6}^{\prime}$ with φ, the remaining colors for v3, v4, v6, v7 must be the same two colors, say $\{d,e\}$ (determined by $L(v_{1})\setminus L(v_{1}^{\prime}))$ 1, or the whole configuration would be colorable by Lemma 11.We can also deduce that $L(v_{3})=\{d,e,\phi(v_{4}^{\prime})\}$ .Similarly,$L(v_{7})=\{d,e,\phi(v_{6}^{\prime})\}$ . Now, thanks to Lemma 3, we know there exists another coloring $\phi^{\prime}$ of v′4, vi′, v8, v′, and $v_{6}^{\prime}$ such that $\phi^{\prime}(v_{4}^{\prime})\neq\phi(v_{4}^{\prime})$ or $\phi^{\prime}(v_{6}^{\prime})\neq\phi(v_{6}^{\prime})$ .Say w.l.o.g. that $\phi^{\prime}(v_{4}^{\prime})\neq\phi(v_{4}^{\prime})$ 1. As a result, v3, v4, v5, v6, and v7 is colorable by Figure 5 and $L(v_{3})\neq\{d,e\}$ ·SO the configuration is colorable by Lemma 11.()

Proof of Figure 10iii. If $v_{1}^{\prime}$ sees $v_{4}^{\prime\prime}$ , then they must be at distance exactly 2 since G has girth 8. Say v is their common neighbor, then $v_{4}^{\prime\prime},\thinspace v_{8},\thinspace v_{1}^{\prime},\thinspace v_{1},\thinspace v_{2},\thinspace v_{3},\thinspace v_{4}$ , and $v_{4}^{\prime}$ form the reducible configuration from Figure 7i.

Now, we have $G[S]^{2}=G^{2}[S]$ 

We redefine $S=\{v_{0},v_{1},v_{1}^{\prime},v_{2}\}$ and let φ be the coloring of the rest of the graph. Now we uncolor v3,$v_{4}$ ,v′,,$v_{4}^{\prime\prime}$ , v5, v6, and v7 and we have the corresponding list of colors as in Figure 10iii.

Let $\{d,e\}\subseteq L(v_{6})$ 

If $\{d,e\}\subseteq L(v_{3})$ , then we color $v_{4}^{\prime}$ diff  erently from $L(v_{3})\setminus\{d,e\}$ and color $v_{4}^{\prime\prime}$ . As a result, v3, v, v5, v6,and v7 are colorable by Figure 5 and $L(v_{3})\neq\{d,e\}\subseteq L(v_{6})$ so the configuration is colorable by Lemma 11.

If $\{d,e\}\not\subseteq L(v_{3})$ , then since v3, v4, v′4, v′, v5, v6, and v7 was colorable with φ, we recolor $v_{4}^{\prime}$ and $v_{4}^{\prime\prime}$ with $\phi(v_{4}^{\prime})$ and $\phi(v_{4}^{\prime\prime})$ respectively. Now, observe that v3, v4, v5, 6, and $v_{7}$ are colorable but $L(v_{3})\neq L(v_{6})$ so the configuration is colorable by Lemma 11.()

## 3 Discharging procedure 

Charge distribution: For a plane graph $G=(V,E,F)$ , Euler formula $|V|-|E|+|F|=2$ can be rewritten as 



(1)

$$\sum_{v\in V(G)}\left(\frac{7}{2}d(v)-9\right)+\sum_{f\in F(G)}(d(f)-9)=-18.$$

We assign to each vertex v the charge $\begin{array}{r}{\mu(v)=\frac{7}{2}d(v)-9}\end{array}$ and to each face f the charge $\mu(f)=d(f)-9$ . To prove the non-existence of G, we will redistribute the charges preserving their sum and obtaining a non-negative total charge, which will contradict Equation (1).



To do so, we will divide the discharging procedure into two rounds. In the first round, we will redistribute the charges only between the vertices of G, resulting in a non-negative amount of charge on each vertex using the properties proved in Lemmas 7 and 9. For the second round, first observe that $\mu(f)=d(f)-9\geq0$ for every face of size at least 9. Therefore, since $g(G)\geq8$ and $\mu(f)=-1$ for every 8-face, we will redistribute the remaining charges on each vertex over the non-reducible 8-faces (every reducible cycle is shown inLemma 10)

to obtain a non-negative amount of charge on faces. Thus, we will get a non-negative total of charge, which is a contradiction to Equation (1). In our proof, we have to consider a large number of non-reducible 8-faces.To handle this, we will provide a computer procedure that checks the remaining charge on each non-reducible 8-face. In order to define this procedure, we will present an encoding of the 8-faces, the reducible configurations.and the discharging rules.



### 3.1 First round: vertices to vertices 

We define the following discharging rules on the vertices of G :

R0 A 3-vertex gives 1 to a 2-neighbor.

R1 A 3-vertex gives 12to a (1,1,0)-neighbor.

R2 A 3-vertex gives 1 to a(1,1,1)-vertex at distance 2.

We will now calculate the exact amount $\mu^{*}(v)$ of charges that v ends up with after applying Ro, R1 and R2.



If $d(v)=2\colon$ : Recall that the initial charge for v is $\mu(v)=\textstyle{\frac{7}{2}}d(v)-9=-2$ . By Lemma 6, v can only have 3-neighbors. According to the discharging rules, v receives 1 from each of its neighbor by R0 and does not give any charge away. Thus, v ends up with 



$$\mu^{*}(v)=-2+2\cdot1=0.$$

If $d(v)=3\colon$ Recall that the initial charge is $\begin{array}{r}{\mu(v)=\frac{7}{2}d(v)-9=\frac{3}{2}}\end{array}$ 

•If v is a (1,1, 1)-vertex.

Every neighbor of v is a 2-vertex so only R0 and R2 may apply. However, due to Figure 6i, there is no (1,1,0+)-vertex at distance 2 from v. So, v does not give away any charge to 3-vertices but only receive instead. Thus, by R0 and R2, we have 



$$\mu^{*}(v)={\frac{3}{2}}-3\cdot1+3\cdot{\frac{1}{2}}=0.$$

• If v is a (1,1, 0)-vertx.

Due to Figure 6i, there is no (1,1, 1)-vertex at distance 2 from v so R2 does not apply. Due to Figure 6ii,v cannot have a (1,1, 0)-neighbor. So, v does not give away any charge to 3-vertices but only receive by R1 instead. Thus, by R0 and R1, we have 



$$\mu^{*}(v)=\frac{3}{2}-2\cdot1+\frac{1}{2}=0.一二$$

• If v is a (1, 0, 0)-vertx.

– If v has a (1,1,0)-neighbor, v cannot have another (1, 0+, 0)-neighbor due to Figure 6ii. By Figure 6iv,v cannot share a common 2-neighbor with a (1,1, 0+)-vertex at distance 2 so R2 does not apply.Hence, by R0 and R1, we have 



$$\mu^{*}(v)=\frac{3}{2}-1-\frac{1}{2}=0.$$

– If v see a (1,1,1)-vertex at distance 2, v can only see exactly one such vertex. By Figure 6iv, v cannot have (1,1, 0)-neighbor so R1 does not apply. Thus, by R0 and R2, we have 

$$\mu^{*}(v)=\frac{3}{2}-1-\frac{1}{2}=0.$$

– If v does not have a (1,1, 0)-neighbor and does not see a (1, 1, 1)-vertex at distance 2, then only R0applies and we have 



$$\mu^{*}(v)={\frac{3}{2}}-1={\frac{1}{2}}.$$

• If v is a (0, 0, 0)-vertex.

Observe that R0 and R2 cannot apply since v does not have any 2-neighbor and cannot see a (1,1, 1)vertex at distance 2. So, only R1 can apply and by Figure 6vii, v cannot have three (1,1,0)-neighbors Consequently,

– if v has exactly two (1,1, 0)-neighbors, then we have 

$$\mu^{*}(v)={\frac{3}{2}}-2\cdot{\frac{1}{2}}={\frac{1}{2}}.$$

− if v has exactly one (1, 1,0)-neighbor, then we have 

$$\mu^{*}(v)=\frac{3}{2}-\frac{1}{2}=1.$$

– if v has no (1, 1, 0)-neighbor, then we have 

$$\mu^{*}(v)=\frac{3}{2}.$$

Below, we recapitulate the remaining charges of each type of 3-vertex v (as 2-vertices are at 0) after applying R0, R1, and R2. In Figures 11 to 17, the 2-vertices will be filled while the 3-vertices will not be.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//fceffd51-f65d-45aa-b872-1254bfdcc852/markdown_0/imgs/img_in_image_box_165_626_365_725.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A23%3A06Z%2F-1%2F%2F50ac0799cc277b7016b3c7340788c5d9b8c983b25f817c78185a1af4de524824" alt="Image" width="16%" /></div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//fceffd51-f65d-45aa-b872-1254bfdcc852/markdown_0/imgs/img_in_image_box_516_627_672_726.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A23%3A07Z%2F-1%2F%2F406bc3c93ee2d92995dad1ce38f8cbb954e2cac418d61533cf9e798155ee2d71" alt="Image" width="13%" /></div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//fceffd51-f65d-45aa-b872-1254bfdcc852/markdown_0/imgs/img_in_image_box_843_630_999_725.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A23%3A09Z%2F-1%2F%2Fe85787f84aa96441b60f0bc413a93d93baa015f9b75e494e41d81c538b094813" alt="Image" width="13%" /></div>


$$w_{1}\neq(1,1,1) and u2, u3 (= (1, 1, 0).$$

$$\mu^{*}(v)=0$$

$$\mu^{*}(v)=0.$$

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//fceffd51-f65d-45aa-b872-1254bfdcc852/markdown_0/imgs/img_in_image_box_626_891_856_997.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A23%3A14Z%2F-1%2F%2F79bdcfedd27a66877bacb01d46cf34d58c28d5c8ec366dd37a9f9f8c0b5b066c" alt="Image" width="19%" /></div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//fceffd51-f65d-45aa-b872-1254bfdcc852/markdown_0/imgs/img_in_image_box_338_870_583_996.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A23%3A14Z%2F-1%2F%2Fbad3184caf92a2e05469e1ba005af75d88edd0bc91455c939c8777635ea6d8ad" alt="Image" width="20%" /></div>


$$\begin{array}{r}{\mu^{*}(v)=\frac{1}{2}}\end{array}$$

<div style="text-align: center;">Figure 14: (1,0,0).(v) = 0.</div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//fceffd51-f65d-45aa-b872-1254bfdcc852/markdown_0/imgs/img_in_image_box_479_1196_684_1324.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A23%3A16Z%2F-1%2F%2Fffbd2eceb9b37d4a0ebb566c438fa2171ac391586220928d7abcef5ad80ab2d7" alt="Image" width="17%" /></div>


$$\begin{array}{r}{\mu^{*}(v)=\frac{3}{2}.}\end{array}$$

$$\begin{array}{r}{\mu^{*}(v)=\frac{1}{2}}\end{array}$$

### 3.2 Second round: vertices to faces 

Recall that $\mu^{*}(v)$ is the remaining charges of v after applying rules R0-R2. We define the following discharging rules between the vertices and 8-faces of G:


<div style="text-align: center;"><html><body><table border="1"><tr><td>(v) v</td><td>32</td><td>1</td><td>12</td><td>0</td></tr><tr><td>(1,1,1)</td><td>$\smile$</td><td>$\smile$</td><td></td><td>fig.11</td></tr><tr><td>(1,1,0)</td><td>$\smile$</td><td>$\smile$</td><td>$\smile$</td><td>fig. 12</td></tr><tr><td>(1,0,0)</td><td>$\smile$</td><td>$\smile$</td><td>fig. 13</td><td>fig. 14</td></tr><tr><td>(0,0,0)</td><td>fig. 15</td><td>fig. 16</td><td>fig. 17</td><td></td></tr></table></body></html></div>


<div style="text-align: center;">Table 1: Available amount of charges for each type of 3-vertex after applying R0-R2</div>


R3 If a 3-vertex v is not a (1,0,0)-vertex, then it gives $\frac{\mu^{*}(v)}{n_{1}}$ to each incident 8-face, where (ci)$n_{1}$ is the number of incident 8-faces.



R4 For a (1,0, 0)-vertex v, let $n_{2}$ be the number of 8-faces incident to v and to its 2-neighbor. Vertex v gives $\frac{\mu^{*}(v)}{n_{2}}$ to each of these $n_{2}$ 8-faces.



Recall that, given a face f,the initial amount of charge $\mu(f)=d(f)-9$ so all k-faces with $k\geq9$ have a positive charge. Moreover, after applying R3-R4, every 3-vertex v will have a remaining charge of at least 

$\begin{array}{r}{\mu^{*}(v)-n_{i}\cdot\frac{\mu^{*}(v)}{n_{i}}=0\mathrm{~f o r~}1\leq i\leq2}\end{array}$ 



As a result, it remains to verify that every 8-face f will receive at least charge 1 so that its final charge will be $\mu^{*}(f)\geq\mu(f)-9+1=8-8=0$ 



To generate every possible 8-face efficiently, we introduce the following encoding of a configuration around an 8-face.



## Encoding a face f:

• For every pair of consecutive 3-vertices in clockwise order, count the number of 2-vertices in between. We obtain a circular sequence of integers in clockwise order of length equal to the number of 3-vertices of f. Since G has no 2+-paths by Lemma 6,each integer is in {0,1}. Observe that there are at most as many ways to write this sequence of integers as the number of 3-vertices of f. Indeed, we can choose any 3-vertex v as a starting point and start counting the number of 2-vertices between v and the next 3-vertex in clockwise order. We choose as representative the first one in the lexicographic order where 1 precedes o and call it the number-word of f.



<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//d53ca8ba-fec0-4ef1-9562-d3cea9a7c8c9/markdown_0/imgs/img_in_image_box_323_934_850_1212.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A17%3A35Z%2F-1%2F%2Fc8d6b31a81fe66706c29f740427aec4565c7e731d601e51f6f032e7d1b81bd07" alt="Image" width="44%" /></div>


<div style="text-align: center;">Figure 18: Examples of number-words on 8-faces.</div>


## Examples:

– Take the 8-face in Figure 18i as an example. We consider the 3-vertices in clockwise order starting at any 3-vertex, say v1. We get v1, v3, v4, v5, v6, v7. Now, we count the number of 2-vertices between two consecutives vertices in that sequence. More precisely, there is one 2-vertex (v2) in between v1and v3, then none between $v_{3}$ and $v_{4}$ , and so on. This gives us the sequence of numbers 100001. Had we chosen another starting 3-vertex (say v3) we would have obtained another sequence (000011).Among all of these different sequences, we choose the one that comes first in the lexicographic order where 1 comes before 0. And that sequence is 110000, the number-word of f, which corresponds to the starting 3-vertex v7.



– We can do the same with the 8-face in Figure 18ii. The number-word for f is 100100. Observe that this sequence can be obtained by taking, in clockwise order, either v7 or v3 as a starting point.

• Due to our discharging rules, we are interested in configurations around 3-vertices. So, given a 3-vertex v on f, we choose the following letters to encode the neighborhood outside f of v:

- c means that v has a 2-neighbor outside f.

– b means that v has a (1, 1, 0)-neighbor outside f.

- a represents the rest of the possible neighbors of v. In other words, the neighbor of v outside f is a 3-vertex that is not a (1,1, 0)-vertex.



Observe that there may be multiple starting 3-vertices that give the same number-word for f. Given one possible starting 3-vertex of the number-word nw, we insert between each pair of consecutive integers of nw the letter encoding of the neighborhood outside f of the corresponding 3-vertex. We obtain an alternating sequence f w of integers and letters for each starting 3-vertex.

Among the possible alternating sequences f ws, we choose the one where the subsequence of letters is the smallest in alphabetical order. We call this alternating sequence the full-word of f and the corresponding subsequence of letters the letter-word of f.



<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//1509cff5-bd60-41c6-9ab8-d1f1a02c8c6f/markdown_0/imgs/img_in_image_box_219_599_962_918.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A21%3A10Z%2F-1%2F%2Fc5fa4fcfaf44fdaa55b86a534274a5867274d4ec68a369f47ebe0af58cd1832f" alt="Image" width="62%" /></div>


<div style="text-align: center;">Figure 19: Examples of full-words on 8-faces.</div>


## Examples:

–Take the 8-face  in Figure 19i as an example. It is the same face as in Figure 18i, this time with more information about the neighborhood of the 3-vertices outside of f. Observe that when we do not have extra information about the neighborhood of a 3-vertex outside of f (it could be a, b, or c),we will denote it a for now and explain it later on. We consider the neighborhood of each 3-vertex,starting with the one that comes right after the first number, which is the 3-vertex v1. In order, they corresponds to the letters a, a, b, c, a, c, which give us the letter-word aabcac. Finally, we combine these the number-word and the letter-word into the full-word 1a1a0b0c0a0c.

Wecan do the same with the 8-face in Figure 19ii, which is the face in Figure 18ii with extra information. When we choose the letter-word for , we need to consider two encodings, one that starts with the 3-vertex that comes right after v7 in clockwise order, namely v1, or the one after v3,namely v5. These give us two sequence of letters aaccaa and caaaac respectively. For our letterword, we choose the first one in alphabetical order, which is aaccaa. Finally, we get the full-word 1aOaOc1cOaOa.



### Observation 1. Each face has a unique encoding full-word and each full-word uniquely defines a face

Under each 8-cycle of Figures 7, 9 and 24, you have the corresponding encoding of the reducible configuration if it were an 8-face.



In what follows we explain the generation of all possible 8-faces, how to check which ones are reducible and which ones will obtain enough charge from its incident 3-vertices by R3 and R4. The corresponding pseucode is summarized in Algorithm 1.



Algorithm 1: Filtering forbidden and dischargeable full-words corresponding to faces with a given 
size.

Data: forbidden_subwords,dictionary_of_charges,number_words, alphabet,target_charge.
Result: The list of full-words that are not forbidden nor dischargeable.

1 foreach number_word∈ number_words do 

2n= length of number_word;
3letter_words = set of words of size n in alphabet;
4foreach letter_word∈ letter_words do 

5build full_word from number_word and letter_word;
6if full_word does not contain a subword in forbidden_subwords then 
7Compute the charge of full_word using dictionary_of_charges;
8if charge< target_charge then 

9Write full_word to output;
10end 

11end 

12end 

13 end 

Since G has no 2+-paths and f has length 8, there can be at most four 2-vertices on f. On the other hand given a number-word nw of ,the number of 2-vertices of f is given by the number of 1s in nw. Therefore, one can easily check the following observation:

Observation 2. The only possible number-words for 8-faces in G are 1111, 11100, 11010, 110000, 101000,100100,1000000,and 00000000.



Since the process of generating these number-words is done naively and it is not the main focus of the algorithm, we will not go into technical details. However, the script is available at https://gite.lirmm.fr/discharging/planar-graphs. For this case, the set of number-words is small enough that it can even be checked manually.



Now, for each number-word nw, we can generate all possible sequences of letters in {a, b, c} with the same length as nw that we will then interlace with nw to create an alternating sequence corresponding to a full-word (line 5 of Algorithm 1). Observe that during this process of generation, we may obtain several words representing the same face and only one of them is the unique full-word encoding f. This has no influence on the correctness of our algorithm, only the time complexity, as some faces might be checked multiple times. Here, it is possible to identify the symmetries in the generated words in order to keep the unique full-words. However, in practice,at least for our case, this subroutine adds complications with minimal time gain.

The list of full-words described above corresponds to all possible neighborhoods at distance at most 2 of an 8-face. We filter out every neighborhood that either contains a reducible configuration of Lemmas 7 to 10 (line 6 of Algorithm 1), or has enough charge available for its 8-face by R3 and R4 (line 8 of Algorithm 1).

In order to check that the corresponding subgraph of a full-word contains a reducible configuration, we encode the latter using similar conventions as for the neighborhood of the 8-faces. Indeed, the considered configuration is encoded as seen from an incident face. Thus, one configuration may have multiple diferent encodings (depending on the incident faces) and we call these encodings forbidden subwords. Afull-word that contains a forbidden subword is forbidden.



Since we always consider the worst case scenario, if a forbidden subword contains a letter a, then one can always build two other ("weaker") forbidden subwords by replacing this a by b or c. Therefore, whenever we consider a forbidden subword containing a, we also implicitly consider the other "weaker" subwords. See Figures 6 to 8 and 24 where the captions contain all possible forbidden ("strong") subwords of each reducible configuration. In a general case, one can define a diferent symbol (another letter, say d for example) that can be rewritten as multiple different letters (here a, b, and c). Our choice was a for simplicity.

In the code implementation of Algorithm 1, we define a forbidden subword as a regular expression and rewriting rule (formal grammar) in which a can be rewritten as b or c.



### Observation 3. In a forbidden subword, a can mean a, b, or c in a real encoding

Now, recall that a full-word is actually circular and is read in clockwise order. Thus, in order to check whether it is forbidden, one has to check if it contains a forbidden subword or its mirror. Once we removed the forbidden subword, we are ready to move to the next step of the algorithm.



The next step (lines 7-8 of Algorithm 1)is to check, for every full-word fw, whether the 3-vertices of the corresponding subgraph give enough charge tof according to R3 and R4 (at least a total charge 1). If it is the case, we say that fw is dischargeable. Similar to the encoding of the reducible configurations, we can also encode into a dictionary the configurations from Figures 11to 17. The encoding of each entry of the dictionary corresponds to a possible neighborhood of a 3-vertex, along with $\frac{\mu^{*}(v)}{3}$ ·for the worst case scenario in R3 (Figures 11, 12 and 15 to 17) and $\frac{\mu^{*}(v)}{2}$ ·for R4 (Figures 13 and 14). To work with integers, we multiply by 12the charge of each vertex and each face of G. In Table 2, we detail the dictionary entries for each configuration.


<div style="text-align: center;"><html><body><table border="1"><tr><td>fig.11 1c1:0</td><td>fig.12</td><td>fig. 13</td><td>fig. 14i</td><td>fig. 14ii</td><td>fig. 15</td><td>fig. 16</td><td>fig.17 0b0c1:2</td></tr><tr><td>1a1:0</td><td>1a0:3 OcO:0</td><td>1b0 : 0 1a0c1:0</td><td>Oa1c1:0</td><td>Oa0:6</td><td>0b0:4 Oa0c1:4</td><td>1c0:0</td><td>1c0a0c1:2</td></tr></table></body></html></div>


<div style="text-align: center;">Table 2: The dictionary of charges. Each entry is written as "<encoding>:<charge>"Every value was multiplied by 12 to get an integer.</div>


Observe that, in our case, every encoding in a dictionary entry starts and ends with a number. Thus, we have the following observation.



### Observation 4. The encoding in a dictionary entry always has odd length

As a consequence, the 3-vertex v that holds the charge in the encoding of a dictionary entry corresponds to either 



the letter in the middle when it has length 3 or 7,

or the letter in second position when it has length 5.

Once again, each encoding can be read from left to right or right to left. Note that one has to be mindful of the position of v when reading an encoding of length 5 from right to left.



In order to count the total amount of charge that an 8-face will receive from its 3-vertices, the algorithm consists of sliding a window of odd length across the circular full-word. We start with the window of the largest possible length (7 according to our dictionary) in order to have the most information about the neighborhood of v. At each step, it searches for the corresponding encoding (or its mirror) in the dictionary and if it exists,it marks the position as "discharged" and adds the corresponding amount of charge to its total amount. For a given window size, if the corresponding subword is not in the dictionary, then it means that the dictionary entry corresponding to v must have an encoding of smaller length (recall that the dictionary entries are exhaustive).Then, it suffi ces to verify that the total amount is at least 12 (target_charge) since we multiplied every charge by 12. In such a case, we know that our 8-face will end up with a non-negative amount of charge.

### 3.3 Third round: faces to faces 

We ran Algorithm 1 to compute the outcome of the second round of discharging. The only remaining type of face which was output by the algorithm (full-word: 1c1a0a1a0a) corresponds to the face f in Figure 20. We define another discharging rule R5 to take care of this last case.



R5 Let f and f′be as depicted in Figure 20.If f′is an 8-face,then f′gives 1 to f.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//205542ba-cd84-4e1e-bb74-6e6cc17f4944/markdown_0/imgs/img_in_image_box_445_109_735_399.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A17%3A26Z%2F-1%2F%2Ff85ceb7e736613d7dc08c2c86a62f95e36019b997f6f42470c94384eed457ab7" alt="Image" width="24%" /></div>


<div style="text-align: center;">Figure 20: v3, v(c, v′, vτ (ci (1, 1, 0)</div>


We show that after applying R5, we get $\mu^{*}(f)\geq0$ and $\mu^{*}(f^{\prime})\geq0$ .Recall that 8-faces have starting charge −1.



First of all, by Figure 13 and R4, if $f^{\prime}$ is not an 8-face, then $v_{4}$ and $v_{6}$ each give $\frac{1}{2}$ to f. So,

$$\mu^{*}(f)\geq-1+2\cdot\frac{1}{2}=0.$$

If $f^{\prime}$ is an 8-face, then $v_{4}$ and v6 each give $\frac{1}{4}$ to f by Figure 13 and R4, and f′gives $f{\mathrm{~\textstyle{\frac{1}{2}}~}}$ by R5. Thus,

$$\mu^{*}(f)\geq-1+2\cdot{\frac{1}{4}}+{\frac{1}{2}}=0.$$

Now, let us show that $\mu^{*}(f^{\prime})\geq0$ . We know that $f^{\prime}$ is an 8-face so $\mu(f^{\prime})=-1$ and $f^{\prime}$ gives $\frac{1}{2}$ to f by R5.Let $f^{\prime}=v_{4}^{\prime}v_{4}v_{5}v_{6}v_{6}^{\prime}v_{6}^{\prime\prime}v_{8}v_{4}^{\prime\prime}$ . By Figure 10iii,$v_{4}^{\prime\prime}$ cannot be a 2-vertex so it must be a 3-vertex. Symmetrically,$v_{6}^{\prime\prime}$ must also be a 3-vertex. By Figure 10ii,$v_{8}$ must also be a 3-vertex. Observe that R5 can thus only apply once to f′.  Lett $u_{4}^{\prime\prime}$ ,$u_{6}^{\prime\prime}$ , and $u_{8}$ be the neighbors that do not lie on $f^{\prime}$ of $v_{4}^{\prime\prime}$ ,$v_{6}^{\prime\prime}$ , and v8 respectively.

Observe that v4 and $v_{6}$ each give $\frac{1}{4}$ to $f^{\prime}$ by Figure 13 and R4. Moreover, since $v_{4}^{\prime}$ cannot have a 2-neighbor by Figure 10iii,$v_{4}^{\prime}$ gives at least $\frac{1}{3}$ to $f^{\prime}$ by Figures 15 and 16 and R3. Symmetrically, the same holds for $v_{6}^{\prime}$ We conclude with the following cases:

● If $u_{4}^{\prime\prime}$ (o $\left.u_{6}^{\prime\prime}\right)$ is a 3-vertex, then $v_{4}^{\prime\prime}$ (or v′) gives at least $\frac{1}{3}$ to $f^{\prime}$ by Figures 15 and 16 and R3. To sum up,

$$\mu^{*}(f^{\prime})\geq-1-\frac{1}{2}+2\cdot\frac{1}{4}+3\cdot\frac{1}{3}=0.$$

• If $u_{4}^{\prime\prime}$ and $u_{6}^{\prime\prime}$ are 2-vertices, then $u_{8}$ must be a 3-vertex by Figure 10i. In that case, v gives at least $\frac{1}{3}$ to f′by Figures 15 and 16 and R3. To sum up,

$$\mu^{*}(f^{\prime})\geq-1-\frac{1}{2}+2\cdot\frac{1}{4}+3\cdot\frac{1}{3}=0.$$

To conclude, we started with a negative total amount of charge on the vertices and faces of G by Equation (1)and after our discharging procedures, which preserve the total amount of charge, we ended up with a non-negative amount of charge on each vertex and face of G. This is a contradiction, so G does not exists and this ends the proof of Theorem 2.



## 4 Discussion on Theorem 2

The discharging method is commonly used on planar graphs, very often because of their sparseness. Sometimes,the planarity of the graph is not needed, in which case the proofs hold for more general classes of sparse graphs (for example, graphs with bounded maximum averaqe deqree mad $\begin{array}{r}{\mathfrak{l}(G)=\operatorname*{m a x}_{H\subseteq G}\frac{2|E(H)|}{|V(H)|})}\end{array}$ 1. This was the case for the proof of Theorem 1 for example. However, when we increase the density of the graph by decreasing the girth of the planar graph or by increasing the maximum average degree, the result might hold for one case but not the other. In particular, the smallest class of graphs of bounded mad that contains planar graphs with girth at least g has mad $\begin{array}{r}{<\frac{2g}{g-2}}\end{array}$ .The clearest example showing that planarity is needed is the Petersen graph with 

one edge removed: it has $\textstyle{\mathrm{m a d}}={\frac{14}{5}}$ ·and it needs 8 colors, while all subcubic planar graphs are 7-colorable [7,10].Observe that the class of graphs with mad $\textstyle\leq{\frac{14}{5}}$ does not even contain all planar graphs with girth 6.

For girth 8, the corresponding graphs with bounded mad verify mad $\textstyle<{\frac{8}{3}}$ .If Theorem 2 is generalizable to graphs with mad $\textstyle<{\frac{8}{3}}$ ,then it would be optimal in terms of mad as the Petersen graph with one vertex removed has mad =83and it needs 7 colors. On the other hand, it is unclear whether there exists a planar graph with girth 7 needing 7 colors.



A 5-cycle with a subdivided chord, which has mad $\textstyle={\frac{7}{3}}$ ,shows that a generalization of Theorem 2 to graphs with mad $\textstyle<{\frac{8}{3}}$ would also be optimal in terms of number of colors. Once again, it does not mean that there exists a planar graph with girth 8 that needs 6 colors.



In what follows, we provide a planar subcubic construction, with relatively high girth that needs 6 colors.Precisely, we provide a construction of a planar subcubic graph having girth 6 and $\chi^{2}\geq6$ 

We call our 5 colors a, b, c, d, and e.

Lemma 13. The graph $G^{\prime}(u_{1},u_{2},v_{1},v_{2})$ in Figure 21i has the following properties:

$G^{\prime}(u_{1},u_{2},v_{1},v_{2})$ is planar and subcubic.

$G^{\prime}(u_{1},u_{2},v_{1},v_{2})$ has girth 6.

• The distance in $G^{\prime}(u_{1},u_{2},v_{1},v_{2})$ between u1 and v1 is 5.

• For every 5-coloring φ of $G^{\prime}(u_{1},u_{2},v_{1},v_{2})$ ,if $\phi(u_{1})=\phi(v_{1})$ ,then $\phi(u_{2})=\phi(v_{2})$ 

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//5ae4451a-a764-47b9-acfc-c10996f6ad8b/markdown_0/imgs/img_in_image_box_204_667_980_907.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A17%3A14Z%2F-1%2F%2Fc3423c2efad6a75265ae31e9388bf2a1865447a4686e5d81c3aa1bb756a934b4" alt="Image" width="65%" /></div>


<div style="text-align: center;">Figure 21</div>


Proof. One can verify that $G^{\prime}(u_{1},u_{2},v_{1},v_{2})$ is planar, subcubic, has girth 6, and that the distance between $u_{1}$ and $v_{1}$ is 5 thanks to Figure 2li. It remains to prove that if $\phi(u_{1})=\phi(v_{1})$ 1, then $\phi(u_{2})=\phi(v_{2})$ for every 5-coloring φ of $G^{\prime}(u_{1},u_{2},v_{1},v_{2})$ 



Suppose by contradiction that there exists a 5-coloring φ of $G^{\prime}(u_{1},u_{2},v_{1},v_{2})$ such that $\phi(u_{1})=\phi(v_{1})=a$ ,but $b=\phi(u_{2})\neq\phi(v_{2})=c$ . We can assume w.l.o.g. that $\phi(u_{3})=d\;{\mathrm{a n d}}\;\phi(u_{4})=e$ . As a result, we have $\phi(v_{3})=e$ ！and $\phi(v_{4})=d$ . Since w1 sees u2, u3, and $v_{3},\phi(w_{1})\in\{a,c\}$ . Since $x_{2}$ sees u2, u4, and $v_{4},\:\phi(x_{2})\in\{a,c\}$ . Since 2 sees v2, v3, and $u_{3},\:\phi(y_{2})\in\{a,b\}$ . Since w2 sees v2, v4, and $u_{4},\:\phi(w_{2})\in\{a,b\}$ 

● If $\phi(x_{2})=c$ , then φ(w1) = a,$\phi(w_{2})=b,$ and $\phi(y_{2})=a$ . However,$x_{1}$ sees $u_{3}$ ,$w_{1}$ ,$w_{2}$ ,$x_{2}$ , and $u_{4}$ which are colored d, a, b, c, and e respectively. So, x1 is not colorable.



 If $\phi(x_{2})=a$ ,then $\phi(w_{1})=c$ 

− If $\phi(w_{2})=b$ , then $x_{1}$ is not colorable since it sees $u_{3}$ , w1, w2,$x_{2}$ , and $u_{4}$ which are colored d, c, b,a, and e respectively.



$\mathrm{If}\phi(w_2)=a$ ,then $\phi(y_{2})=b$ and $y_{1}$ is not colorable since it sees $w_{1}$ ,$w_{2}$ ,$v_{4}$ ,$y_{2}$ , and $v_{3}$ which are colored c, a, d, b, and e respectively.



Lemma 14. The graph $G_{\neq}(u_{1},u_{2},v_{1},v_{2})$ in Figure 22i has the following properties:

$G_{\neq}(u_{1},u_{2},v_{1},v_{2})$ is planar and subcubic.

$G_{\neq}(u_{1},u_{2},v_{1},v_{2})$ has girth 6.

• The distance in $G_{\neq}(u_{1},u_{2},v_{1},v_{2})$ between u1 and v1 is 5.

• Every 5-coloring φ of $G_{\neq}(u_{1},u_{2},v_{1},v_{2})$ satisfies $\phi(u_{1})\neq\phi(v_{1})$ and $\phi(u_{2})=\phi(v_{2})$ 

$$G_{\neq}(u_{1},u_{2},v_{1},v_{2}) in Lemma 14.$$

<div style="text-align: center;">Figure 22</div>


Proof. One can verify that $G_{\neq}(u_{1},u_{2},v_{1},v_{2})$ is planar, subcubic, has girth 6, and that the distance between u1and v1 is 5 thanks to Figure 21i. Now, let φ be a 2-distance 5-coloring of $G_{\neq}(u_{1},u_{2},v_{1},v_{2})$ 

First, observe the following:

Claim 1. We have $\left\{\phi(w_{1}),\phi(s_{1}),\phi(t_{1}),\phi(u_{3}),\phi(v_{3})\right\}\neq\left\{a,b,c,d,e\right\}{~a n d~}\left\{\phi(y_{1}),\phi(s_{1}),\phi(t_{1}),\phi(u_{4}),\phi(v_{4})\right\}\neq$ 

$\{a,b,c,d,e\}$ 



Proof. By symmetry, we can suppose by contradiction that $\{\phi(w_{1}),\phi(s_{1}),\phi(t_{1}),\phi(u_{3}),\phi(v_{3})\}=\{a,b,c,d,e\}$ Since $\phi(x_{1})\notin\{\phi(s_{1}),\phi(t_{1}),\phi(u_{3}),\phi(v_{3})\}$ , we get $\phi(w_{1})=\phi(x_{1})$ ,in which case $\phi(w_{2})=\phi(x_{2})$ by Lemma 13due to $G^{\prime}(w_{1},w_{2},x_{1},x_{2})$ 1. However,$\phi(w_{2})\notin\{\phi(w_{1}),\phi(s_{1}),\phi(u_{3})\}$ ·and $\phi(x_{2})\notin\{\phi(x_{1}),\phi(t_{1}),\phi(v_{3})\}$ }, which is impossible since $\{\phi(w_{1}),\phi(s_{1}),\phi(t_{1}),\phi(u_{3}),\phi(v_{3})\}=\{a,b,c,d,e\}$ 



We can assume w.l.o.g. that φ(u1) = a, φ(u2) = b, φ(u3) = c, and $\phi(u_{4})=d$ . We claim the following.

Claim 2. We must have $\{\phi(v_{3}),\phi(v_{4})\}\neq\{c,d\}$ 

Proof. If $\{\phi(v_{3}),\phi(v_{4})\}=\{c,d\}$ ,then $\phi(v_{3})=d$ and $\phi(v_{4})=c$  Observe that $\phi(w_{1}),\;\phi(s_{1})$ ,and $\phi(t_{1})$ must all be distinct and they are also different from $\{c,d\}$ . As a result, we get $\{\phi(w_{1}),\phi(s_{1}),\phi(t_{1}),\phi(u_{3}),\phi(v_{3})\}=$ $\{a,b,c,d,e\}$ ,which is impossible by Claim 1.



Claim 3. If $\phi(v_{4})\quad=\quad c$ ,then $d\quad\notin\quad\{\phi(w_{1}),\phi(x_{1}),\phi(x_{2})\}$ . Symmetrically,${\it i f}\quad\phi(v_{3})\quad=\quad d$ , then $c\quad\notin\quad$ 

$\{\phi(y_{1}),\phi(z_{1}),\phi(z_{2})\}$ 



Proof. If $\phi(v_{4})\;=\;c,$ , then suppose by contradiction that $d\in\{\phi(w_{1}),\phi(x_{1}),\phi(x_{2})\}$ Observe that $\phi(y_{1})$ $\phi(s_{1})$ ,and $\phi(t_{1})$ /must all be distinct andthey are also different from $\{c,d\}$ As a result, we get $\{\phi(y_{1}),\phi(s_{1}),\phi(t_{1}),\phi(u_{4}),\phi(v_{4})\}=\{a,b,c,d,e\}$ ,which is impossible by Claim 1.

By symmetry, the same arguments hold for $c\notin\{\phi(y_{1}),\phi(z_{1}),\phi(z_{2})\}$ when $\phi(v_{3})=d$ 

Now, suppose by contradiction that we have the following cases.

Case 1:$\phi(u_{1})=\phi(v_{1})$ 

In this case,$\phi(v_{1})=\phi(u_{1})=a$ . Note that $\phi(v_{2})\notin\{\phi(v_{1}),\phi(u_{3}),\phi(u_{4})\}=\{a,c,d\}$ ·. Moreover, if $\phi(v_{2})=e$ then we necessarily have $\phi(v_{3})=d$ and $\phi(v_{4})=c$ :which is impossible due to Claim 2. As a result,$\phi(v_{2})=b$ 

By Claim 2 and by symmetry, we can assume that $\phi(v_{3})\;=\;e$ and as a consequence,$\phi(v_{4})\;=\;c$ By Claim 3,$d\;\notin\;\{\phi(w_{1}),\phi(x_{1}),\phi(x_{2})\}$ ·. Consequently, φ(w1) = a and $\phi(x_{1})\;=\;a$ , which in turn implies that $\phi(w_{2})=\phi(x_{2})=b$ by Lemma 13 and $G^{\prime}(w_{1},w_{2},x_{1},x_{2})$ . Hence,$\phi(s_{1})=e$ and we get a contradiction since 

$\phi(y_{1})\notin\{\phi(w_{1}),\phi(s_{1}),\phi(u_{2}),\phi(u_{4}),\phi(v_{4})\}=\{a,e,b,d,c\}$ 



$$\phi(u_{2})\neq\phi(v_{2})$$

Since $\phi(v_{2})\;\notin\;\{\phi(u_{2}),\phi(u_{3}),\phi(u_{4})\}\;=\;\{b,c,d\}$ ,we have $\phi(v_{2})\in\{a,e\}$ .By Claim 2 and by symmetry,we can assume that $\phi(v_{3})\;\in\;\{a,e\}$ . As a consequence,$\{\phi(v_{2}),\phi(v_{3})\}\;=\;\{a,e\}$ and $\phi(v_{4})\;=\;c$ . By Claim 3,d $\notin\{\phi(w_{1}),\phi(x_{1}),\phi(x_{2})\}$ . Consequently,$\phi(w_{1})=\phi(v_{2})$ and $\phi(x_{1})=b$ . Hence,$\phi(s_{1})=\phi(v_{3})$ and we get a contradiction since $\phi(y_{1})\notin\{\phi(w_{1}),\phi(s_{1}),\phi(u_{2}),\phi(u_{4}),\phi(v_{4})\}=\{a,e,b,d,c\}$ □

Lemma 15. The qraph in Fiqure 23 is a planar subcubic qraph of qirth 6 with 2-distance chromatic number at least 6.



<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//554ecfe4-703c-4738-a1ac-86161baa9d43/markdown_0/imgs/img_in_image_box_378_343_807_624.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A17%3A36Z%2F-1%2F%2F041b471e4e2caa78dcc1909c5a9948d67e11db195087ffa3b1b2c09d44ea0477" alt="Image" width="36%" /></div>


<div style="text-align: center;">Figure 23: A non-5-colorable planar subcubic graph of girth 6.</div>


Proof. One can easily verify that the graph G in Figure 23 is planar, subcubic, and has girth 6. Suppose by contradiction that there exists a 2-distance 5-coloring φ of G. Suppose w.l.o.g. that $\phi(w_{1})=a,\;\phi(u_{1})=b$ 7$\phi(u_{2})=c,\mathrm{and}\phi(v_{1})=d$ . By Lemma 14,$\phi(v_{2})=\phi(u_{2})=c$ due to $G_{\neq}(u_{1},u_{2},v_{1},v_{2})$ and $\phi(x_{1})\neq\phi(w_{1})$ due to $G_{\neq}(w_{1},w_{2},x_{1},x_{2})$ . Moreover, since $\phi(x_{1})\notin\{\phi(v_{1}),\phi(v_{2}),\phi(u_{1})\}=\{d,c,b\}$ . We must have $\phi(x_{1})=e$ . By Lemma 14, we also have $\phi(w_{2})=\phi(x_{2})$ due to $G_{\neq}(w_{1},w_{2},x_{1},x_{2})$ 1. Since $\phi(w_{2})\notin\{\phi(w_{1}),\phi(u_{1})\}=\{a,b\}$ ·and $\phi(x_{2})\notin\{\phi(v_{1}),\phi(x_{1})\}=\{d,e\}$ , we get $\phi(w_{2})=\phi(x_{2})=c$ . By symmetry, we also get $\phi(w_{2}^{\prime})=\phi(x_{2}^{\prime})=c,$ which is impossible since w2 sees w′2.



# 5Generalization of the vertices-to-faces discharging verification al gorithm  

In Section 3.2, we presented an algorithm (Algorithm 1) that automates the discharging procedure with a given set of reducible configurations. This becomes extremely helpful for proofs where the discharging procedure involve a large case analysis. For the input we efficiently encode a face, the set of reducible configurations, as well as the amount of charge of a vertex depending on its neighborhood. The corresponding computer program was written in Python. The source code and its documentation is publically available on https://gite.lirmm.fr/discharging/planar-graphs. In the case of Theorem 2, the execution time takes few seconds on a standard machine.



On the public repository, we also provide another example where we proved the 2-distance 8-choosability of planar graphs with maximum degree 4 and girth at least 7, a result by Cranston et al. in [4], using a small amount configurations that can be easily reduced (by hand or by computer) and very naive discharging rules.The idea is to move towards a computer automation of proofs using the discharging method.

Our approach can be applied to other problems on planar graphs by concentrating charges on the vertices of the graph when the distribution of charges is made (according to the Euler formula). First, one has to obtain a non-negative sum of charges on the vertices (by realizing an easy discharging procedure for example).This concentrates the difficulty of the problem on the second round of discharging. In this round, one has to redistribute the remaining charge of the vertices to the faces with negative charge and that is where our algorithm can come in handy. Note that the way our algorithm is designed, a vertex can also take charge from a face by giving it a negative charge.



The encoding of a face with a number-word and a letter-word can be done in the same way. In our case,since G has no 2+-paths, the number-word of a face is composed of integers in {0,1}. But this alphabet can be extended to $\{0,1,\ldots,k{-}1\}$ if G has no $k^{+}\mathrm{-p a t h s}$ ;. Observe that one can partition a face into i-paths 

$(0\leq i\leq k)$ and consider that each path contains only one endvertex. Therefore, in order to obtain the starting number-words for a face of size d(f), it suffices to decompose d(f) into sums where each term corresponds to the number of vertices in an i-path.



As for the letter-words, it suffices to choose a letter for each different neighborhood of interest outside the considered face. In our case, three letters are suficient but one can always work with a larger alphabet to suit the considered problems. Once the convention for the encoding of a face is fixed, the reducible configurations and entries of the dictionary of charges can be done in the same way.



There are a few details to note about the entries of the dictionary. First, the position of the vertex v holding the charge must be in the center of the entry (or just left of the center). Second, the encoding has to start and end with a number. These properties can be guaranteed by extending the encoding with every possible sequence up to a certain length. Finally, one has to be mindful that v is in the center when the length of the encoding is congruent to 3 modulo 4, and left of the center when it is congruent to 1 modulo 4.

Moreover, we would like to note that, when a discharging procedure along with the given reducible config urations does not prove the desired result, Algorithm 1 returns a suffi cient set of missing configurations (to be reduced). This helps to pinpoint the possible diffi culty of the proof using discharging. In practice, we started out with a simple discharging procedure. Then, we proceed by reducing the missing configurations returned by Algorithm 1. When there are non-reducible configurations, we further refine our discharging procedure and repeat the process until we reach a suffi cient set of discharging rules and reducible configurations. This is how we obtained the configurations in Lemmas 7 to 10. In that sense, Algorithm 1 is not only a tool to verify a proof but also a tool to assist the research process.



We also wanted to prove that subcubic planar graphs with girth at least 11 are 2-distance 5-colorable (which would have improved the non-list version of the result in [3] by Borodin and Ivanova). The computer program returned the problematic configurations which made us realize the difficulty of finding the right discharging rules and reducible configurations.



## Acknowledgements 

We would like to thank Mickael Montassier and Alexandre Pinlou for the helpful discussions on earlier versions of this paper. The second author was supported by the French ANR project DISTANCIA: ANR-17-CE40-0015.

## References 

[1] K. Appel and W. Haken. Every planar map is four colorable. part I. discharging. Illinois Journal of Mathematics, 21:429–490, 1977.
[2] K. Appel, W. Haken, and J. Koch. Every planar map is four colorable. part II. reducibility. Illinois Journal of Mathematics, 21:491–567, 1977.
[3] O.V. Borodin and A.O. Ivanova. List 2-facial 5-colorability of plane graphs with girth at least 12. Discrete Mathematics, 312:306–314, 2012.
[4] D. Cranston, R. Erman, and R. Skrekovski. Choosability of the square of a planar graph with maximum degree four. Australian Journal of Combinatorics, 59(1):86–97, 2014.
[5] D. Cranston and S.-J. Kim. List-coloring the square of a subcubic graph. Journal of Graph Theory, 1:65–87,2008.
[6] D. W. Cranston and D. B. West. An introduction to the discharging method via graph coloring. Discrete Mathematics, 340(4):766–793, 2017.
[7] S.G. Hartke, S. Jahanbekam, and B. Thomas. The chromatic number of the square of subcubic planar graphs. arXiv:1604.06504, 2018.
[8] Hoang La and Mickael Montassier. 2-distance list (∆ + 2)-coloring of planar graphs with girth at least 10,2021.
[9] N. Robertson, D. Sanders, P. Seymour, and R. Thomas. The four-colour theorem. Journal of Combinatorial Theory, Series B, 70(1):2–44, 1997.


[10] C. Thomassen. The square of a planar cubic graph is 7-colorable. Journal of Combinatorial Theory, Series B,128:192–218, 2018.
[11] G. Wegner. Graphs with given diameter and a coloring problem. Technical report, University of Dormund,1977.


## Appendix A Reducible cycles 

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//a018152a-d6f5-4638-ba83-f3209b65b89b/markdown_0/imgs/img_in_image_box_109_365_1045_1493.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A23%3A03Z%2F-1%2F%2F2171182b5f3400ee7d1411231a0ad4bda063501f1746e8dd147c40eeda01fd10" alt="Image" width="78%" /></div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//f8f19a86-892b-403a-9702-69437545b70a/markdown_0/imgs/img_in_image_box_63_132_1034_1274.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A16%3A48Z%2F-1%2F%2Febd1579cab23ba54eff8aa0841b33d32e72e27823b50d0d63ba77dc84bc4838c" alt="Image" width="81%" /></div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//209d5a16-531c-48b2-b71d-d2a873967af6/markdown_0/imgs/img_in_image_box_49_130_1010_1239.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A21%3A21Z%2F-1%2F%2F132e257cc87c13d776ff8443434d5deb3bc286e46b81b256344f8d007b042676" alt="Image" width="80%" /></div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/structure-v3-online//6ad94503-14a2-4c30-998a-a3f2aa695193/markdown_0/imgs/img_in_image_box_127_109_962_970.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A17%3A21Z%2F-1%2F%2Fcacbceeeecab2247c7f6c7b72990981940b7594eef659c04790e0b374906d96f" alt="Image" width="70%" /></div>


<div style="text-align: center;">Figure 24: Reducible cycles.</div>


Proof of Lemma 10.

Proof. The outline of the following proofs uses the same conventions as in the proof Lemma 9.

Proof of Figure c $\mathit{24}i$ .We have $G[S]^{2}=G^{2}[S]$ . Now, we redefine $S=\{v_{7}^{\prime},v_{7},v_{0},v_{1},v_{2}\}$ ·and consider a coloring φ of $G-S$ . The list of remaining colors for $v_{7}^{\prime}$ , v7, v0, v1, and v2 are at least 2, 2, 4, 2, and 2 respectively and we can assume w.l.o.g. that they are respectively {a, b}, {a, b}, {a, b, c, d},$\{c,d\}$ ,and $\{c,d\}$ by Figure 5.Now, we uncolor $v_{3}$ , v4,$v_{4}^{\prime}$ , v5, v6, vc,$v_{6}^{\prime\prime}$ , and $v_{6}^{\prime\prime\prime}$ . The lower bounds on the lists of available colors for every vertex now corresponds to the ones indicated on the figure. Let $\phi(v_{3})=x,\;\phi(v_{4})=y$ ,and $\phi(v_{6})=z$ . We deduce that $L(v_{7}^{\prime})=\{a,b,z\},\thinspace\{a,b,z\}\subset L(v_{7}),\thinspace L(v_{0})=\{a,b,c,d,z\},\thinspace L(v_{1})=\{c,d,x\}$ ,and $L(v_{2})=\{c,d,x,y\}$ Moreover, we claim that $L(v_{4}^{\prime})\neq L(v_{3})$ . Otherwise, we can simply switch the colors of $v_{3}$ and $v_{4}^{\prime}$ in φ and we can extend this coloring to S by Figure 5 as the remaining colors for $v_{1}$ and $v_{2}$ would no longer be $\{c,d\}$ ·while the remaining colors for $v_{7}^{\prime}$ , v7, and $v_{0}$ stay the same.



Thanks to the observations above, we can color these vertices as follow. First, we restrict $L(v_{5})$ to $L(v_{5})\setminus$ $\{a,b\}$  Since $|L(v_{4})|\geq3$ i, we color v4 with a color different from x and y. Now, we color v5, v6, v6,$v_{6}^{\prime\prime}$ , and $v_{6}^{\prime\prime}$ by Figure 1v. Vertices $v_{3}$ and $v_{4}^{\prime}$ are colorable since $L(v_{4}^{\prime})\neq L(v_{3})$ 



If v3 is not colored c, d, or x, then the number of colors remaining for $v_{7}^{\prime}$ , v7, v0, v1, and v2 are at least 2,2, 4, 3, and 2 respectively since $L(v_{1})=\{c,d,x\}$ ·.So, S is colorable thanks to Figure 5.

If $v_{3}$ is colored c, d, or x, then neither v3 nor $v_{4}$ is colored y. In other words,$v_{2}$ has y as an available color while $v_{1}$ does not. Thus,$v_{7}^{\prime}$ , v7, v0,$v_{1}$ , and $v_{2}$ can be colored by Figure 5 as they have at least 2, 2, 4, 2, and 2remaining colors respectively.



Proof of Figure 24ii. If $v_{4}^{\prime\prime}$ sees $v_{6}^{\prime\prime}$ or $v_{6}^{\prime\prime\prime}$ , then they must be at distance exactly 2 since G has girth 8. Say v8 is the common neighbor between $v_{4}^{\prime\prime}$ and $v_{6}^{\prime\prime}$ , then $v_{4}^{\prime\prime\prime}$ , v4, v′, v8, ′, v6, and $v_{6}^{\prime\prime\prime}$ form the reducible configuration from Figure 8i.



If $v_{4}^{\prime\prime}$ sees $v_{7}^{\prime}$ , then they must be at distance exactly 2 since G has girth 8. Say $v_{8}$ is their common neighbor,then $v_{4}^{\prime\prime\prime}$ , v′, v′, v8, v′, v7, and $v_{0}$ form the reducible configuration from Figure 8i. The same holds if $v_{4}^{\prime\prime}$ sees $v_{1}^{\prime}$ , or if $v_{6}^{\prime\prime}$ sees $v_{1}^{\prime}$ 



If $v_{6}^{\prime\prime}$ sees $v_{3}^{\prime}$ , then they must be at distance exactly 2 since G has girth 8. Say $v_{8}$ is their common neighbor,then $v_{6}^{\prime\prime}$ , v8, v′3, v3,v4, v′4, v′, v′, v5, v′, v6,$v_{6}^{\prime}$ , and $v_{6}^{\prime\prime\prime}$ form the reducible configuration from Figure 24ix.

Symmetrically, these observations also hold for $v_{4}^{\prime\prime\prime}$ and $v_{6}^{\prime\prime\prime}$ 

If $v_{3}^{\prime}$ sees $v_{7}^{\prime}$ , then they must be at distance exactly 2 since G has girth 8. Say $v_{8}$ is their common neighbor,then $v_{3}^{\prime}$ , v8, vτ, v7, v0, v1, and $v_{1}^{\prime}$ form the reducible configuration from Figure 8i. The same holds if $v_{5}^{\prime}$ sees $v_{1}^{\prime}$ Therefore, we have $G[S]^{2}=G^{2}[S]$ . We color $v_{6}^{\prime}$ such that $v_{6}^{\prime\prime}$ has 3 colors left and $v_{4}^{\prime}$ such that $v_{4}^{\prime\prime}$ has 3colors left. Then, we color v7 such that $v_{7}^{\prime}$ has 3 colors left. Now, we color v2, v3,$v_{3}^{\prime}$ , v5, v4, v′, v4′, v5, v1, v1,v0, v6, v′, v′, and $v_{6}^{\prime\prime}$ in this order.



Proof of Figure (ci)$\it{24i i}$ . If $v_{6}^{\prime\prime}$ sees $v_{3}^{\prime}$ , then they must be at distance exactly 2 since G has girth 8. Say v is their common neighbor, then $v_{6}^{\prime\prime}$ , v8, v3, v3, v4, v4, v5, v5, v′, v′H′, v6,$v_{6}^{\prime}$ ,and $v_{6}^{\prime\prime\prime}$ form the reducible configuration from Figure 7iv.



If $v_{6}^{\prime\prime}$ sees $v_{1}^{\prime}$ , then they must be at distance exactly 2 since G has girth 8. Say $v_{8}$ is their common neighbor,then $v_{6}^{\prime\prime}$ , v8, vc, v1, v0,$v_{7}$ , and $v_{7}^{\prime}$ form the reducible configuration from Figure 8.

The same observations hold for $v_{6}^{\prime\prime\prime}$ by symmetry.

If $v_{3}^{\prime}$ sees $v_{7}^{\prime}$ , then they must be at distance exactly 2 since G has girth 8. Say $v_{8}$ is their common neighbor,then v′, v8, v′7, v7, v0, v1, and $v_{1}^{\prime}$ form the reducible configuration from Figure 8i.

Now, observe that at least one vertex among $v_{5}^{\prime\prime}$ and $v_{5}^{\prime\prime\prime}$ do not see $v_{1}^{\prime}$ , say $v_{5}^{\prime\prime\prime}$ . Also note that, if $v_{5}^{\prime\prime}$ sees $v_{1}^{\prime}$ then $|L(v_{5}^{\prime\prime})|\geq4$ and $|L(v_{1}^{\prime})|\geq4$ . We color $v_{5}^{\prime}$ such that $v_{5}^{\prime\prime\prime}$ has 3 colors left,$v_{6}^{\prime}$ such that $v_{6}^{\prime\prime\prime}$ has 3 colors left,and $v_{3}$ such that $v_{3}^{\prime}$ has 3 colors left. Then, we color $v_{7}$ such that $v_{7}^{\prime}$ has 3 colors left. We finish by coloring $v_{4}^{\prime}$ ,v5,v4,v2,v,v′,v′′,v1,v1,0,6, v′,$v_{6}^{\prime\prime}$ , and $v_{6}^{\prime\prime\prime}$ in this order.



Proof of Figure $\it{24}i v$ .  If $v_{7}^{\prime}$ sees $v_{3}^{\prime}$ , then they must be at distance exactly 2 since G has girth 8. Say $v_{8}$ is their common neighbor, then $v_{1}^{\prime}$ , v1, v0, v7,$v_{7}^{\prime}$ , v8, and $v_{3}^{\prime}$ form the reducible configuration from Figure 8i. Similarly,the same holds when $v_{7}^{\prime}$ sees $v_{2}^{\prime\prime}$ or $v_{2}^{\prime\prime\prime}$ 



If $v_{1}^{\prime}$ sees $v_{5}^{\prime}$ ,then they must be at distance exactly 2 since G has girth 8. Say $v_{8}$ is their common neighbor,then $v_{5}^{\prime}$ , v8, v1, v1, v0, v7, and $v_{7}^{\prime}$ form the reducible configuration from Figure 8i. Similarly, the same holds when $v_{1}^{\prime}$ sees $v_{6}^{\prime\prime}$ or $v_{6}^{\prime\prime\prime}$ 



If $v_{3}^{\prime}$ sees $v_{6}^{\prime\prime\prime}$ ,thenthemutbdaceexactliceGhasrth8.ay $v_{8}$ is their common neighbor,then $v_{6}^{\prime\prime\prime}$ , v8,$v_{3}^{\prime}$ , v3, v4, v5, v′, v6, v7,$v_{7}^{\prime}$ , v0,$v_{6}^{\prime}$ ,and $v_{6}^{\prime\prime}$ form the reducible configuration from Figure 7v.Similarly, the same holds when $v_{3}^{\prime}$ sees $v_{6}^{\prime\prime}$ , or when $v_{5}^{\prime}$ sees $v_{2}^{\prime\prime}$ or $v_{2}^{\prime\prime\prime}$ 



If $v_{2}^{\prime\prime}=v_{6}^{\prime\prime}$ ,then v′, v2, v2, v1, v′c, v0, v7, v′7, v6, vc, and $v_{6}^{\prime\prime\prime}$ form the reducible configuration from Figure 7vi.Similarly, the same holds when $v_{2}^{\prime\prime}=v_{6}^{\prime\prime\prime}$ ,or when $v_{2}^{\prime\prime\prime}=v_{6}^{\prime\prime}$ or $v_{6}^{\prime\prime\prime}$ 



Now,if $v_{2}^{\prime\prime}$ sees $v_{6}^{\prime\prime}$ , then they must be at distance exactly 2 since G has no $2^{+}{-p a t h}$ by Lemma 6. The same holds when $v_{2}^{\prime\prime}$ sees $v_{6}^{\prime\prime\prime}$ , or when $v_{2}^{\prime\prime\prime}$ sees $v_{6}^{\prime\prime}$ or $v_{6}^{\prime\prime\prime}$ .So, there is a vertex among $v_{2}^{\prime\prime}$ and $v_{2}^{\prime\prime\prime}$ that does not see $v_{6}^{\prime\prime}$ (cid:)nor $v_{6}^{\prime\prime\prime}$ ,say $v_{2}^{\prime\prime}$ . The same holds for $v_{6}^{\prime\prime}$ and $v_{6}^{\prime\prime\prime}$ , so say $v_{6}^{\prime\prime}$ does not see $v_{2}^{\prime\prime}$ nor $v_{2}^{\prime\prime\prime}$ . Observe that $|L(v_{6}^{\prime\prime})|=|L(v_{2}^{\prime\prime})|=3$ so we can color $v_{6}^{\prime}$ differently from $L(v_{6}^{\prime\prime})$ , and $v_{2}^{\prime}$ diff erently from $L(v_{2}^{\prime\prime})$ 1. By the pigeonhole principle, we can color $v_{1}$ and $v_{7}^{\prime}$ with the samecolor since wehave sixcolorsintotal.Wefinishbycoloring v3, v4,v5, v, v′5, v2,$v_{1}^{\prime}$ , v6, v7, v0, v′′, v′, v′, and $v_{2}^{\prime\prime}$ in this order.()

Proof of Figure $\it{24v}$ . If $v_{3}^{\prime}$ sees $v_{6}^{\prime\prime}$ , then they must be at distance exactly 2 since G has girth 8. Say $v_{8}$ is their common neighbor, then $v_{6}^{\prime\prime}$ , v8, v3, v3, v4, v5, v6, and $v_{6}^{\prime}$ form the reducible configuration from Figure 7i. By symmetry the same holds when $v_{3}^{\prime}$ sees $v_{6}^{\prime\prime\prime}$ . Thus, we have $G[S]^{2}=G^{2}[S]$ . Color vertex $v_{6}^{\prime}$ with $x\notin L(v_{6}^{\prime\prime})$ ,and afterwards color v5 with $y\notin L(v_{5}^{\prime})$ . We finish bycoloring the remainingvertiesin thefollowing order:$v_{7}$ ,$v_{1}$ ,v2, v0, v6,$v_{6}^{\prime\prime\prime}$ , vci: ,$v_{3}^{\prime}$ , v4, and $v_{5}^{\prime}$ .



Proof of Figure 24vi. Note that $G[S]^{2}=G^{2}[S]$ . Color $v_{4}$ with $a\notin L(v_{4}^{\prime})$ ,then color v2 and v1 greedily. Color v0, v7,$v_{7}^{\prime}$ , v6 ,$v_{6}^{\prime}$ , v5 by Figure 1vi and finish by coloring $v_{3}$ and $v_{4}^{\prime}$ in this order.()

Proof of Figure $\it{24}v i i$ . Note that $G[S]^{2}=G^{2}[S]$ . Here, we redefine $S=\{v_{4},v_{5},v_{5}^{\prime}\}$ . Consider φ a coloring of $G-S$ . We uncolor v0, v1, v2, v, v3, v6, v7, v7. By Figure 2, we must have $L(v_{5}^{\prime})=\{a,b,c\},\thinspace L(v_{4})=\{a,b,c,d,e\}$ 1$\phi(v_{6})=c,\phi(v_{3})=d$ and $\phi(v_{2})=e$ , as otherwise φ would be extendable to G. Note that $L(v_{3})\neq L(v_{2}')$ or we could have switched their colors in φ and d would be an available color for $v_{4}$ and we could extend φ to G.Now, we color $v_{2}$ and $v_{6}$ with colors not in $\{d,e\}$ . Then, we color $v_{7}^{\prime}$ , v7, v0, v1 by Figure li. Color $v_{2}^{\prime}$ and v3greedily, which is possible since $L(v_{2}^{\prime})\neq L(v_{3})$ . Finally, since at least d or e is available for $v_{4}$ and $d,e\notin L(v_{5}^{\prime})$ 7by Figure 2, we can color v4, v5, v5.



Proof of Figure 24vii. Note that $G[S]^{2}=G^{2}[S]$ . Observe that it is always possible to color $v_{1}$ ,$v_{2}$ and v7such that afterwards $v_{0}$ has at least two available colors. Indeed, either $v_{2}$ and $v_{7}$ can be colored with the same color, or $|L(v_{2})\cup L(v_{7})|\geq5$ 1.



Then color vertices v6, v6, v5, v5, v4, v′, v3, v3 by Figure lix andfinish by coloring v0.

Proof of Figure $\mathit{24}i x$ . If $v_{4}^{\prime\prime}$ sees $v_{7}^{\prime}$ by sharing a common neighbor, say $v_{8}$ , then vertices $v_{0},v_{7},v_{7}^{\prime},v_{8},v_{4}^{\prime\prime},v_{4}^{\prime}$ ,$v_{4}^{\prime\prime\prime}$ form the reducible configuration of Figure 8i. The case when $v_{4}^{\prime\prime\prime}$ sees $v_{7}^{\prime}$ is symmetric.

Therefore, we can suppose that $G[S]^{2}=G^{2}[S]$ Wecolor $v_{4}^{\prime}$ with a color $x\notin L(v_{4}^{\prime\prime})$ and v7 with a color $y\in L(v_{7}^{\prime})$ . Now color v3, v4, v5, v5, v6 by Figure liv. Finish by coloring $v_{4}^{\prime\prime\prime},v_{4}^{\prime\prime},v_{1},v_{2},v_{0},v_{7}^{\prime}$ in this order. ()

Proof of Figure 24x. If $v_{5}^{\prime\prime}$ sees $v_{1}$ by sharing a common neighbor, say $v_{8}$ , then vertices $v_{5}^{\prime\prime\prime},v_{5}^{\prime},v_{5}^{\prime\prime},v_{8},v_{1},v_{2}$ ,vo form the reducible configuration of Figure 6iv. The case when $v_{5}^{\prime\prime\prime}$ sees $v_{1}$ is symmetric.

Therefore, know that $G[S]^{2}=G^{2}[S]$ . We prove first the following observations.

$L(v_{3})=\{a,b,c\}$ and $L(v_{7})=\{d,e,f\}$ ·. Suppose to the contrary that we can color $v_{3}$ and v7 with the same color. Then color v0 with x such that $|L(v_{1})\setminus\{x\}|\geq2$ . Color vertices $v_{4}^{\prime}$ , v4, v5, v6, v6, v5, v′, v′by Figure 1x and finish by coloring v2, v1 in this order.



• Observe that vertices v3 and v7 are symmetric and thus by pigeonhole principle w.l.o.g. we have $\{a,b\}\subset$ $L(v_{1})$ 1.



$L(v_{1})=L(v_{3})=\{a,b,c\}$ . If not, that is c  L(v1), then color $v_{3}$ with c and v7 with $x\notin L(v_1)$ . Color vertices v′, v4, v5, v6, v6, v5, v′, v′′by Figure1x andfinishby coloring v0, v2, v1 in this order.

$\{a,b,c\}\subset L(v_{0})$ 1. Otherwise, color $v_{1}$ with x ∈ L(v0). Then color v3, v4, v′4, v5, v5, v′, vH′, v6, v6, v7 by Figure lxvi. Finish by coloring v2, v0 in this order.



By the last item, w.l.o.g. we can assume that $|L(v_{0})\setminus\{d,e\}|\geq4$ . Thus we restrict $L(v_{7})$ to $\{d,e\}$ . Then color v3, v4, v4, v5, v5, v′, v′, v6,$v_{6}^{\prime}$ , v7 by Figure 1xvi. Finish by coloring v1,$v_{2}$ , v0 in this order.(□)

Proof of Figure 24xi. If $v_{1}^{\prime}$ sees $v_{5}^{\prime}$ , then the are at distance exactly 2 and share a common neighbor, say v.Then vertices v0, v1, v′, v8, v, v5, v6, v7 correspond to the reducible configuration of Figure 7i. The case when $v_{7}^{\prime}$ sees ($v_{3}^{\prime}$ is symmetric.



Therefore, we can assume that $G[S]^{2}=G^{2}[S]$ . Color $v_{1}$ with $x\notin L(v_{1}^{\prime})$ and $v_{5}$ with $y\notin L(v_{5}^{\prime})$ . Then color vertices $v_{4}^{\prime}$ , v4, v3, v, v2 by Figureliv. Finishby coloringv6,v5,v7, vτ,v0,v1inthis order.()

Proof of Figure 2xii. If $v_{2}^{\prime}$ sees $v_{6}^{\prime}$ ,then they must be at distance exactly 2 since G has girth 8. Say $v_{8}$ is their common neighbor, then $v_{6}^{\prime}$ , v8, v2, v2, v3, v′, v4, v′, v5,$v_{5}^{\prime}$ and $v_{6}$ form the reducible configuration from Figure 7ii. The same holds when $v_{3}^{\prime}$ sees $v_{7}^{\prime}$ 



Now,$G[S]^{2}=G^{2}[S]$ . We restrict $L(v_{3})$ to $L(v_{3})\setminus L(v_{4}^{\prime})$ . We color v0, v1, v2,$v_{2}^{\prime}$ , v3 by Figure 1v, then we color $v_{3}^{\prime}$ . After that, we color $v_{4}$ ,v5,v,,,,′burvianihbloing $v_{4}^{\prime}$ .()

Proof of Figure 24xiii. If $v_{1}^{\prime}$ sees $v_{5}^{\prime}$ ,then they must be at distance exactly 2 since G has girth 8. Say v8 is their common neighbor, then v2, v1, v′, v8, v′, v5, v4, v3 form the reducible configuration from Figure 7i.

If $v_{1}^{\prime}$ sees $v_{6}^{\prime\prime}$ ,then they must be at distance exactly 2 since G has girth 8 and say $v_{8}$ is their common neighbor. Then vo, v1, v′c, v8,$v_{6}^{\prime\prime}$ , v6, v6, v7 form the reducible configuration from Figure 7i.

So we have $G[S]^{2}=G^{2}[S]$ . Take a coloring φ where $v_{3}$ and $v_{4}$ are colored greedily, then $v_{6}^{\prime\prime},v_{6}^{\prime},v_{6}^{\prime\prime\prime},v_{6},v_{7}$ v5,$v_{5}^{\prime}$ are colored by Figure 1vii. Then the remaining non-colored vertices are v, v1,$v_{1}^{\prime}$ 28and $v_{2}$ . By Figure 3we conclude that initially $L(v_{1}^{\prime})=\{a,b,c\}$ ,$L(v_{0})=\{a,b,c,\phi(v_{6}),\phi(v_{7})\}$ $L(v_{1})=\{a,b,c,\phi(v_{3}),\phi(v_{7})\}$ ·and $L(v_{2})=\{a,b,c,\phi(v_{3}),\phi(v_{4})\}$ .Without loss of generality $\phi(v_{3})=d$ and φ(vτ) = e. Now observe that the color of $v_{3}$ was chosen arbitrarily, thus there exists a similar coloring φ′ where $\phi^{\prime}(v_{3})\neq d$ . Moreover, using again Figure 3,$\phi^{\prime}(v_{3})=e$ :.Thus we deduce that $L(v_{0})=L(v_{1})=L(v_{2})=\{a,b,c,d,e\}$ and $L(v_{4})\supset\{d,e\}\subset L(v_{3})$ 1.

With all the remarks of the previous paragraphs, we give a coloring of the configuration: restrict $L(v_{6})$ to $L(v_{6})\setminus\{d,e\}$ and restrict $L(v_{5})$ to $L(v_{5})\setminus\{d,e\}$ . Thencolorv′, v, ′,v7,vbyFigure1viiand color $v_{5}^{\prime}$ , v4,$v_{3}$ :in this order. Recall that $v_{6}$ was colored $x\notin\{d,e\}$ . Thus the list of remaining available colors for $v_{0}$ is not $\{a,b,c\}=L(v_{1}^{\prime})$ and hence by Figure 3 we are done.(□)

Proof of Figure 24xiv. If $v_{4}^{\prime\prime}$ sees $v_{1}^{\prime},$ ,then they must be at distance exactly 2 since G has girth 8. Say v8 is their common neighbor, then v2, v1, v1, v8, v′, v′, v4, v3 form the reducible configuration from Figure 7i.

So we have $G[S]^{2}=G^{2}[S]$ . We redefine $S=\{v_{0},v_{1},v_{1}^{\prime},v_{2}\}$ and take a coloring φ of $G-S$ . By Figure 3 we know that $L(v_{1}^{\prime})=L(v_{1})=L(v_{0})=L(v_{2})=\{a,b,c\}$ and the colors of $v_{6}^{\prime}$ and v7 cannot be interchanged. Having that said, we uncolor vertices v3, v4, v4, v′, v′, v5, v6,$v_{6}^{\prime}$ and $v_{7}$ and the number of available colors for each vertex correspond to the numbers depicted on Figure 24xiv. We know now that $L(v_{0})=\{a,b,c,\phi(v_{6}),\phi(v_{7})\}$ and furthermore $L(v_{6}^{\prime})\neq L(v_{7})$ 



We color c $v_{6}$ with $x\notin\{{p}h i(v_{6}),\phi(v_{7})\}$ ·and v′, v′4, v′, v4, v3, v5 by Figure 1v. Then we color $v_{6}^{\prime}$ and v7 since $L(v_{6}^{\prime})\neq L(v_{7})$ . Now observe that $L(v_{0})\neq\{a,b,c\}=L(v_{1}^{\prime})$ and thus by Figure 3 we are done.()

Proof of Figure 24xu.Suppose $v_{5}^{\prime\prime}$ sees $v_{1}^{\prime}$ . By Lemma 6 they are at distance exactly two and therefore $|L(v_{5}^{\prime\prime})|=|L(v_{1}^{\prime})|=4$ . By pigeonhole principle we color vertices $v_{0}$ and $v_{4}$ with the same color x and show the following:

$x\notin L(v_{6}^{\prime})$ . If not then we color $v_{6}^{\prime}$ with x as well and finish by coloring $v_{3},\:v_{7},\:v_{5},\:v_{6},\:v_{5}^{\prime},\:v_{5}^{\prime\prime\prime},\:v_{5}^{\prime\prime},\:v_{1}^{\prime},\:v_{1}$ .'$v_{2}$ in order.



$x\in L(v_{6})$ . If not then we color $v_{6}^{\prime}$ arbitrarilyandinishbyclringv3,7,v5,6,v,v′,v′,v1,v1, v2in order.



$x\in L(v_{3})$ . If not then we color $v_{6}^{\prime}$ arbitrarily and finish by coloring $v_{7},v_{6},v_{5},v_{3},v_{5}^{\prime},v_{5}^{\prime\prime\prime},v_{5}^{\prime\prime},v_{1}^{\prime},v_{1},v_{2}$ in order.



We recolor the whole configuration as follows. Color $v_{3}$ and v6 with x, then color $v_{4}$ . Color v5 such that vertex $v_{7}$ has at least two available colors left. Color $v_{5}^{\prime},\;v_{5}^{\prime\prime\prime},\;v_{5}^{\prime\prime},\;v_{1}^{\prime}$ in this order.  Color $v_{7}$ , v0, v1,$v_{2}$ by Figure 1i.



The case when $v_{5}^{\prime\prime\prime}$ sees $v_{1}^{\prime}$ is symmetric.

So we have $G[S]^{2}=G^{2}[S]$ .Redefine $S=\{v_{0},v_{1},v_{1}^{\prime},v_{2}\}$ Take a coloring φ of $G-S$ . If vertices of S are colorable, then we are done. Hence by using Figure 3 we uncolor vertices v3, v4, v5, v5, v′, v′′, v6, v6, v7 and conclude that after uncoloring $L(v_{1}^{\prime})=\{a,b,c\}$ ·, L(v0) = {a, b, c, φ(v6), φ(v7)},$L(v_{1})=\{a,b,c,\phi(v_{3}),\phi(v_{7})\}$ and $L(v_{2})=\{a,b,c,\phi(v_{3}),\phi(v_{4})\}$ . Observe that $L(v_{6}^{\prime})\neq L(v_{7})$ as their color could be permuted and φ could be extended to S.



Without loss of generality $\phi(v_{6})=d$ and $\phi(v_{7})=e$ . Now one could restrict $L(v_{6})$ to $L(v_{6})\setminus\{d\}$ ,and give another coloring φ′  of $G-S$ 'where first vertices v′, v5, v′′, v5, v6, v3, v4 are colored using Figure1viii and then since $L(v_{6}^{\prime})\neq L(v_{7})$ ), vertices $v_{6}^{\prime}$ and v7 are colored greedily. Note that since $\phi^{\prime}(v_{6})\neq d$ , using again Figure 3, we necessarily have $\phi^{\prime}(v_{6})=e$ . Thus we deduce $L(v_{0})=L(v_{1})=L(v_{2})=\{a,b,c,d,e\}$ and $L(v_{4})\supset\{d,e\}\subset L(v_{3})$ 

With all the remarks of the previous paragraphs, we give a coloring of the configuration: restrict $L(v_{6})$ to $L(v_{6})=\{x,y\}\cap\{d,e\}=\emptyset$ . Since $|L(v_{5})|=5$ , we color v5 with $z\notin\{x,y,d,e\}$ . Then we color $v_{5}^{\prime\prime},v_{5}^{\prime\prime\prime},v_{5}^{\prime}$ , v4, v3in this order. Now recall that initially $L(v_{6}^{\prime})\neq L(v_{7})$ and that (c $v_{5}$ and $v_{4}$ were colored with colors other than x and y. Therefore we color vertices v6,$v_{6}^{\prime},$ ,v7 in this order. Recall that v6 was colored say $x\notin\{d,e\}$ . Thus the list of remaining available colors for $v_{0}$ is not $\{a,b,c\}=L(v_{1}^{\prime})$ and hence by Figure 3 we are done.(□)

Proof of Figure 24xvi. Restrict $L(v_{3})$ to $L(v_{3})\setminus L(v_{3}^{\prime\prime})$ . Then color vertices v0, v1, v2,$v_{2}^{\prime}$ , v3 by Figure 1v.Color vertices $v_{4}^{\prime}$ , v4, v5, v, v6,v6,v7, vτbyFigure1ix. Finishby coloring $v_{3}^{\prime},v_{3}^{\prime\prime\prime},v_{3}^{\prime\prime}$ in this order. Note that this coloring procedure works even when $v_{3}^{\prime\prime}(\mathrm{r e s p.}v_{3}^{\prime\prime\prime})$ sees $v_{6}^{\prime}$ or $v_{7}^{\prime}$ and when $v_{2}^{\prime}$ sees $v_{6}^{\prime}$ ()

Proof of Figure 24xvii. If $v_{1}^{\prime}$ sees $v_{5}^{\prime}$ , then they must be at distance exactly 2 since G has girth 8. Say v8 is their common neighbor, then $v_{5}^{\prime}$ , v8, v′c, v1, v0, v7, v′7, v6,$v_{6}^{\prime}$ , v5 form the reducible configuration from Figure 7i.Symmetrically, the same holds when $v_{3}^{\prime}$ sees $v_{7}^{\prime}$ 



If $v_{2}^{\prime}$ sees $v_{6}^{\prime}$ , then they must be at distance exactly 2 since G has girth 8.Say $v_{8}$ is their common neighbor,then v6, v8, v2, v2, v3, v3, v4, v′4, v′, v′′, v5,$v_{5}^{\prime}$ , v6 form the reducible configuration from Figure 24x.

Color v7 with a color that is not in $L(v_{7}^{\prime})$ Iand color v6 such that $v_{6}^{\prime}$ has at least two colors left. Color vo greedily. Color $v_{4}^{\prime}$ such that $v_{4}^{\prime\prime}$ has at least three colors left. Now,$2=|L(v_5')|\leq|L(v_5)|\leq3$ . If there exists $x\in L(v_{5}^{\prime})\setminus L(v_{5})$ ,then we can color $v_{5}^{\prime}$ with x, then color v5, v4, v3, v3, v2, v2, v1, v′ by Figure 1ix. We can finish by coloring $v_{4}^{\prime\prime\prime},v_{4}^{\prime\prime},v_{6}^{\prime},v_{7}^{\prime}$ in this order. As a result,$L(v_{5}^{\prime})\subseteq L(v_{5})$ 1, in which case, we restrict $L(v_{4})$ to 

$L(v_{4})\setminus L(v_{5}^{\prime})$ andcolorv4,v3, v3, v2, v, v1, v′ by Figure1viii.Finally, wefinishbycoloring v5, v5, v′, v4, v6,$v_{7}^{\prime}$ in this order. Note that this coloring procedure works even when vo sees $v_{4}^{\prime\prime}$ or $v_{4}^{\prime\prime\prime}$ ()

Proof of Figure 24xvii.  If $v_{3}^{\prime}$ sees $v_{7}^{\prime}$ ,then they must be at distance exactly 2 since G has girth 8. Say $v_{8}$ is their common neighbor, then v0, v7, v′, v8, v3, v2, v1 form the reducible configuration from Figure 7i.

Restrict $L(v_{0})$ to $L(v_{0})\setminus L(v_{7}^{\prime})$ . Colorv4,v3,v,v2,v,v1,v0byFigure1vii.Color $v_{6}^{\prime\prime}$ , vci,$v_{6}^{\prime\prime\prime}$ , v6, v7, v5,$v_{5}^{\prime}$ by Figure 1viii and finish by coloring $v_{7}^{\prime}$ . Note that this coloring procedure works even when $v_{2}^{\prime}$ (resp. vc))sees $v_{6}^{\prime\prime}$ or $v_{6}^{\prime\prime\prime}$ ()

Proof of Figure 2xviii. If $v_{3}^{\prime}$ sees $v_{7}^{\prime}$ ,then they must be at distance exactly 2 since G has girth 8. Say $v_{8}$ is their common neighbor, then vo, v7,$v_{7}^{\prime}$ , v8,$v_{3}^{\prime}$ , v3, v2, v1 form the reducible configuration from Figure 7.

Restrict $L(v_{0})$ to $L(v_{0})\setminus L(v_{7}^{\prime})$ . Color v4, v3, v3, v2, v2, v1, v0by Figure1vii. Color v′, v6, v′′,v6, v7, v5,$v_{5}^{\prime}$ by Figure lviii and finish by coloring $v_{7}^{\prime}$ . Note that this coloring procedure works even when $v_{2}^{\prime}$ (resp.$v_{3}^{\prime})$ ()sees $v_{6}^{\prime\prime}$ or $v_{6}^{\prime\prime\prime}$ at distance 2 since there are no 2-paths due to Lemma 6 (resp. since G has girth at least 8). ()

Proof of Figure $\it{24x i x}$ If $v_{2}^{\prime\prime}$ sees $v_{7}^{\prime}$ ,then they must be at distance exactly 2 since G has girth 8. Say v8is their common neighbor,then v0, v7, v′, v8, v′, v2, v2, v1 form the reducible configuration from Figure 7i.Symmetrically, the same holds when $v_{2}^{\prime\prime\prime}$ sees $v_{7}^{\prime}$ 



If $v_{2}^{\prime\prime}$ sees $v_{5}^{\prime}$ ,then they must beatdistanceexactly2sinceGhasgirth8.ay $v_{8}$ is their common neighbor,then $v_{5}^{\prime}$ , v8, v′, v2, v2, v3, v, v4, v4, v5 form the reducible configurationfrom Figure 7ii. Symmetrically, the same holds when $v_{2}^{\prime\prime\prime}$ sees $v_{5}^{\prime}$ ：

Between $v_{2}^{\prime\prime}$ and $v_{2}^{\prime\prime\prime}$ , there always exists one vertex that does not see v6, say $v_{2}^{\prime\prime}$ . Color $v_{2}^{\prime}$ with a color that is not in $L(v_{2}^{\prime\prime})$ . By pigeonhole principle, since we have 6 colors, color v2 and v6 with the same color. Color v1greedily. Color v3, v3, v4, v4, v5,$v_{5}^{\prime}$ by Figure lvi. Finish by coloring $v_{7},v_{7}^{\prime},v_{0},v_{6}^{\prime\prime\prime},v_{6}^{\prime\prime}$ in this order. Note that this coloring procedure works even when $v_{3}^{\prime}$ sees $v_{7}^{\prime}$ ()

Proof of Figure 24rx. Between $v_{3}^{\prime\prime}$ and $v_{3}^{\prime\prime\prime}$ ,there always exists one vertex that does not see $v_{7}^{\prime}$ , say $v_{3}^{\prime\prime}$ .

If $L(v_{1})=L(v_{2}^{\prime})$ 1, then color v2 with $x\notin L(v_{2}^{\prime})$ 1. Restrict $L(v_{3})$ to $L(v_{3})\setminus L(v_{3}^{\prime\prime})$ 1. Color $v_{3}$ , v4,$v_{4}^{\prime}$ , v5,$v_{5}^{\prime}$ , v6by Figure 1vii. Color v′3,$v_{3}^{\prime\prime\prime}$ , v′ in this order. Then, color $v_{7}^{\prime}$ , v7, v0, v1 by Figure li and finish by coloring $v_{2}^{\prime}$ .If $L(v_{1})\neq L(v_{2}')$ ,then, by pigeonhole principle, color v2 and $v_{6}$ with the same color. Restrict $L(v_{3})$ to $L(v_{3})\setminus L(v_{3}^{\prime\prime})$ 1. Color v5, v5, v4, v′4, v3 by Figure 1v. Color $v_{3}^{\prime},v_{3}^{\prime\prime\prime},v_{3}^{\prime\prime}$ in this order. Then, color $v_{1}$ and $v_{2}$ , which is possible since $L(v_{1})\neq L(v_{2}^{\prime})$ . Finish by coloring v7 ,$v_{7}^{\prime}$ and $v_{0}$ in this order.

Note that this coloring procedure works even when $v_{3}^{\prime\prime\prime}$ sees $v_{7}^{\prime}$ (at distance 2 since there are no 2-paths by Lemma 6).



Proof of Figure 24xxi. Between $v_{7}^{\prime\prime}$ and $v_{7}^{\prime\prime\prime}$ , there always exists on vertex that does not see $v_{3}^{\prime}$ , say $v_{7}^{\prime\prime}$ . Color $v_{7}^{\prime}$ with a color not in $v_{7}^{\prime\prime}$ . Color $v_{2}$ with a color such that $v_{3}^{\prime}$ still retains three available colors. Color $v_{0}$ such that $v_{6}$ still retain two available colors. Color $v_{1}$ and $v_{2}^{\prime}$ greedily. Color v3, v4, v′, v5, v′, v6, v7 by Figure 1viii.Finish by coloring $v_{3}^{\prime}$ ,$v_{7}^{\prime\prime\prime}$ and $v_{7}^{\prime\prime}$ in this order. Note that this coloring procedure works even when $v_{7}^{\prime\prime}$ (resp.$v_{7}^{\prime\prime\prime})$ sees $v_{2}^{\prime}$ or $v_{4}^{\prime}$ ()

Proof of Figure 24xxii. Between $v_{4}^{\prime\prime}$ and $v_{4}^{\prime\prime\prime}$ , there always exists one vertex that does not see $v_{7}^{\prime}$ ,say $v_{4}^{\prime\prime}$ . Color $v_{4}^{\prime}$ with a color $x\notin L(v_{4}^{\prime\prime})$ . Color $v_{7}$ such that $v_{7}^{\prime}$ has at least three colors left. Color $v_{6}$ , v5,$v_{5}^{\prime}$ in this order.Color v1, v2, v2, v3, v3, v4 by Figure 1vii. Finish by coloring $v_{4}^{\prime\prime\prime}$ , v(′ci:d:,$v_{0}$ and $v_{7}^{\prime}$ in this order. Note that this coloring procedure works even when $v_{4}^{\prime\prime\prime}$ sees $v_{7}^{\prime}$ (at distance 2 since G has girth at least 8).()

Proof of Figure 24xxiii. Restrict $L(v_{3})$ to $L(v_{3})\setminus L(v_{3}^{\prime\prime})$ . Color $v_{2}$ such that $v_{2}^{\prime}$ has at least three colors left.Color $v_{3}$ then v1 greedily. Color $v_{4}^{\prime}$ , v4, v5, v′, v6, v6, v7, v0 by Figure lix. Finish by coloring $v_{2}^{\prime}$ , v,,$v_{3}^{\prime\prime\prime}$ and $v_{3}^{\prime\prime}$ in this order. Note that this coloring procedure works even when $v_{3}^{\prime\prime}$ (resp. v′′) sees $v_{6}^{\prime}$ or $v_{7}$ , and when $v_{2}^{\prime}$ sees $v_{6}^{\prime}$ ()

Proof of Figure 24xxiv. Note that there always exists $x\in L(v_{4}^{\prime\prime})\cap L(v_{4}^{\prime})$ 1. We start by showing the following observations:

$x\in L(v_3)=L(v_5)$ . Now suppose w.l.o.g. that x  L(v3) or $L(v_{3})\neq L(v_{5})$ 1. Color $v_{4}^{\prime}$ with x.Colorv5such that $v_{3}$ has at least four colors left. Color $v_{6}^{\prime},v_{7},v_{6},v_{5}^{\prime}$ in this order. Color $v_{4}$ , v3, v3, v2, v2, v1, v0by Figure 1viii. Finish by coloring $v_{4}^{\prime\prime\prime}$ and $v_{4}^{\prime\prime}$ in this order.



· x  L(v2). Suppose that $x\in L(v_{2})$ . We color $v_{4}^{\prime}$ and $v_{2}$ with x. Color $v_{1}$ and $v_{2}^{\prime}$ ,

– If we can color $v_{3}^{\prime}$ such that $v_{3}$ has atleasttwocolorsleft,then wecancolorv3,v4,v5, v′, v6,$v_{6}^{\prime}$ ,v7, vo by Figure lix, and finish by coloring $v_{4}^{\prime\prime\prime}$ and $v_{4}^{\prime\prime}$ in this order.



– Otherwise, we must have $|L(v_{3}^{\prime})|=|L(v_{3})|=2$ , in which case, we restrict $L(v_{4})$ to $L(v_{4})\setminus L(v_{3})$ Now, we can color v4, v5, v5, v6,$v_{6}^{\prime}$ , v7, v0 by Figure 1viii, and finish by coloring v3,$v_{3}^{\prime},v_{4}^{\prime\prime\prime}$ and $v_{4}^{\prime\prime}$ in this order.



With the observations above, we color $v_{4}$ with x (since $L(v_{4})$ contains all available colors). Color $v_{5}^{\prime}$ , v5, v6, vci,,v7 by Figure 1v. Color v0, v1, v2,$v_{2}^{\prime}$ , v3, v3 by Figure 1vi. Finish by coloring v4,$v_{4}^{\prime\prime\prime}$ and $v_{4}^{\prime\prime}$ in this order.Note that in all of the above-mentioned coloring procedure, there is no problem even when $v_{2}^{\prime}$ sees $v_{6}^{\prime}$ ：

Proof of Figure 24xxu. Between $v_{5}^{\prime\prime}$ and $v_{5}^{\prime\prime\prime}$ (resp.$v_{6}^{\prime\prime}$ and $v_{6}^{\prime\prime\prime})$ , there always exists one vertex that does not see v1 (resp. v2), say $v_{5}^{\prime\prime}$ (resp.$v_{6}^{\prime\prime})$ .Restrict $L(v_{5})$ to $L(v_{5})\setminus L(v_{5}^{\prime\prime})$ . Color $v_{6}^{\prime}$ with a color not in $L(v_{6}^{\prime\prime})$ . Color v7with a color not in $L(v_{7}^{\prime})$ . Finish bycoloringv1, v2,v5,v3, v′, v4, 6,v0, v′, v′, v′,v5, v′H, v′inthisorder. ()

Proof of Figure 24xxvi. If $v_{7}^{\prime\prime}$ sees $v_{2}^{\prime}$ , then they must be at distance exactly 2 since G has girth 8. Say v8 is their common neighbor, then v′′, v′τ, v′, v8, v2, v2, v3 form the reducible configuration from Figure 8i.Symmetrically, the same holds when $v_{7}^{\prime\prime\prime}$ sees $v_{2}^{\prime}$ 



So, we have $G[S]^{2}=G^{2}[S]$ . Here, we redefine $S=\{v_{0},v_{7},v_{7}^{\prime},v_{7}^{\prime\prime},v_{7}^{\prime\prime\prime}\}$ · and consider φ a coloring of $G-S$ Note that the lists of available colors of vertices of S correspond to Figure 4 or φ would be extendable to G. We uncolorv1,v2, v2, v3, v4, v5, v′, v6. By Figure 4, we must have $L(v_{7}^{\prime\prime})=L(v_{7}^{\prime\prime\prime})=\{a,b,c\},L(v_{7}^{\prime})=\{a,b,c,d\}$ $\phi(v_{6})=d,e\in L(v_{7})$ and $\phi(v_{5})=e\mathrm{o r}\phi(v_{1})=e$ . Note that $L(v_{6})\neq L(v_{5}^{\prime})$ , otherwise, it suffices to switch their colors in φ to extend it to G by Figure 4. Restrict $L(v_{5})$ |to $L(v_{5})\setminus\{e\}$ and $L(v_{1})$ to $L(v_{1})\setminus\{e\}$ . Color v1, then $v_{2}^{\prime}$ , v2, v3, v4, v5 by Figure 1ii. Color $v_{5}^{\prime}$ and v6 greedily (which is possible since $L(v_{6})\neq L(v_{5}))$ 1. Now, observe that v6 must still be colored d or by Figure 4, we can extend this coloring. However, we know that v1 and v5are not colored e, thus e is still an available color for $v_{7}$ . By Figure 4, S is colorable.()

Proof of Figure 24xxvii. If $v_{5}^{\prime\prime}$ sees $v_{2}^{\prime}$ , then they must be at distance exactly 2 since G has girth 8. Say $v_{8}$ is their common neighbor, then $v_{5}^{\prime\prime}$ , v8, v2, v2, v2, v2, v3, v4,v5, vformthereducibleconfigurationfrom Figue 7.Symmetrically, the same holds when $v_{5}^{\prime\prime\prime}$ sees $v_{2}^{\prime}$ 



Between $v_{5}^{\prime\prime}$ and $v_{5}^{\prime\prime\prime}$ ,there always exists one vertex that does not see v1, say $v_{5}^{\prime\prime}$ . We restrict $L(v_{5})$ to $L(v_{5})\setminus L(v_{5}^{\prime\prime})$ . There exists a color $x\in L(v_{2})\setminus L(v_{2}^{\prime})$ , we restrict $L(v_{4}){~}{\operatorname{t o}}{~}L(v_{4})\setminus\{x\}$ . We color v4, v5, v6,$v_{6}^{\prime}$ ,v7 by Figure 1v. Then, we color v5, v′,$v_{5}^{\prime\prime}$ in this order. Now, observe that by Figure 4, we can color v0, v1,v2,$v_{2}^{\prime}$ , v3 since x is an available color for $v_{2}$ but not $v_{2}^{\prime}$ . Note that this coloring procedure works even when $v_{5}^{\prime\prime\prime}$ sees v1.()

Proof of Figure 24xxviii. If $v_{6}^{\prime\prime}$ sees $v_{2}^{\prime}$ , then they must be at distance exactly two since there are no 2-path by Lemma 6. We restrict $L(v_{6})$ to $L(v_{6})\setminus L(v_{6}^{\prime\prime\prime})$ , then we color $v_{6}$ , v4,$v_{5}^{\prime}$ , v5, v7, v0,v1,v2,v3, v, v, v′,$v_{6}^{\prime\prime\prime}$ in this order. Symmetrically, the same holds when $v_{6}^{\prime\prime\prime}$ sees $v_{2}^{\prime}$ 



There exists a color $x\in L(v_{2})\setminus L(v_{2}^{\prime})$ ,we restrict $L(v_{4})$ to $L(v_{4})\setminus\{x\}$ . We restrict $L(v_{6})$ to $L(v_{6})\setminus L(v_{6}^{\prime\prime})$ We color $v_{7}$ , v6, v5, v5, v4 by Figure 1v. Then, we color $v_{6}^{\prime},v_{6}^{\prime\prime\prime},v_{6}^{\prime\prime}$ in this order. Now, observe that by Figure 4,we can color vo, v1, v2,$v_{2}^{\prime}$ , v3 since x is an available color for v2 but not $v_{2}^{\prime}$ ()

Proof of Figure 24xxix. Between $v_{7}^{\prime\prime}$ and $v_{7}^{\prime\prime\prime}$ , there always exists one vertex that does not see $v_{3}^{\prime}$ , say $v_{7}^{\prime\prime}$ . Color $v_{7}^{\prime}$ with a color not in $L(v_{7}^{\prime\prime})$ i. Color v5 with a color not in $L(v_{5}^{\prime})$ . Color $v_{6}$ greedily. Color v7, v0, v1, v2 by Figure li. Finish by coloring v3,$v_{3}^{\prime},v_{4},v_{5}^{\prime},v_{7}^{\prime\prime\prime},v_{7}^{\prime\prime}$ in this order. Note that this coloring procedure works even when $v_{7}^{\prime\prime\prime}$ sees $v_{3}^{\prime}$ ()

Proof of Figure ${\it24x x x}$ If $v_{5}^{\prime\prime}$ sees $v_{1}$ , then they must be at distance exactly 2 since G has girth 8. Say $v_{8}$ is their common neighbor, then $v_{5}^{\prime\prime}$ , v8, v1, v0,v7, v′, v6,5,v′, v′5′form the reducibleconfigurationfrom Figure 24vi.Symmetrically, the same holds when $v_{5}^{\prime\prime\prime}$ sees v1.



If $v_{5}^{\prime\prime}$ sees $v_{2}^{\prime}$ , then we restrict $L(v_{5}){\mathrm{~t o~}}L(v_{5})\setminus L(v_{5}^{\prime\prime\prime})$ . We color v3 with a color not in $L(v_{5})$ ,. Color v2, v1,v0, v7, v′τ, v6, v5 by Figure 1xi. Finish by coloring $v_{2}^{\prime},v_{4},v_{5}^{\prime},v_{5}^{\prime\prime},v_{5}^{\prime\prime\prime}$ in this order. Symmetrically, the same holds when $v_{5}^{\prime\prime\prime}$ sees $v_{2}^{\prime}$ 



Now, suppose that $G[S]^{2}=G^{2}[S]$ .We redefine $S=\{v_{4},v_{5},v_{5}^{\prime},v_{5}^{\prime\prime},v_{5}^{\prime\prime\prime}\}$ and consider φ a coloring of $G-S$ Note that the lists of available colors of vertices of S correspond to Figure 4 as otherwise φ would be extendable to G. We uncolor v0 v1, v2, v2, v3, v6, v7,$v_{7}^{\prime}$ . By Figure 4, we must have $L(v_{5}^{\prime\prime})\;=\;L(v_{5}^{\prime\prime\prime})\;=\;\{a,b,c\}$ ,$L(v_{5}^{\prime})=\{a,b,c,d\}$ ·and $\phi(v_{6})=d$ . Restrict $L(v_{6})$ to $L(v_{6})\setminus\{d\}$ . Color $v_{7}$ with a color not in $L(v_{1})$ .Colorv6and $v_{7}^{\prime}$ greedily. Observe that $|L(v_{1})\cup L(v_{2})\cup L(v_{2}^{\prime})\cup L(v_{3})|{>}3$ since they were colorable with φ, and also 

note that these vertices do not see v6, v7,$v_{7}^{\prime}$ . Therefore, by Figure 4, we color v0, v1, v2, v, v3. What remains is S and since $v_{6}$ is not colored $d,$ we have $d\in L(v_{5}^{\prime})\cap L(v_{5}^{\prime\prime})$ so S is colorable by Figure 4.

Proof of Figure 24xxxi.If $v_{2}^{\prime\prime}$ sees $v_{6}^{\prime},$ ,then they must be at distance exactly 2, since there are no 2-path (Lemma 6). Restrict $L(v_{2})$ to $L(v_{2})\setminus L(v_{6}^{\prime})$ 1. Color $v_{3}$ with a color not in $v_{3}^{\prime}$ . Color $v_{2}$ and $v_{1}$ greedily. Color v5, v6, v7, v1 by Figure li. Finish by coloring $v_{6}^{\prime}$ , v4, v3, v2, v′, v′′inthis order.

Now, suppose that $G[S]^{2}=G^{2}[S]$ . We redefine $S=\{v_{0},v_{1},v_{2},v_{2}^{\prime},v_{2}^{\prime\prime},v_{2}^{\prime\prime\prime},v_{3},v_{3}^{\prime},v_{4}\}$ ·and consider φ a coloring of $G-S$ . If there exists $x\in L(v_{4})\notin L(v_{3})$ , then color $v_{4}$ with x. Color $v_{2}^{\prime\prime\prime}$ , v, v½, v2, v3, v1, v0 by Figure 1viii.Finish by coloring $v_{3}^{\prime}$ . Thus, we uncolor v5, v6, v7 and conclude that $L(v_{3}^{\prime})=\{a,b,c\}\subset L(v_{4})=\{a,b,c,d,e\}$ $\phi(v_{5})=d$ and $\phi(v_{6})=e$ . Also note that $L(v_{5})\neq L(v_{6}^{\prime})$ or we can simply switch $v_{5}\mathrm{~'s~}$  and ${v_{6}}^{,}\mathrm{{s}}$ colors and d would still be available for $v_{4}$ 



Now, we color $v_{6}$ with a color different from d and e. We color $v_{7}$ greedily. We color $v_{5}$ and $v_{6}^{\prime}$ (which is possible since $L(v_{5})\neq L(v_{6}^{\prime})$ . Note that either d or e must still be available for $v_{4}$ and $d,e\notin L(v_{3}^{\prime})$ so we refer to the above-mentioned coloring.



Proof of Figure 24xxxii. If $v_{3}^{\prime}$ sees $v_{7}^{\prime}$ ,then they must be at distance exactly 2 since G has girth 8. Say $v_{8}$ is their common neighbor, then vo, v7,$v_{7}^{\prime}$ , v8,$v_{3}^{\prime}$ , v3, v2, v1 form the reducible configuration from Figure 7i. If $v_{3}^{\prime}$ sees $v_{6}^{\prime\prime}$ , then they share a common neighbor $v_{8}$ and $v_{6}^{\prime\prime}$ , v8, v3, v3, v4, v5, v6,$v_{6}^{\prime}$ form the reducible configuration from Figure 7i. Symmetrically, the same holds when $v_{3}^{\prime}$ sees $v_{6}^{\prime\prime\prime}$ 



If v2 sees $v_{6}^{\prime\prime}$ , then they must be at distance exactly 2. Note that, in this case,$|L(v_{2})|\geq3$ so we can color $v_{2}$ then $v_{3}$ such that $v_{1}$ retains at least 2 available colors. We color $v_{6}^{\prime}$ with x $L(v_{6}^{\prime\prime})$ 1. Then, we color $v_{3}^{\prime}$ ,$v_{5}$ $v_{4}$ in this order. Afterwards, we color v1, v0, v7,$v_{7}^{\prime}$ and $v_{6}$ by Figure liv. Finish by coloring $v_{6}^{\prime\prime\prime}$ then $v_{6}^{\prime\prime}$ in this order. Symmetrically, the same holds when $v_{2}$ sees $v_{6}^{\prime\prime\prime}$ 



So we have $G[S]^{2}=G^{2}[S]$ . Observe that in the previous case, it suffices to color $v_{2}$ such that $v_{1}$ still retain at least 2 available colors to be able to extend the coloring to G. Thus,$L(v_{2})=L(v_{1})=\{a,b\}$ 

Now, if $a\in L(v_{3}^{\prime})$ 1, then we color $v_{3}^{\prime}$ and $v_{1}$ with a. Restrict $L(v_{6})$ to $L=L(v_{6})\setminus L(v_{6}^{\prime\prime})$ . Color $v_{7}^{\prime}$ with $v\notin L$ Then, we color v0, v7, 6, v5,$v_{4}$ , v3 with Figure liii. and finish by coloring $v_{6}^{\prime},v_{6}^{\prime\prime\prime}$ and $v_{6}^{\prime\prime}$ in this order.

If $a\notin L(v^{\prime}3)$ ,color $v_{2}$ with a. By pigeonhole principle, we color $v_{6}^{\prime}$ and $v_{7}^{\prime}$ with the same color. Then, we color $v_{6}^{\prime\prime}$ and $v_{6}^{\prime\prime\prime}$ greedily. Afterwards, we color $v_{5}$ , v6, v7,vbyFgurli.Wenishbycoloing3,$v_{4}$ ,$v_{3}^{\prime}$ in this order.(□)

