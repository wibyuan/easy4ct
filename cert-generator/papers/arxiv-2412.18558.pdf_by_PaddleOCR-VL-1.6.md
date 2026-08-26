# A NEW WAY TO PROVE CONFIGURATION REDUCIBILITY USING GAUGE THEORY

SCOTT BALDRIDGE AND BEN MCCARTY

Dedicated to Sir Roger Penrose and Louis Kauffman for encouraging us to work on the four color theorem.

ABSTRACT. We show how ideas coming out of gauge theory can be used to prove configurations in the list of “633 unavoidable configurations” are reducible. In this paper, we prove the smallest nontrivial example, the Birkhoff diamond, is reducible using our filtered 3- and 4-color homology. This is a new proof of a 111-year-old result that is a direct consequence of a special  $ (2+1) $-dimensional topological quantum field theory. As part of the proof, we introduce the idea of a state-reducible configuration. Because state-reducibility does not involve Kempe switches, this leads to an independent way to verify the proof of the four color theorem. We conjecture that these gauge theoretic ideas could also lead to a non-computer-based proof of it.

## 1. INTRODUCTION

In the past 10 years there have been four attempts to prove the four color theorem using gauge theory. These techniques were initiated by Kronheimer and Mrowka in their seminal papers on instanton homology of webs [21, 22, 23], which further inspired Khovanov and Robert's combinatorial foam evaluations [20]. A student of the first author, Amit Kumar, has also recently produced a topological field theory with defects approach to the problem [12]. The authors of this paper introduced bigraded and filtered n-color homology in [7], which has its origins in 2-factor homology in a paper by the first author [4]. Each of these four approaches are powerful in their own right and each emerged from studying different aspects of gauge theory.

Until now, the best that these approaches could do was state an equivalence, i.e., “The four color theorem is true if and only if Theorem X is true.” Unfortunately, the “Theorem X” in each theory is potentially as hard to prove as the four color theorem itself. In our case, the theorem is a statement about the non-vanishing of the  $ E_\infty $ page of a spectral sequence (see Theorem C and Theorem F of [7]). The proof starts with an already non-vanishing Khovanov-like homology theory, our bigraded 4-color homology (the  $ E_1 $ page), and then one needs to show that the filtered 4-color homology (the  $ E_\infty $ page) does not vanish for all bridgeless planar graphs.

To embolden a case for a non-computer-based proof, we prove that the smallest of the unavoidable configurations – the Birkhoff diamond – is reducible using our filtered $n$-color homologies. Since the Birkhoff diamond is historically and still-today the unavoidable configuration that “proves the rule,” proving it reducible means that the $E_\infty$ page of our spectral sequence should be powerful enough to prove the remaining unavoidable configurations are also reducible, leading to a new proof of the four color theorem.

This has important consequences to gauge theorists' attempts at proving the four color theorem. Each group has been separately concentrating on their “Theorem X” with the idea to make progress on it outside of the accomplishments of notable mathematicians like Kempe, Heawood, Wernicke, Birkhoff, Franklin, Whitney, Lebesgue, and Heesch – work that led up to Appel and Haken's proof (cf. [33, 32, 34] for history of this problem). Instead, for the purposes of this paper, we stay within this well-established framework. In particular, we build off of the proof by Robertson, Sanders, Seymour, and Thomas that uses 32 discharging rules to build an unavoidable set of 633 configurations [28].

All three current valid proofs of the four color theorem [1, 3, 28, 29] break up into two steps: (1) build a list of unavoidable configurations and (2) show that each one of them cannot show up as a configuration in a minimal counter example. The contribution of this paper, based upon [4] and [7], is a completely new way to prove step (2). Since our method involves new techniques from our homology theories, the method can be used to attack smaller configurations than the Birkhoff diamond and thus possibly reduce the currently smallest unavoidable set of 633 configurations significantly down to human computable (see Conjecture 3). As Wilson explained in [33],

“For a non-computer proof, new ideas are needed, and such ideas have not yet been forthcoming.”

The hope is that the ideas of this paper will accelerate the exploration of the four color problem using all four gauge theory approaches above.

The two main features of our method are (1) a (quantum) state system of orientable and non-orientable, often-higher-genus surfaces that have the graph embedded into each of them (based on [4]), and (2) the notion of state-reducibility within that system (based on [7], see also [8]). The key distinction between our method and the standard method of proving the four color theorem is that our proof never invokes the famous “Kempe switch” to prove reducibility.

Recall the definitions of a Kempe switch and reducibility. First, suppose a planar trivalent graph $\Gamma$ has a certain configuration (a set of connected faces). Let a new graph $\Gamma'$ be constructed by removing this configuration and replacing it with a smaller configuration. Suppose that the new graph can be 4-face colored. The smaller replacement configuration and graph are both called a reducer for $\Gamma$. If the reducer is also trivalent and planar, then it is called Type $C$. If it is a vertex, then it is called Type $D$ (see Figure 1 for examples). If a 4-face coloring of $\Gamma'$ can be extended into the original configuration to get a 4-face coloring of the original graph $\Gamma$, then the coloring is called extendible. Bigons and triangles are well known examples of configurations for which every 4-face coloring is extendible [19].

Sometimes a coloring of  $ \Gamma' $ can only be extended to the outer ring of faces of the configuration in  $ \Gamma $ but fails to be extendible into the configuration (see the ring of colored faces in Figure 1 for an example). Suppose there is such a coloring where the configuration faces are left uncolored. For that coloring, assume there is a maximal connected set of colored faces using only two colors from the coloring and that at least one of these faces is in the outer ring. A Kempe switch interchanges these two colors of this maximal set of faces to get a new coloring [24]. Sometimes, if the Kempe switch is chosen carefully, this new coloring can then be extended to a 4-face coloring of the original graph. A quadrilateral using a

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//ad16781f-fbdc-45b6-ab9c-2f7334a8673b/markdown_2/imgs/img_in_image_box_365_220_888_407.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A01Z%2F-1%2F%2F77c33c6faaf803425220718cc60cff58622e99dd12619cb0f119ddae4a374d9f" alt="Image" width="42%" /></div>


<div style="text-align: center;"><div style="text-align: center;">FIGURE 1. The Birkhoff diamond inside an outer ring of six colored faces together with examples of Type C and Type D reducers for it.</div> </div>


Type D replacement is an example of a configuration that is only extendible after a Kempe switch: colorings that use all 4 colors around the ring are not directly extendible. A reducible configuration is a configuration for which every coloring is extendible, either directly or after a succession of Kempe switches. Note that a reducible configuration cannot appear in a minimal counterexample to the four color theorem.

Bigons, triangles, and quadrilaterals are all considered trivially reducible configurations. Kempe showed, using a simple Euler characteristic argument, that at least one of a bigon, triangle, quadrilateral, or a pentagon face must appear at least once in a planar trivalent graph [19]. This set of four polygons became the first unavoidable set (cf. [33]). Kempe thought he proved that the pentagon was reducible, and thus claimed to have proven the four color theorem, but eleven years later Heawood found a critical mistake in his argument [15]. Early attempts at the four color theorem replaced the nontrivial pentagon face with more configurations, each with more faces, that were still unavoidable [31, 14]. However, these configurations, which include examples like two adjacent pentagons and three pairwise-adjacent pentagons, are impossible to prove reducible using Kempe switches. In 1913, Birkhoff introduced and proved the first nontrivial configuration (see Figure 1) that was reducible using Kempe switches:

### Theorem 1.1 (Birkhoff [11]). The Birkhoff diamond is a reducible configuration.

Since then, proofs of reducibility in all valid proofs of the four color theorem have used Kempe switches. Our idea is to replace the Kempe switch with a state system based upon a topological quantum field theory (cf. Section 9 of [7]) and then show how to extend solutions (the colors) of a discrete “color Dirac operator” on the reducer of the graph to solutions on the original graph. We briefly describe this state system next; it is explained in detail in [7].

Let $\Gamma$ be a trivalent plane graph of a graph $G(V,E)$ with vertices $V$ and edges $E$. This is a CW structure for $S^{2}$ whose 1-skeleton is the graph. Remove a small open disk from each 2-cell of $\Gamma$ to get a ribbon graph (cf. [7] or [13]). This ribbon graph can be thought of as gluing closed ribbons (edges) to parts of boundaries of closed disks (vertices) so that the space is homeomorphic to the original ribbon graph. For a planar graph, this can be done so that the disks and ribbons embed into the plane. Each face corresponds to the boundaries of the ribbon graph and the ribbon graph can be described by these boundary components, see column 0 of Figure 2 for an example of the boundary outline of a ribbon theta graph.

Label and order the edges $\{e_1, \ldots, e_{|E|}\}$. For an embeddable CW structure of a ribbon graph $\Gamma$ in the plane, construct a new ribbon graph as follows. Let $\alpha \in \{0,1\}^{|E|}$ such that

 $ \alpha = (\alpha_1, \ldots, \alpha_{|E|}) $. For every  $ 1 \leq i \leq |E| $, if  $ \alpha_i = 1 $, remove the ribbon corresponding to edge  $ e_i $ and replace it with a ribbon with a half-twist. If  $ \alpha_i = 0 $, then do nothing. The resulting ribbon graph is labeled  $ \Gamma_\alpha $ and called a state graph (cf. Section 6.6 of [7]). These  $ 2^{|E|} $ ribbon graphs can be arranged into a hypercube with an edge between two ribbon graphs if and only if the  $ \alpha_i $'s differ for one  $ i $. An example of the theta graph hypercube is displayed in Figure 2 where the immersed circles represent the boundaries of the faces. One can glue disks (faces) to the boundaries of  $ \Gamma_\alpha $ to get an associated closed surface, which will still be called  $ \Gamma_\alpha $. Sometimes this surface is non-orientable. The original graph  $ G(V, E) $ embeds into each state graph  $ \Gamma_\alpha $ as the 1-skeleton of the CW structure. A (proper)  $ n $-face coloring of  $ \Gamma_\alpha $ is a coloring of the circles (boundary of faces) with  $ n $ distinct colorings such that no two faces adjacent along an edge share the same color.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//ad16781f-fbdc-45b6-ab9c-2f7334a8673b/markdown_3/imgs/img_in_image_box_372_558_880_769.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A02Z%2F-1%2F%2Fb833cd828397873fc309cfcdba45849d287eafaf6f77c725bf5866fd7c0b7d9d" alt="Image" width="41%" /></div>


<div style="text-align: center;"><div style="text-align: center;">FIGURE 2. The hypercube of states of the theta graph. Columns are labeled by the number of half-twists,  $ |\alpha| = \alpha_1 + \cdots + \alpha_{|E|} $, therefore the first column is column 0, the second is column 1, etc., and represent the degree of the homology. The closed surfaces in column 1 are  $ \mathbb{R}P^{2'} $s, column 3 is a  $ T^2 $.</div> </div>


For a given positive integer $n$, it was proven in [7], Theorem D, that the filtered $n$-color homology $\widehat{CH}_{n}^{i}(\Gamma)$ is a vector space generated by all possible $n$-face colorings on all state graphs $\Gamma_{\alpha}$ such that $|\alpha|=i$, i.e., it is generated by $n$-face colorings on all ribbon graphs associated to $\Gamma$ with the same number of half-twists in them (see the columns in Figure 2). In that paper, these colorings are derived from solutions of a Hodge-like Dirac operator on the complex of state graphs.

One can think of this homology theory, then, as a state system generated by “enhanced states,” that is, ordered pairs  $ (\Gamma_{\alpha}, c) $ where c is an n-face coloring of the state graph  $ \Gamma_{\alpha} $. Using enhanced states, we can give a definition of state-extendible colorings of a graph from its reducer. Thus, while the proofs in this paper all use the filtered n-color homologies of [7] to get correspondences between solutions of a Dirac operator and n-face colorings, we can and will “hide” this homology theory here except only to mention what the gluing theorems look like in Theorem 3.2. Thus, we speak only of graphs and colorings on graphs to state and prove our main theorems.

To setup these definitions, let $\Gamma$ be a plane graph of a bridgeless trivalent connected planar graph $G(V,E)$ and $C$ be a configuration in $\Gamma$. Let $C'$ be a configuration that can replace $C$ in $\Gamma$ to get a new plane graph $\Gamma'$ that is also connected and trivalent. If the sum of vertices and edges of $\Gamma'$ is less than the sum of vertices and edges of $\Gamma$, then $\Gamma'$ is a reducer of $\Gamma$.

### A NEW WAY TO PROVE CONFIGURATION REDUCIBILITY USING GAUGE THEORY

The Type C configuration in Figure 1 is an example of a reducer of the Birkhoff diamond. In fact, it is the reducer we will use in this paper.

Definition 1.2. Suppose that $(\Gamma_{\alpha}^{\prime}, c^{\prime})$ is an enhanced state of a reducer $\Gamma^{\prime}$ where $c^{\prime}$ is an $(n-1)$-face coloring of a state graph $\Gamma_{\alpha}^{\prime}$ of $\Gamma^{\prime}$. The enhanced state is called state-extendible if there exists an enhanced state $(\Gamma_{\beta}, c)$ of the original graph $\Gamma$ where $c$ is an $n$-face coloring of $\Gamma_{\beta}$ and both states are the same outside of their configurations.

State-extensions are likely: even though an  $ (n-1) $-face coloring on  $ \Gamma_{\alpha'} $ may not directly extend to an  $ (n-1) $-face coloring on some  $ \Gamma_{\beta} $, with one extra color, it often does. It is also more likely to extend since there are many more states on  $ \Gamma $ than  $ \Gamma' $ that match on the complement of the configurations. It should also be noted that an extension does not, in general, correspond to a Kempe switch in any of its forms. There are obvious notions of Kempe switches for a given  $ n $-face coloring of a surface, but these notions are not needed for this paper. They will become important in future research (see Conjecture 3).

The definition of state-extendible is general once a state system is understood for nonplanar ribbon graphs (see [7]). Of course, this paper is concerned with the planar, n = 4 case:

Definition 1.3. Let $C'$ be a reducer for a configuration $C$ of $\Gamma$. Suppose that the set of enhanced states $(\Gamma_{\alpha}^{\prime}, c^{\prime})$ of 3-face colorings for $\Gamma^{\prime}$ is nonempty. If every enhanced state from this set is state-extendible to $(\Gamma_{\beta}, c)$ where $c$ is a 4-face coloring on some state graph $\Gamma_{\beta}$ of $\Gamma$, then the configuration $C$ is said to be state-reducible with reducer $C^{\prime}$.

When comparing this definition to the original definition of reducibility, this definition analogous to directly extendible – no succession of “Kempe switches” are introduced or needed. Equipped with these definitions, we can state the main theorem of this paper:

Theorem 1. Let  $ \Gamma $ be a connected plane trivalent graph. Suppose that  $ \Gamma $ is state-reducible with reducer  $ \Gamma' $. If  $ \Gamma' $ is 4-face colorable, then  $ \Gamma $ is 4-face colorable.

State-reducibility is our “new idea” in Wilson’s quote above. Note that there is an interplay between 4-face colorings on the planar trivalent graph of the reducer and the existence of 3-face colorings on higher genus state graph surfaces of the reducer. There is also a relationship between 4-face colorings on the state graphs and 4-face colorings on the original graph. These results make up the contents of Theorem 2.1 and Theorem 2.4, both of which are derived from the filtered n-color homology theories in [7].

To justify our claim that this new idea is useful, we must also show that Theorem 1 can be used in at least one, nontrivial, example. As an application of Theorem 1, we prove that the Birkhoff diamond is state-reducible:

Theorem 2. The Birkhoff diamond

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//be4dbef2-a84f-4bc1-b9b3-84f8674ef78c/markdown_0/imgs/img_in_image_box_532_1292_633_1384.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A00Z%2F-1%2F%2Fa64153fb95c521f717b98516d9b43fbf041a5705a86dd00bc02ed86261468f45" alt="Image" width="8%" /></div>


, is state-reducible with reducer,

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//be4dbef2-a84f-4bc1-b9b3-84f8674ef78c/markdown_0/imgs/img_in_image_box_970_1291_1079_1384.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A00Z%2F-1%2F%2F5f583a362b8175773e4bf4f458661bf1b44cb92297e8986790bd049c7c39afcb" alt="Image" width="8%" /></div>


Theorem 1 and Theorem 2 combine to form the first new proof that the Birkhoff's diamond is reducible (in the original sense) in 111 years.

While Theorem 1 is the theory behind this application, Theorem 2 is based upon computations on a supercomputer. At this point, we could do the same analysis outlined in Proposition 5.1 on the remaining 632 unavoidable configurations using Theorem 1 and thereby complete the proof of the four color theorem using filtered 3- and 4-color homology. This would take planning, access to a more powerful supercomputer, and work on making our current program more efficient. But nothing new in terms of theory would be needed.

However, there is a much more enticing research program to pursue using our new techniques. The Birkhoff diamond is the smallest configuration in every valid proof of the four color theorem. In fact, it has been shown that one cannot prove configurations that are smaller, like a single pentagonal face, are reducible in the original sense, mainly because there are no Kempe switches for particular colorings (see [2], who cite [10] and [16], and ultimately [11] for how this is proven). Since state-reducibility does not use Kempe switches to prove the smallest nontrivial configuration reducible, we expect it to be applicable to smaller configurations by including Kempe switches, which allow far more flexibility in showing extendibility. Call a configuration Kempe state-reducible if every 3-face coloring on a state graph of the reducer is state-extendible to a 4-face coloring on some state graph of the original, either directly as in Theorem 2 or by a succession of Kempe switches on colorings on state graph surfaces. We conjecture:

## Conjecture 3. At least one of the following configurations is Kempe state-reducible: a single pentagon, a single hexagon, two adjacent pentagons, or three pairwise-adjacent pentagons.

If the configuration of three pairwise-adjacent pentagons is Kempe state-reducible, then it cannot show up in a minimal counterexample, and 148 of the 633 unavoidable configurations in [28] could be replaced by this configuration (since it shows up as a sub-configuration in them). This would be an almost 25 percent reduction in the size of the current smallest unavoidable set of reducible configurations. It would also open the door for proving that Franklin's unavoidable set of six nontrivial configurations are reducible (cf. [14]). Obviously, if the hexagon or double pentagon configurations were Kempe state-reducible, this would shrink the size even more drastically (cf. [31]). Finally, if the pentagon was Kempe state-reducible, then this would complete Kempe's original proof of the four color theorem. It would be a non-computer-based proof since 3-colorings on state graphs of possible reducers can be enumerated by hand, in fact, in a very short list. We expect at this stage one would need our bigraded theory and the spectral sequence of [7]. Building the tools (cf. Theorem 3.2) needed for this project is future research.

## 2. PROOF OF THEOREM 1

Theorem 1 follows from Theorem 2.1 and Theorem 2.4 below, as summarized by Figure 3. Let  $ \Gamma $ be a connected trivalent plane graph containing some configuration  $ D $. Suppose that there is another, trivalent plane configuration  $ D' $ that can be inserted into  $ \Gamma \setminus D $ to get  $ \Gamma' $. Suppose that  $ \Gamma' $ is 4-face colorable and that  $ \Gamma $ is state-reducible with reducer  $ D' $. Then there exists a 4-face coloring of  $ \Gamma $ (Theorem 1) by following the clockwise path in Figure 3:

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//be4dbef2-a84f-4bc1-b9b3-84f8674ef78c/markdown_2/imgs/img_in_image_box_241_236_1005_488.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A01Z%2F-1%2F%2Fd8f5980dda0b530ae5ebded5d64c2b6e9e7aeadafb33cbf0960478a5e5f4f3b8" alt="Image" width="62%" /></div>


<div style="text-align: center;"><div style="text-align: center;">FIGURE 3. A diagram of the proof of Theorem 1 for a plane graph  $ \Gamma $ with a configuration and its reducer  $ \Gamma' $ with a 4-face coloring.</div> </div>


Theorem 2.1. Let  $ \Gamma $ be a plane graph of a connected trivalent planar graph  $ G(V, E) $. Then

 $$ \#\left\{4\text{-face colorings of}\Gamma\right\}=4\cdot\sum_{\alpha\in\left\{0,1\right\}^{\left|E\right|}}\#\left\{3\text{-face colorings of}\Gamma_{\alpha}\right\} $$ 

In particular, every 4-face coloring of  $ \Gamma $ corresponds in a 4-to-1 way to a 3-face coloring of some state graph  $ \Gamma_{\alpha} $ of  $ \Gamma $.

Proof. By Theorem F.3 in [7], the sum of the dimensions of the filtered 3-color homology is equal to the number of 3-edge colorings of $G$, i.e.,

 $$ \#\left\{3\mathrm{-e d g e~c o l o r i n g s~o f~}G\right\}=\sum_{i=0}^{|E|}\mathrm{d i m}\widehat{C H}_{3}^{i}(\Gamma;\mathbb{C}). $$ 

See Theorem 8.9 in Section 8.3 of [7] for the full proof. Equation (2.1) follows from the fact that the total face color polynomial,  $ T(G, n) $, used in the statement of Theorem F.3, is based upon the Poincaré polynomial of the filtered n-color homology. Therefore,  $ T(G, 3) $ is equal to the righthand side of Equation (2.1). By Theorem D.1 of [7],  $ \widehat{CH}_3^i(\Gamma; \mathbb{C}) $ is isomorphic to the direct sum of the spaces of harmonic colorings on the states  $ \Gamma_\alpha $ where  $ i = |\alpha| $, and by Theorem D.2, the dimension of the harmonic colorings for  $ \Gamma_\alpha $ is equal to the number of n-face colorings of  $ \Gamma_\alpha $. Thus,  $ T(G, 3) $ is equal to the sum of the number of 3-face colorings on each state graph  $ \Gamma_\alpha $ of  $ \Gamma $, summed over all  $ \alpha \in \{0,1\}^{|E|} $.

Next, we show that there is a one-to-one correspondence between 3-edge colorings of  $ \Gamma $ and 3-face colorings of state graphs of  $ \Gamma $, and importantly, the set of state graphs is exactly the collection of surfaces where one should look for this correspondence.

The straightforward direction of the correspondence is from a 3-edge coloring on $\Gamma$ to a 3-face coloring on some state graph. Given a plane diagram $\Gamma$ with a 3-edge coloring, a calculation shows that there is a unique 3-edge coloring on the blowup of $\Gamma$ for that coloring (cf. Definition 2.11 of [7]). From the 3-edge coloring of the blowup, one can assemble a state-graph with a 3-face coloring using the process shown in Figure 4 for each edge.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//be4dbef2-a84f-4bc1-b9b3-84f8674ef78c/markdown_3/imgs/img_in_image_box_362_224_888_572.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A01Z%2F-1%2F%2F8f09222e753d6655332b1055f9b1d9c994b2957a05e54f9ecf1c60a09654bf09" alt="Image" width="42%" /></div>


<div style="text-align: center;"><div style="text-align: center;">FIGURE 4. From a 3-edge coloring of  $ \Gamma $ at an edge to a 3-face coloring on a state graph of  $ \Gamma $.</div> </div>


The reverse direction of the correspondence is much harder and uses the “Poincaré Lemma” of Proposition 6.8 of [7]. This is the main theorem needed to prove Theorem D.1; in fact, it is one of the most important and fundamental ideas of that paper. This theorem ensures that we are not “over counting” 3-edge colorings in hypercube of states, that is, this correspondence is one-to-one and onto the 3-face colorings in the state system.

Using the entire set of state graphs is important because the state system is used in the calculation of the Penrose polynomial at n = 3. This evaluation is the Euler characteristic of the filtered 3-color homology. Penrose showed in 1971 in [27] that the evaluation of the Penrose polynomial at n = 3 of a plane trivalent graph was equal to the number of 3-edge colorings of it. We have been using the total face color polynomial of Theorem F.3 in this paper, but for planar graphs, the Penrose polynomial and total face color polynomial are equal by Theorem 6.11 of [7]. Thus, this proves that the righthand side of Equation (2.1) is equal to the lefthand side.

The final step in the proof of Theorem 2.1 is to note that Tait used the Klein four-group to prove that the number of 4-face colorings of  $ \Gamma $ is equal to four times the number of 3-edge colorings of  $ \Gamma $ when  $ \Gamma $ is trivalent and planar [30]. This idea has been discussed in many papers, including, for instance, Example 3.7 of [7].

Since every step discussed above was done at the level of a correspondence (not just a count), the theorem is proved, including the top arrow in Figure 3.

Example 2.2. Figure 2 is an instructive example of Theorem 2.1: The number of 3-face colorings of the state graphs of the theta graph is six, which are all found on the original graph in Column 0, i.e.,  $ \widehat{CH}_3^0(\theta) \cong \mathbb{C}^6 $. This is also equal to the number of 3-edge colorings of the theta graph. Note that it requires all eight state graphs to compute the Penrose polynomial,  $ P(\theta, n) = n^3 - n^2 - n^2 - n^2 + n + n + n - n $, even though seven of them do not contribute actual colorings in the homology.

In all pictures that follow, red, blue, and green will be used for 3-face colorings, and red, blue, green, and yellow will be used for 4-face colorings.

### A NEW WAY TO PROVE CONFIGURATION REDUCIBILITY USING GAUGE THEORY

Remark 2.3. The fact that the total face color polynomial evaluated at n = 3 counts the number of 3-edge colorings for non-planar graphs indicates that many of the ideas in this paper can be extended to the non-planar setting (cf. [5]).

The bottom arrow of Figure 3 also follows directly from the correspondences between n-face colorings and generators of filtered n-color homology in [7].

Theorem 2.4. Let  $ \Gamma $ be a plane graph of a connected trivalent planar graph  $ G(V,E) $. If a state graph  $ \Gamma_{\alpha} $ of  $ \Gamma $ is 4-face colorable, then  $ \Gamma $ is 4-face colorable.

Proof. In terms of filtered $n$-color homology, the theorem follows immediately from Theorem F.2, Theorem D.1, and Theorem D.2 of [7] for $n=4$. Ultimately, the idea behind the proof is a generalization of Tait's original argument using filtered 4-color homology – see Theorem 8.5 of [7] for details.

## 3. COMBINATORIAL GLUING THEOREMS

In this section, we briefly describe the process of finding a state-extension using an example. We then write out what this looks like using a relative version of filtered n-color homology and write down a gluing theorem that will be explored in future research.

Suppose we have the graph shown in Figure 5 with a Birkhoff diamond and we have replaced it with its reducer from Theorem 2.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//9871df1c-c793-4404-8f79-15f0bb69fa6d/markdown_0/imgs/img_in_image_box_346_814_602_1086.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A00Z%2F-1%2F%2Fa48daad44829ba4dcf1138f32bc0311c82655848f04f4c06983b419b9ad09e04" alt="Image" width="20%" /></div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//9871df1c-c793-4404-8f79-15f0bb69fa6d/markdown_0/imgs/img_in_image_box_652_816_907_1086.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A00Z%2F-1%2F%2F54305e5ccd5e15b321d3894d48e8a686a22529d995af4d82407e3bb78c84c4cc" alt="Image" width="20%" /></div>


<div style="text-align: center;"><div style="text-align: center;">FIGURE 5. A graph with a Birkhoff diamond and its reducer.</div> </div>


Next, suppose there is a 3-face coloring of some state graph of the reducer. Figure 6 shows an example of such a coloring on the left. Two circles that are adjacent at an edge are called interacting. A proper face coloring requires interacting circles to be different colors. Note that the state graph is given by the immersed circles as was described for the surfaces in Figure 2. In this case, the 3-face coloring on the left of Figure 6 is a torus with 1-skeleton the reducer.

Transfer this coloring to the original graph with the Birkhoff diamond except for the parts of the faces that are part of the reducer. This will color all the circles (faces) away from the configuration in the original graph and the six arcs (partial faces) that enter the Birkhoff diamond, as shown on the right in Figure 6.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//9871df1c-c793-4404-8f79-15f0bb69fa6d/markdown_1/imgs/img_in_image_box_303_224_952_503.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A01Z%2F-1%2F%2Fd21dfbe1bc98b79a59f5e4f3a7dc855dfe1fc570b168779fdd5785f67dcc3f71" alt="Image" width="53%" /></div>


<div style="text-align: center;"><div style="text-align: center;">FIGURE 6. A 3-face coloring of the reducer and the start of a 3-face coloring of the original graph using that coloring.</div> </div>


The goal is to extend the colorings on the arcs into the Birkhoff diamond. Ignoring the colors for a moment, there are  $ 2^{21} $ ways the arcs can be extended into the Birkhoff diamond. The left picture in Figure 7 is one such extension. Initially, the 3-face coloring extension may not be a proper coloring – it may have two adjacent faces with the same color, or it may connect two differently colored arcs together to form a circle (see Figure 7 again with circle formed from a red and blue arc). If either of these types of colorings show up in the  $ 2^{21} $ ways, a proper 4-face coloring can often be obtained from it by painting one (or more) of the circles by a fourth color, as shown with the yellow circle in the right picture of Figure 7.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//9871df1c-c793-4404-8f79-15f0bb69fa6d/markdown_1/imgs/img_in_image_box_302_864_952_1147.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A01Z%2F-1%2F%2Fa05eaf120186effe9b76a360e389d87c9ef79240a1eafebddf235f3b76a1b7e5" alt="Image" width="53%" /></div>


<div style="text-align: center;"><div style="text-align: center;">FIGURE 7. The left picture is one possible state with (almost) a 3-face coloring of the Birkhoff diamond from the 3-face coloring of the reducer in Figure 6. Several of the circles in the Birkhoff configuration can be given appropriate colorings, but the highlighted red-blue arcs form a circle that cannot be properly colored red or blue (or green) to form a 3-face coloring. However, the picture on the right is a proper 4-face coloring of the original graph found by painting the red-blue circle by the fourth color, yellow.</div> </div>


If the coloring can be extended into the Birkhoff diamond and turned into a 4-face coloring by coloring one or two circles with the fourth color, then by Theorem 2.4, the 3-face coloring

### A NEW WAY TO PROVE CONFIGURATION REDUCIBILITY USING GAUGE THEORY

of the reducer induces a 4-face coloring on the original plane graph. The proof of Theorem 2 shows that this coloring process can always be done for every potential 3-face coloring of the reducer. To capture every potential 3-face coloring, we need to generate a complete list of all possible ways the six arcs can interact with each other in a graph minus the Birkhoff diamond region (cf. the arcs in the right picture of Figure 6). Describing these “caps” and colorings on them is the content of the next section.

Remark 3.1. The reader can now see why we work with face colorings instead of vertex colorings on the dual graph as is usually done in graph theory: The coloring process described above does not nicely translate into vertex colorings on the dual ribbon graphs of state graphs where the circles are replaced by vertices and interactions by edges. The  $ 2^{21} $ ways of extending could, in principle, be converted into vertex colorings, but then some 4-face colorings we construct later would be almost impossible to detect if dual graphs and vertex colorings were used. However, 4-face colorings are detectable using the state graphs. This is because it is possible, as in the example in Figure 7, to see how to combine a red arc with a blue arc to get a circle that runs through the Birkhoff diamond, which is then painted the fourth color (yellow).

We summarize the theory behind this section with a statement of a theorem that will be proven in later work in greater generality (cf. the statement after Conjecture 3). For now, suppose that $\Gamma \setminus C$ is a “ribbon graph with boundary” found by removing a configuration $C$ from it. Furthermore, assume that we have defined a “relative filtered $n$-color homology,” $\widehat{CH}_n^*(\Gamma \setminus C, \partial(\Gamma \setminus C))$, that captures $n$-face colorings up to this boundary. See the righthand picture of Figure 6 for an example of a homology class in this homology. Of course, the configuration $C$ can also be thought of as a “ribbon graph with boundary.”

Theorem 3.2. There exists a gluing map,

 $$ S_{C}:\widehat{C H}_{n}^{i}(\Gamma\setminus C,\partial(\Gamma\setminus C))\otimes\widehat{C H}_{n}^{j}(C,\partial C)\to\widehat{C H}_{n}^{i+j}(\Gamma), $$ 

which describes when relative harmonic solutions of the discrete color Laplacian can be glued together to get a solution for the entire graph.

Remark 3.3. The discrete color Laplacian should not be confused with the discrete Laplacian in graph theory. See Section 6.1 of [7] for its definition.

This theorem also holds for the space of harmonic colorings,  $ \widetilde{\mathcal{C}}\mathcal{H}_n(\Gamma_\alpha) $, for individual states  $ \Gamma_\alpha $ (cf. Section 6.4 of [7]). If  $ \Gamma_\alpha $ is a relative state graph of  $ \Gamma \setminus C $ and  $ C_\beta $ is a relative state graph of  $ C $, then let  $ \Gamma_\alpha\#_\beta $ be the “glued together” state graph of  $ \Gamma $. Then the map becomes:

 $$ S_{\alpha,\beta}:\widehat{\mathfrak{C H}}_{n}(\Gamma_{\alpha},\partial\Gamma_{\alpha})\otimes\widehat{\mathfrak{C H}}_{n}(C_{\beta},\partial C_{\beta})\to\widehat{\mathfrak{C H}}_{n}(\Gamma_{\alpha\#\beta}). $$ 

Theorem 2 can be restated using this idea. It follows from:

Proposition 3.4. Let $BD$ be the Birkhoff diamond configuration and $R$ its reducer as in Figure 5. For every relative state graph $\Gamma_\alpha$ of $\Gamma \setminus R$ and $|\gamma| \in \widehat{\mathcal{C}H}_3(\Gamma_\alpha, \partial\Gamma_\alpha)$ where there exists a relative state graph of the reducer, $R_\beta$, such that

 $$ S_{R_{\beta}}([\gamma]):\widehat{\mathfrak{C H}}_{3}(R_{\beta},\partial R_{\beta})\to\widehat{\mathfrak{C H}}_{3}(\Gamma_{\alpha\#\beta}) $$ 

is a nonzero map, then there exists a relative state graph of the Birkhoff diamond,  $ BD_{\beta'} $, and  $ a\left[\gamma'\right] \in \widehat{\mathbb{C}H}_4(\Gamma_\alpha, \partial\Gamma_\alpha) $ such that

 $$ S_{B D_{\beta^{\prime}}}([\gamma^{\prime}]):\widehat{\mathfrak{C H}}_{4}(B D_{\beta^{\prime}},\partial B D_{\beta^{\prime}})\to\widehat{\mathfrak{C H}}_{4}(\Gamma_{\alpha\#\beta^{\prime}}) $$ 

is also a nonzero map.

We have hidden the $n$-color homology theory behind Theorem 3.2 and Proposition 3.4 to a point where it is purely a combinatorial process that can be implemented on a computer (see Section 5). Therefore, we do not need this theorem for this paper and will work with enhanced states ($\Gamma_{\alpha}, c$) instead. However, gauge theorists should recognize Theorem 3.2 as a combinatorial version of a “gluing theorem” for relative $n$-color homology in the same way as one patches solutions of non-linear differential equations along a neck as in Seiberg-Witten theory (cf. [26] and [25]). Knot theorists should recognize this as working with “tangles” as in [9], but our tangles (the relative states $\Gamma_{\alpha}$ and $C_{\beta}$) glue together to get multicolored “links” $\Gamma_{\alpha\sharp\beta}$; imagine the picture on the left in Figure 13 with colors, for example.

## 4. THE THEORY BEHIND HOW TO PROVE THEOREM 2

This section addresses the question of why one can restrict to a finite list of interacting arcs (the “caps”) to prove Theorem 2. The problem becomes apparent if one looks at the righthand picture of Figure 6. In that small example, there are six arcs, four of which are adjacent along edges with the green circle in the top right corner of the state. In general, however, for a graph with  $ |E| \gg 0 $, one may expect all six arcs could interact with each other numerous times and with any number of circles. (The arcs can spread out from the configuration “deep” into the graph.) Furthermore, the circles that interact with the arcs may interact with each other in a multitude of ways. Thus, there is potentially an unbounded number of states that would need to be checked to prove Theorem 2.

The state-extension process described in Section 3 is what forces this list to be finite and relatively small. First, we always start with a 3-face coloring of a state graph of the reducer, which mean all circles outside of the reducible configuration are colored by red, blue, or green so that pairwise interacting circles are different colors. In finding a 4-face coloring of the original graph, only one or two of the non-interacting arcs are potentially painted the fourth color (compare Figure 6 with Figure 7). All circles outside of the reducible configuration and arcs-not-painted-yellow remain the same (red, blue, or green). Therefore, the colored circles outside the reducible configuration, like the green circle in Figure 6, do not play a role in the state-extension process and can be safely ignored (no Kempe switches are needed).

Removing the circles outside of the configuration reduces the problem to studying only the arcs that exit and then re-enter the configuration region (see Figure 8). These sets of arcs can be enumerated as follows:

(1) First, there is a finite list of ways the six arcs can exit and re-enter the configuration with a minimum number of interactions between arcs (only what is needed for planarity). Call each such set of arcs and interactions a basic cap.

(2) Then, for each basic cap, there is a finite list of combinations that show up in planar graphs in which the six arcs in that basic cap can interact with each other in a state graph. Call each such set of arcs and interactions a planar cap.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//2aa37762-1abb-4abd-a309-041f11a8423f/markdown_0/imgs/img_in_image_box_277_223_964_959.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A00Z%2F-1%2F%2F47e3f6ca85a7951b343ba143860bbda95d53ba1afd91fba241d971d0a64aa552" alt="Image" width="56%" /></div>


<div style="text-align: center;"><div style="text-align: center;">FIGURE 8. Examples of basic caps and planar caps. The basic cap is minimal in the sense of having only the interactions necessary for planarity: $B$ has no extra interactions between arcs while $B'$ must have arc$[1,5]$ intersect arc$[4,12]$ to be planar. The planar cap of $B$ shows an example of arc$[2,3]$ interacting with arc$[6,7]$. Wherever the arcs intersect or share a spoke, those arcs must be different colors in an $n$-face coloring.</div> </div>


Figure 8 shows examples of each. The set of basic caps is clearly finite. For each basic cap there is only a finite number of ways for the six arcs to interact with each other. Therefore, the set of planar caps must also be a finite set. Denote the entire set of planar caps, which include the basic caps, by  $ P_6 $. The fact that  $ P_6 $ is a finite set becomes the basis for proving Theorem 2.

The arcs in a planar cap may or may not be able to be colored by n colors so that pairs of arcs at a boundary edge of a configuration (called a spoke) or interacting arcs are painted different colors. The planar cap for  $ B' $ on the right in Figure 8 is an example of a planar

cap that cannot be 3-face colored, but can be 4-face colored. In this example, if arc[1,5] is red, arc[2,3] must be a different color, say blue, since the two arcs represent different faces adjacent to the edge between 1 and 2, called spoke 1, of the configuration (the spoke edge is not shown). In this paper, the number of combinations that need to be checked can always be reduced by a factor of 6 for 3-face colorings by fixing the arc exiting at 1 to be red and the arc exiting at 2 to be blue. Since arc[4,12] is next to arc[2,3] at spoke 2, it cannot be blue. The arc cannot be red because it intersects arc[1,5]. Label it green. Note that arc[6,7] is adjacent to arc[1,5] at spoke 3 and intersects arc[2,3] and arc[4,12]. Hence it must be colored a fourth color, yellow. The remaining arcs can be given different but valid proper 4-face colorings. Hence, this example shows that sometimes the caps can be colored by three colors, like basic cap $B$ (try it), and sometimes they cannot.

Even if a cap can be 3-colored, inserting a state of a configuration into it may give rise to a set of circles that are not 3-colorable. For example, Figure 9 shows how to insert a state  $ BD_{\beta} $ of the Birkhoff diamond into the basic cap B from Figure 8. Call the glued together cap and state  $ B\sharp BD_{\beta} $ on the right a capped state.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//2aa37762-1abb-4abd-a309-041f11a8423f/markdown_1/imgs/img_in_image_box_211_666_1042_999.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A01Z%2F-1%2F%2Fbead33cf2bb92dbeb90e70972f2f8d74c1cf268b787be549dd7024bb9be5be7c" alt="Image" width="67%" /></div>


<div style="text-align: center;"><div style="text-align: center;">FIGURE 9. The capped state  $ B\sharp BD_{\beta} $ is found by inserting the state  $ BD_{\beta} $ into the (basic) cap B from Figure 8.</div> </div>


In this example, one can check that there is no 3-face coloring of  $ B\sharp BD_{\beta} $, but there is a 4-face coloring. Again, a proper coloring here is a choice of colors for each circle of  $ B\sharp BD_{\beta} $ such that pairwise circles that interact along an edge in the Birkhoff diamond are different colors (which takes care of the spoke edges as well) or intersecting circles in the cap (which there are none for this example) are different colors.

Notice that the cap $B$ has a 3-coloring but the relative state $BD_\beta$ does not. However, there is a capped state $B\sharp R_\alpha$ of a state $R_\alpha$ of the Birkhoff reducer $R$ from Theorem 2 that supports a 3-face coloring $c',$ and that the 3-coloring on $B$ can be used to give a 4-face coloring $c$ to the capped state $B\sharp BD_\beta$ (see Figure 10). This shows that the 3-face coloring on the capped state $B\sharp R$ is state-extendible to a 4-face coloring on the capped state $B\sharp BD_\beta$.

Thus, once we prove the next theorem, Theorem 2 reduces to showing that, for all planar caps  $ P \in \mathcal{P}_6 $ and for all relative states  $ R_\alpha $ of the Birkhoff reducer, every proper 3-face coloring

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//2aa37762-1abb-4abd-a309-041f11a8423f/markdown_2/imgs/img_in_image_box_383_224_871_484.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A01Z%2F-1%2F%2Fce6aa1c3e5e091687d82bce1fb0d296d798ccc68f3477c526b63495a1d84ef1f" alt="Image" width="39%" /></div>


<div style="text-align: center;"><div style="text-align: center;">FIGURE 10. A 3-face coloring on a capped state  $ B\sharp R_{\alpha} $ of the reducer that leads to a 4-face coloring on a capped state  $ B\sharp BD_{\beta} $ of the Birkhoff diamond. This shows state-extendibility on the level of capped states. Compare this picture to Figure 6 and Figure 7.</div> </div>


on the capped state  $ P\sharp R_{\alpha} $ is state-extendible to a 4-face coloring on some capped state  $ P\sharp BD_{\beta} $ of the Birkhoff diamond. Since we are always working with states with colorings, states with a topological bridge can be ignored, that is, an edge that shares the same face on both sides of the edge (cf. columns 1, 2, and 3 of Figure 2).

Theorem 4.1. Let $\Gamma_\alpha$ be a state graph of a plane graph $\Gamma$ with configuration $C$ with $k$ boundary spokes. Write $\Gamma_\alpha$ as $D_\beta \nparallel C_{\beta'}$ where $D_\beta$ is the relative state outside of the configuration $\Gamma \setminus C$ and $C_{\beta'}$ is the relative state of the configuration. Then there exists a map

cap : {state graphs of  $ \Gamma $ without topological bridges}  $ \rightarrow $  $ \mathcal{P}_k $

that takes only the arcs of  $ D_{\beta} $ to a unique planar cap  $ P \in \mathfrak{P}_{k} $.

The rest of this section describes the map cap and shows that it is well-defined. We will work with  $ \mathcal{P}_6 $, which is the case for the Birkhoff diamond, but the same proof works for any  $ k > 1 $.

Example 4.2. In Figure 6, the cap of the state graph of the reducer is B from Figure 8.

Proof. Given a state $\Gamma_{\alpha}$, the circles of $\Gamma_{\alpha}$ can interact at an edge in two ways: (1) two arcs can be adjacent along an edge but otherwise embedded in the plane (no twist in the band), or (2) two arcs can be adjacent along an edge and intersect each other (there is a half-twist). See the lefthand side of Figure 11.

 $$ \begin{array}{l}\left\{\begin{array}{l}\longrightarrow\\ \otimes\end{array}\right\}\\\left\{\begin{array}{l}\longrightarrow\\ \otimes\end{array}\right\}\\\left\{\begin{array}{l}\longrightarrow\\ \otimes\end{array}\right\}\end{array}\\\text{A "clasp"}\\\\text{A "buckle"}\end{array} $$ 

FIGURE 11. To indicate that two circles interact along an edge, insert a diamond symbol as shown to indicate a clasp or buckle.

When two arcs (and the circles they are part of) interact along an edge as in (1), place a “clasp” in the diagram to indicate the interaction. Similarly, place a “buckle” if the two arcs intersect as in (2). We place a diamond symbol on one of the virtual crossings to indicate that the two circles must be painted different colorings when n-face coloring the state. See the righthand side of Figure 11. The picture on the left of Figure 12 is an example of the state graph in Figure 6 with clasp and buckle interactions.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//2aa37762-1abb-4abd-a309-041f11a8423f/markdown_3/imgs/img_in_image_box_175_424_1078_777.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A02Z%2F-1%2F%2Fc62b06e1eb9da86d2594e8e5fb34c31c650fc8e90e580f957d9b4af5f1ac12a8" alt="Image" width="73%" /></div>


<div style="text-align: center;"><div style="text-align: center;">FIGURE 12. A picture of the state graph of the Birkhoff reducer shown in Figure 6 with interactions and its simplification.</div> </div>


With clasps and buckles inserted into the state graph, the underlying graph structure of the immersed circles is no longer needed for determining proper colorings and can be deleted (see the middle picture of Figure 12). This means, analogous to what is done in knot theory (cf. [6]), that the immersed set of circles in a state can be simplified. For example, if two circles have more than two interacting diamond symbols, all but one of the diamond symbols can be removed (see the simplified state picture of Figure 12). The remaining virtual crossings can then be used to simplify the diagram, often drastically (see the cap in Figure 13 below). If one circle has a self-interacting diamond symbol with itself (a topological bridge), then that state cannot support any proper colorings and is not included. A version of using the diamond symbol for a special type of interaction was introduced in [17], see also [5]. It was generalized to multi-virtual crossings in [18].

Removing the extra diamonds and simplifying a state using virtual crossing transforms the relative state  $ D_{\beta} $ outside of the configuration into a set of interacting circles and arcs (see the left picture of Figure 13). Note: We can also remove the diamonds on each of the spokes of  $ D_{\beta} $ since we have taken the spokes to be part of the state  $ C_{\beta} $ of the configuration C, so different states of C will capture those interactions. Recall from the beginning of Section 4 that the circles (faces) in  $ D_{\beta} $ can be ignored for the purpose of state-extending a coloring. After removing these circles from  $ D_{\beta} $, only the arcs and a small number of diamond interactions remain. The new diagram can usually be simplified even more (see the right picture of Figure 13 after the highlighted circle in  $ D_{\beta} $ is removed).

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//24071b44-6c9e-4d90-9715-1f49acbaa778/markdown_0/imgs/img_in_image_box_346_227_909_576.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A00Z%2F-1%2F%2Fdcfdcac9ffef115b4fb187d1cad2b461da92d0a95f89b2d2636e10f6e3925fc7" alt="Image" width="45%" /></div>


<div style="text-align: center;"><div style="text-align: center;">FIGURE 13. The state from Figure 6 and Figure 12 simplified to a cap.</div> </div>


The result will be a set of immersed arcs that exit and then re-enter the configuration region, along with diamond interactions between different arcs that do not share a spoke. For example, the cap of the simplified state in Figure 13 is just the basic cap $B$ from Figure 8, Figure 9, and Figure 10. A slightly more complicated example is a state whose cap looks like the planar cap of the basic cap $B'$ in Figure 8. In this case, the cap with diamond interactions would look like the picture in Figure 14. Notice that we do not need to put diamonds on arcs that intersect if the arcs share a spoke. This helps reduce the number of caps needed in the code described in Section 5 below.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//24071b44-6c9e-4d90-9715-1f49acbaa778/markdown_0/imgs/img_in_image_box_506_910_746_1153.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A01Z%2F-1%2F%2F171397fd6899ed551b8d60b30d732e44128b5a2ecf9d46df027628a4efec6d38" alt="Image" width="19%" /></div>


<div style="text-align: center;"><div style="text-align: center;">FIGURE 14. What the planar cap of Figure 8 looks like with the diamond interactions inserted.</div> </div>


This process always reduces a state to a set of arcs and their interactions (a planar cap), which proves the theorem.

The data of a cap can be encoded for computation; we use Figure 14 to generate an example. First, label the spokes 1, 2, ..., k clockwise starting in the upper left part of the configuration region (this is a choice we started following early in our coding and it quickly became the convention). Next, label the arc endpoints on either side of the spoke following

the same order 1, 2, 3, 4 \dots, 2k-1, 2k. Label the arcs using arc[a, b] where a and b are from this list of labels; generally take a to be the smallest (but not required). Label the diamond interactions by  $ V[a, c] $ where a is the smallest number in the arc arc[a, b] and c is the smallest number in the arc arc[c, d]. Therefore, the diamond interaction between arc[2, 3] and arc[6, 7] would be labeled  $ V[2, 6] $. With these conventions set, the cap of Figure 14 is represented as the product:

 $$ (4.1)\ \ {arc}[1,5]\cdot{arc}[2,3]\cdot{arc}[4,12]\cdot{arc}[6,7]\cdot{arc}[8,9]\cdot{arc}[10,11]\cdot V[1,4]\cdot V[2,6]\cdot V[4,6]. $$ 

Note: we do not need to label interactions in the cap for arcs already adjacent at a spoke.

The basic cap for this cap can be realized by deleting  $ V[2,6] $ and  $ V[4,6] $. However, the  $ V[1,4] $ must remain for the cap to be planar. The basic cap of a planar cap can always be found by deleting diamond interactions in this manner.

## 5. THE CODE FOR PROVING THEOREM 2

Given Theorem 4.1 and the finiteness of  $ \mathcal{P}_6 $ described in the last section, the proof of Theorem 2 is accomplished by checking, by computer, the following proposition.

Proposition 5.1. Let $BD$ be the Birkhoff diamond and $R$ be its reducer (see Figure 5). For all planar caps $P \in \mathcal{P}_6$ and relative states $R_\alpha$ of the reducer, if $(P \sharp R_\alpha, c')$ is an enhanced capped state with a 3-face coloring $c',$ then there exists a relative state $BD_\beta$ such that $(P \sharp BD_\beta, c)$ is an enhanced capped state with a 4-face coloring $c$. The 4-face coloring $c|_{P}$ on the planar cap $P$ is identical to the 3-face coloring $c^{\prime}|_{P}$ except that at most two non-interacting arcs have been changed to the fourth color.

In this section, we describe the code for the following steps that check Proposition 5.1:

(1) generate all 34, 179 planar caps from 130 basic caps (Section 5.1),

(2) insert the  $ 2^6 = 64 $ relative states  $ R_\alpha $ of the reducer into each planar cap to find 3,744 planar caps that support a 3-face coloring for a total of 7,210 colored planar caps  $ (P.c'|_P) $ (Section 5.2). and

(3) produce, for each colored cap $(P,c^{\prime}|_{P})$, a relative state $BD_{\beta}$ from the possible $2^{21}=2,097,152$ relative states of the Birkhoff diamond such that $P\sharp BD_{\beta}$ can be 4-colored in accordance with the proposition above (Section 5.3).

Each step above is encoded in a Mathematica notebook starting with “ProofCodeX,” where “X” is step 1, 2, or 3. The three notebooks can be found as ancillary files to the arXiv version of this paper and will be referred to as the “first, second, and third notebook.”

Remark 5.2. The three steps above for Proposition 5.1 can be programmed for the 632 other configurations and reducers (not just the Birkhoff diamond). Thus, this gives an alternate way to verify the correctness of reducibility in the proof of the four color theorem.

5.1. Generating the planar caps. We will refer to the list of all possible caps for the Birkhoff diamond (and its reducer) as PlanarSixCaps. The Mathematica file ProofCode16CapGenerator.nb results in a single output file called PlanarSixCaps.mx. Each cap will consist of 6 arcs, each labeled arc[a,b] as described above, and some number of interactions, each labeled V[a,b]. To generate the list, we will proceed in four basic steps:

(1) Enumerate the “pre-caps” (described below).

A NEW WAY TO PROVE CONFIGURATION REDUCIBILITY USING GAUGE THEORY

(2) For each pre-cap we generate a basic cap with a minimal set of interactions.

(3) For each basic cap, we generate a cap for each possible configuration of interactions between the cap arcs.

(4) Sift out any non-planar caps that arise from this process to get the set of planar caps.

Initially, we number the six perfect matching edges, the spokes, at the boundary of the Birkhoff diamond region from one to six. After this identification, a pre-cap is a fixed-point free permutation of the six perfect matching edges (see Figure 15). The cycles of the permutation determine a set of six arcs that connect the spokes.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//24071b44-6c9e-4d90-9715-1f49acbaa778/markdown_2/imgs/img_in_image_box_466_478_785_703.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A02Z%2F-1%2F%2F35e153c30c9582c429cf6c1a6e31fba718af440159ef7d69190725690259ea5b" alt="Image" width="26%" /></div>


<div style="text-align: center;"><div style="text-align: center;">FIGURE 15. A pre-cap described by permutation  $ \sigma = (1256)(34) $.</div> </div>


For the pre-cap shown in Figure 15, the corresponding permutation is given by  $ \sigma = (1256)(34) $. By default, Mathematica generates the permutation as a vector:  $ \sigma = \{2, 5, 4, 3, 6, 1\} $. For each permutation,  $ \sigma $, convert it to a list of ordered pairs,

 $$ \{\{1,\sigma(1)\},\{2,\sigma(2)\},\{3,\sigma(3)\},\{4,\sigma(4)\},\{5,\sigma(5)\},\{6,\sigma(6)\}\}. $$ 

Sift out any permutation with a fixed point, which corresponds to an arc that exits and re-enters at the same spoke and therefore cannot be given any proper coloring (a topological bridge). This is done by searching each permutation for an ordered pair of the form $\{a, a\}$, and if one is found, the permutation is set to zero. Finally, convert each list of ordered pairs to a product of arcs via the rule $\{a, b\} \mapsto arc[a, b]$. Duplicates are removed, along with all zeroes, and the list is sorted.

For the second step, we convert the pre-cap to a basic cap. Since each arc may enter the Birkhoff diamond region along a clasp or a buckle, there are  $ 2^6 $ possible ways to obtain a cap from a pre-cap. However, only one such cap is needed for each pre-cap since our calculations will consider all possible states of the Birkhoff diamond or its reducer, which include these  $ 2^6 $ possible ways.

The example in Figure 16 can be used to show how to covert a pre-cap into a basic cap. First, it has two cycles:

 $$ (a r c[1,2]a r c[2,5]a r c[5,6]a r c[6,1])\cdot(a r c[3,4]^{2}). $$ 

The strategy is to alternately double each arc label, or double and subtract one, following the order determined by the cycle. That is, for a four-cycle we apply the rule:

 $$ arc[a,b]arc[b,c]arc[c,d]arc[d,a]\mapsto arc[2a,2b-1]arc[2b,2c-1]arc[2c,2d-1]arc[2d,2a-1]. $$ 

Two-cycles and three-cycles are handled similarly. For the four-cycle above, this results in arc[2,3]arc[4,9]arc[10,11]arc[12,1] and the two-cycle becomes arc[6,7]arc[8,5]. Arc data is treated as orderless, but after sorting, the arc data is stored as

 $$ arc[1,12]arc[2,3]arc[4,9]arc[5,8]arc[6,7]arc[10,11]. $$ 

For each cap in which planarity requires two arcs intersect, for example arc[a,b] and arc[c,d] with a < c < b < d, then an arc interaction  $ V[a,c] $ is inserted to make it planar. At this point, this process generates 130 basic caps, each with a minimum set of interactions. The example on the right in Figure 16 is number 91 in this list.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//24071b44-6c9e-4d90-9715-1f49acbaa778/markdown_3/imgs/img_in_image_box_271_484_980_713.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A02Z%2F-1%2F%2F814afda7248a2febeefa9136f8ee910ace96f33ba9ecda4c8dc5bcc14ab1f23f" alt="Image" width="57%" /></div>


<div style="text-align: center;"><div style="text-align: center;">FIGURE 16. Converting a pre-cap to basic cap 91.</div> </div>


For the third step, every possible set of arc interactions is generated, even those that contain an interaction at a spoke or cannot be realized by a planar graph. This is more than needed but simplifies the code and ensures that all possible interactions are attained. First, index the six arcs in a cap by the set  $ \{1,2,3,4,5,6\} $ and generate the  $ \text{Comb}(6,2)=15 $ ordered pairs  $ \{(1,2),(1,3),\ldots,(5,6)\} $. To get all possible interactions, take all possible subsets of this set where the empty set corresponds to the basic cap.

For each ordered pair,  $ (i,j) $, in a subset, let  $ a $ the first label of arc  $ i $ and let  $ b $ be the first label of arc  $ j $ in the basic cap. (Due to how Mathematica sorts, these are always the minimum number in the arc.) Such an interaction is notated by  $ V[a,b] $. It represents a buckle or clasp between arcs with an  $ a $ and  $ b $ in them (cf.  $ V[2,6] $ in Equation (4.1) of Figure 14).

For each basic cap generated in step 1, we multiply the basic cap by the product of interactions, one for each of the  $ 2^{15} = 32768 $ possible subsets of interactions. Most of these interactions include an interaction at a spoke, which do not need to be considered (as in step 1), and can be zeroed out. There will also be duplicate interactions because many basic caps (like basic cap  $ B' $ in Figure 8) already have interacting arcs. Thus, we can delete zeros and duplicate caps to pare down the list to 44,707 caps.

For the fourth step, this list of caps contains all possible planar caps, but it also contains some caps which can only occur in a state for a non-planar graph. For the cap shown in Figure 16 we could add an interaction between arc[1,12] and arc[5,8] by multiplying basic cap 91 by  $ V[1,5] $ to obtain:

 $$ arc[1,12]arc[2,3]arc[4,9]arc[5,8]arc[6,7]arc[10,11]V[1,5]. $$ 

However, because arc[4,9] separates arc[1,12] from arc[5,8] this cap cannot occur in any state for a planar graph. The reason is that for a planar graph every crossing in the cap

### A NEW WAY TO PROVE CONFIGURATION REDUCIBILITY USING GAUGE THEORY

has to come from either a buckle or a clasp. To add the interaction  $ V[1,5] $ one must also multiply by  $ V[1,4] $ or  $ V[4,5] $. After doing so, the resulting cap may occur in a state for a planar graph (see Figure 17). Our final step is to zero out and remove any caps where neither of these necessary additional interactions are present.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//58968752-656e-4daa-b053-5ee34b07ab82/markdown_0/imgs/img_in_image_box_251_358_997_636.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A01Z%2F-1%2F%2F313729ba7a55e91dca197ff5cf1ef5d15cfa6298afe621a55e28f85139b0d618" alt="Image" width="60%" /></div>


<div style="text-align: center;"><div style="text-align: center;">FIGURE 17. Two planar caps for V[1,4] and V[4,5] for basic cap number 91.</div> </div>


The result obtained by this Mathematica notebook is a list of every possible planar cap that can occur as the cap of a state graph without a topological bridge, outputted as a compressed dataset in PlanarSixCaps.mx. This file is included in the ancillary files and can be imported with an Import command. This process results in a total of 34179 caps. The two caps shown in Figure 17 are caps 18835 and 18840, respectively.

5.2. Coloring the caps. The next task, which is the output of the second notebook ProofCode2-ColoredCapsOnReducer.nb, is to produce a list of all possible 3-face colorings of the planar caps that are compatible with a 3-face coloring on the Birkhoff reducer. To do this, we modify the arc notation used in the previous section to generate the planar six caps to include coloring information. This modification is given by

 $$ arc[a,b]\mapsto arc[c,A[a,b]]. $$ 

The color is indicated by c. Initially, c is given a value of 0, which is thought of as an uncolored arc. When assigning one of three colors to each arc, we will use a value of 1, 2 or 3, which will be interpreted as red, blue or green, respectively. The original arc labels are encoded by  $ A[a, b] $.

To reduce the number of colored caps, we make the assumption that the two arcs of the form  $ arc[c_1, A[1, a]] $ and  $ arc[c_2, A[2, b]] $ are always colored red ( $ c_1 = 1 $) and blue ( $ c_2 = 2 $). For each planar six cap, we color the remaining four arcs in all possible ways and sift out any colorings that are incompatible with the Birkhoff reducer. The second notebook has detailed explanation of the steps in this process.

While there are 34179 planar caps, only 14602 of them have a 3-face coloring on the cap (cf. Figure 10 and the text above it). Of these, 3744 have at least one coloring that can be extended to a 3-face coloring on some relative state of the reducer (see the lefthand picture of Figure 10, for example). However, for each of these caps, there may be multiple colorings that extend, even after fixing the first and second arc to be red and blue. The total number

of 3-face colorings that extend to a relative state on the reducer is 7210. This resulting list is exported as ReducerColoredCaps.mx.

5.3. The Results. The third and final notebook is titled ProofCode3-ColoringTable.nb. For each of the colored caps in the file ReducerColoredCaps.mx, a 4-face coloring of some state of the Birkhoff diamond is exhibited, which completes the proof of Proposition 5.1.

The process by which we obtain the 4-face colorings is like how we extend the colorings through the Birkhoff reducer in the second notebook, except this time we allow for the ability to change one or two arcs (and circles or arcs of the relative state of the Birkhoff configuration) into a fourth color. Since this last part of the process is an existence result, we do not provide the code that finds each 4-face coloring. However, we do provide the list and a way for the reader to check that each is a valid 4-face coloring.

To present the results in table format, the colorings are imported from a compressed dataset called BirkhoffResults.mx along with the colored caps from the file ReducerColoredCaps.mx. The data is then combined and outputted to a table. See Appendix A for a description of how to read the table and build a picture of any capped state from an entry in the table. There are also two rules, checkColor and checkCapMatch, available in the third notebook. The first that checks the validity of a coloring of a capped state of the Birkhoff diamond. The second checks that the cap and 3-face coloring of the reducer corresponds to the cap and 4-face coloring of the capped state of the Birkhoff diamond. Running these functions on the data from BirkhoffResults.mx (as shown in the code) verifies the proof of Proposition 5.1.

##### ACKNOWLEDGEMENTS

The three Mathematica files included as ancillary files in the arXiv version of this paper run on a reasonably fast laptop in under one hour. However, this is a vastly simplified, compact version of our original code. It has been rewritten many times using different Mathematica functions to improve the efficiency and runtime. $ ^{1} $ The first few iterations of this code often required a supercomputer to run in a reasonable amount of time (days instead of months). Plus, we had to test many configurations to discover the Birkhoff reducer in Theorem 2. This required having access to a supercomputer.

We are grateful to the Louisiana State University Mathematics Department for providing unfettered access to its own high-end computational system. LSU has much larger, university-wide, supercomputers, but access to them is strictly regulated. It was only by having the freedom to quickly test and experiment with code and examples on a fast system that made this paper possible. For example, at one point during our testing, we used seven of its nodes with 300 CPU cores and about four terabytes of its total memory running almost continuously over a five day period. We would also like to thank Alex Perlis and Nikkos Svoboda of the LSU mathematics department for their expertise in running and maintaining the system and for providing advice on how to improve our code.

[1] K. Appel and W. Haken, Every Planar Map is Four Colorable Part I. Discharging, Illinois Journal of Mathematics, 21, 429-490, 1977.

[2] K. Appel, W. Haken, The Existence of Unavoidable Sets of Geographically Good Configurations, Illinois Journal of Mathematics, 20 (1976), no. 2, 218-297.

[3] K. Appel, W. Haken, J. Koch, Every Planar Map is Four Colorable Part II. Reducibility, Illinois Journal of Mathematics, 21, 491 - 567, 1977.

[4] S. Baldridge, A new cohomology theory for planar trivalent graphs with perfect matchings. arXiv:1810.07302.

[5] S. Baldridge, L. Kauffman, and B. McCarty, A state sum for the total face color polynomial. arXiv:2308.02732.

[6] S. Baldridge, L. Kauffman, and W. Rushworth, On ribbon graphs and virtual links, European Journal of Combinatorics 103, June 2022, doi: 10.1016/j.ejc.2022.103520, arXiv: 2010.04238.

[7] S. Baldridge and B. McCarty, A Topological Quantum Field Theory Approach to Graph Coloring, arXiv:2303.12010.

[8] S. Baldridge and B. McCarty, Quantum state systems that count perfect matchings, arXiv:2401.07939.

[9] D. Bar-Natan, Khovanov's homology for tangles and cobordisms, Geom. Topol., 9 (2005), 1443-1499.

[10] A. Bernhart, Six-rings in minimal five-color maps, American Journal of Mathematics 69 (1947), pp. 391-412.

[11] G.D. Birkhoff, The reducibility of maps, American Journal of Mathematics 35 (1913), no. 2, pp. 114-128

[12] A. Kumar, Coloring Trivalent Graphs: A Defect TFT approach, arXiv:2410.00378 [math.QA].

[13] J. A. Ellis-Monaghan and I. Moffatt, Graphs on surfaces, Springer Briefs in Mathematics. Springer, New York, 2013.

[14] P. Franklin, The Four Color Problem, American Journal of Mathematics 44 (1922), no. 3, pp. 225-236.

[15] P. J. Heawood, Map-colour theorem, Quarterly Journal of Mathematics 24 (1890), 332-338.

[16] H. Heesch, Untersuchungen zum Vierfarbenproblem, B-I-Hochshulskripten 81-/810a/810b, Bibliographisches Insitut, Mannheim/Vienna/Zurich, 1969.

[17] L. H. Kauffman, A state calculus for graph coloring, Illinois Journal of Mathematics 60 (2015), no. 1, 251-271.

[18] L. H. Kauffman, Multi-Virtual Knot Theory, in preparation.

[19] A. B. Kempe, On the Geographical Problem of the Four Colours, American Journal of Mathematics, The Johns Hopkins University Press 2 (1879), no. 3, 193-220.

[20] M. Khovanov and L-H. Robert, Foam evaluation and Kronheimer-Mrowka theories, Advances in Mathematics 376 (2021), 07433.

[21] P.B. Kronheimer and T.S. Mrowka, A deformation of instanton homology for webs, Geometry & Topology 23 (2019), 1491-1547.

[22] P.B. Kronheimer and T.S. Mrowka, Exact triangles for  $ SO(3) $ instanton homology of webs, Journal of Topology 9 (2016), no. 3, 774-796.

[23] P.B. Kronheimer and T.S. Mrowka, Tait colorings, and an instanton homology for webs and foams, Journal of the European Mathematical Society 21 (2019), no. 1, 55-119.

[24] B. Mohar and C. Thomassen, Graphs on Surfaces, The John Hopkins University Press, Baltimore, Maryland, 2001.

[25] J.W. Morgan, T.S. Mrowka, and Z. Szabó, Product formulas along  $ T^{3} $ for Seiberg-Witten invariants, Math. Res. Lett. 4 (1997), pp. 915-929.

[26] J. W. Morgan, Z. Szabó, C.H. Taubes, A product formula for the Seiberg-Witten invariants and the generalized Thom conjecture, J. Differential Geometry 44 (1996), no. 4, pp. 706-788.

[27] R. Penrose, “Applications of negative dimensional tensors,” in Combinatorial Mathematics and Its Applications, Academic Press (1971).

[28] N. Robertson, D. P. Sanders, P. Seymour, and R. Thomas, The four-colour theorem, J. Combin. Theory Ser. B 70 (1997), 2-44.

[29] J. Steinberger, An unavoidable set of  $ D $-reducible configurations, Trans. Amer. Math. Soc. 362 (2010), 6633-6661.

[30] P. G. Tait, Note on a Theorem in Geometry of Position, Trans. Roy. Soc. Edinburgh 29 (1880), 657-660.

[31] P. Wernicke, Über den kartographischen Vierfarbensatz, Math. Ann. 58 (1904), 413-428.

[32] R. Wilson, Four Colors Suffice (Revised Color Edition), Princeton Science Library, Princeton University Press, 2013.

[33] R. Wilson, Wolfgang Haken and the four-color problem, Illinois Journal of Mathematics, 60 (2016), no. 1, 149-178.

[34] R. Wilson, J. J. Watkins, and D. J. Parks, Graph Theory in America , Princeton University Press, 2023.

### APPENDIX A. CONVENTIONS USED IN THE TABLE OF RESULTS

A small sample of the table of results created by the notebook ProofCode3-ColoringTable.nb is given below in Table 1. The table has four columns: Column 1 is the number of the colored cap (from 1 to 3744). Column 2 specifies the coloring of the cap. Column 3 gives the arc data for the colored cap. Finally, column 4 specifies a 4-face coloring of the capped state of the Birkhoff diamond. The notation for this coloring requires further explanation.

Consider the 4-face coloring of the capped state for (47, 3) (the last row shown in the table). The first arc is given by arc[1, A[4, 9, 16, 21, 28, 38, 40]]. The first number, 1, indicates red, just as it does in the colored caps. By convention, in addition to labeling the sides of each spoke with a number 1 through 12, we label each edge of the blowup cycles with a number as shown in Figure 18. The list of numbers A[4, 9, 16, 21, 28, 38, 40] represents a collection of arcs that, when joined and combined with the arc in the cap, make up a circle (see Figure 18).

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//58968752-656e-4daa-b053-5ee34b07ab82/markdown_3/imgs/img_in_image_box_424_602_825_946.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A02Z%2F-1%2F%2F27197c6e45eea6d710abc9bff8fef284b9b0d68f4878f292da8eeb543f491ac2" alt="Image" width="32%" /></div>


<div style="text-align: center;"><div style="text-align: center;">FIGURE 18. Building a circle from arc data.</div> </div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//58968752-656e-4daa-b053-5ee34b07ab82/markdown_3/imgs/img_in_image_box_444_1066_807_1394.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A02Z%2F-1%2F%2F79db89ca0d22c397f39d3e907f497b29a1da938d67ff86d6789eaeece379f8a8" alt="Image" width="29%" /></div>


<div style="text-align: center;"><div style="text-align: center;">FIGURE 19. Producing a 4-face colored state from a colored cap.</div> </div>


For the colored cap (47,3) of the reducer, Figure 19 shows a 4-face coloring of a capped state of the Birkhoff diamond. The colored cap can be seen in the colored arcs outside the dotted region, except that the yellow arc was originally red in the cap (i.e. arc[1, A[1, 12]]).

<div style="text-align: center;"><div style="text-align: center;">TABLE 1. Format of Coloring Result Table</div> </div>




<table border=1 style='margin: auto; word-wrap: break-word;'><tr><td style='text-align: center; word-wrap: break-word;'>Cap</td><td style='text-align: center; word-wrap: break-word;'>No.</td><td style='text-align: center; word-wrap: break-word;'>Colored Cap</td><td style='text-align: center; word-wrap: break-word;'>4-Face Colored State</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>1</td><td style='text-align: center; word-wrap: break-word;'>1</td><td style='text-align: center; word-wrap: break-word;'>arc[1, A[1, 12]] arc[1, A[3, 10]] arc[1, A[5, 8]] arc[2, A[2, 11]] arc[2, A[4, 9]] arc[3, A[6, 7]]</td><td style='text-align: center; word-wrap: break-word;'>arc[1, A[5, 8, 26, 48]] arc[1, A[3, 10, 20, 22, 31, 41, 43]] arc[2, A[2, 11, 15, 34]] arc[2, A[4, 9, 16, 21, 28, 38, 40]] arc[3, A[6, 7, 13, 17, 19, 24, 27, 29, 33, 36, 39, 45, 47]] arc[4, A[1, 12, 14, 18, 23, 25, 30, 32, 35, 37, 42, 44, 46]] V[1, 2] V[1, 3] V[1, 4] V[1, 5] V[1, 6] V[2, 6] V[3, 4] V[3, 6] V[4, 6] V[5, 6]</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>1</td><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>arc[1, A[1, 12]] arc[1, A[3, 10]] arc[2, A[2, 11]] arc[2, A[5, 8]] arc[3, A[6, 7]]</td><td style='text-align: center; word-wrap: break-word;'>arc[1, A[3, 10, 20, 22, 31, 41, 43]] arc[2, A[2, 11, 15, 34]] arc[2, A[5, 8, 26, 48]] arc[2, A[4, 9, 16, 21, 28, 38, 40]] arc[3, A[6, 7, 13, 17, 19, 24, 27, 29, 33, 36, 39, 45, 47]] arc[4, A[1, 12, 14, 18, 23, 25, 30, 32, 35, 37, 42, 44, 46]] V[1, 2] V[1, 3] V[1, 4] V[1, 5] V[1, 6] V[2, 6] V[3, 4] V[3, 6] V[4, 6] V[5, 6]</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>\vdots</td><td style='text-align: center; word-wrap: break-word;'>\vdots</td><td style='text-align: center; word-wrap: break-word;'>\vdots</td><td style='text-align: center; word-wrap: break-word;'>\vdots</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>47</td><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'>arc[1, A[1, 12]] arc[1, A[4, 9]] arc[2, A[2, 11]] arc[2, A[3, 10]] arc[2, A[5, 8]] arc[3, A[6, 7]] V[1, 3] V[1, 6] V[4, 6]</td><td style='text-align: center; word-wrap: break-word;'>arc[1, A[4, 9, 16, 21, 28, 38, 40]] arc[2, A[2, 11, 15, 34]] arc[2, A[5, 8, 26, 48]] arc[2, A[3, 10, 20, 22, 31, 41, 43]] arc[3, A[6, 7, 13, 17, 19, 24, 27, 29, 33, 36, 39, 45, 47]] arc[4, A[1, 12, 14, 18, 23, 25, 30, 32, 35, 37, 42, 44, 46]] V[1, 2] V[1, 3] V[1, 4] V[1, 5] V[1, 6] V[2, 6] V[3, 4] V[3, 6] V[4, 6] V[5, 6]</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>47</td><td style='text-align: center; word-wrap: break-word;'>3</td><td style='text-align: center; word-wrap: break-word;'>arc[1, A[1, 12]] arc[1, A[4, 9]] arc[2, A[2, 11]] arc[2, A[3, 10]] arc[2, A[6, 7]] arc[3, A[5, 8]] V[1, 3] V[1, 6] V[4, 6]</td><td style='text-align: center; word-wrap: break-word;'>arc[1, A[4, 9, 16, 21, 28, 38, 40]] arc[2, A[2, 11, 15, 34]] arc[2, A[6, 7, 26, 48]] arc[2, A[3, 10, 20, 22, 31, 41, 43]] arc[3, A[5, 8, 13, 17, 19, 24, 27, 29, 33, 36, 39, 45, 47]] arc[4, A[1, 12, 14, 18, 23, 25, 30, 32, 35, 37, 42, 44, 46]] V[1, 2] V[1, 3] V[1, 4] V[1, 5] V[1, 6] V[2, 5] V[3, 4] V[3, 5] V[4, 5] V[4, 6] V[5, 6]</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>\vdots</td><td style='text-align: center; word-wrap: break-word;'>\vdots</td><td style='text-align: center; word-wrap: break-word;'>\vdots</td><td style='text-align: center; word-wrap: break-word;'>\vdots</td></tr></table>

DEPARTMENT OF MATHEMATICS, LOUISIANA STATE UNIVERSITY, BATON ROUGE, LA Email address: baldridge@math.lsu.edu

DEPARTMENT OF MATHEMATICAL SCIENCES, UNIVERSITY OF MEMPHIS, MEMPHIS, TN Email address: ben.mccarty@memphis.edu

