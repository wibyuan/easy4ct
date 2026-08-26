# 5-Coloring Planar Graphs with a Color Class of Order at Most  $ |V|/6 $

Yuta Inoue $ ^{*} $ Ken-ichi Kawarabayashi $ ^{\dagger} $ Atsuyuki Miyashita $ ^{\ddagger} $

October 20, 2025

## Abstract

We show that any planar graph $G = (V, E)$ has a 5-coloring such that one color class contains at most $|V|/6$ vertices. In other words, there exists a partition of $V$ into five independent sets $\{V_1, \cdots, V_5\}$ such that $|V_5| \leq |V|/6$. Our proof yields an $O(|V|^2)$-time algorithm to find such a partition, and unlike the Four Color Theorem, our proof is fully verifiable without computer assistance.

## 1 Introduction

The Four Color Theorem (4CT), first shown by Appel and Haken [2, 3], states that any loopless planar graph is 4-colorable. A simplified proof was later provided by Robertson et al. [12]. Due to the vast number of cases involved, the verification of the proof relies on computer programs, and to date, no proof independent of computer assistance is known. This heavy reliance on computational verification is characteristic of much of the research that stems from the 4CT, such as [6], [9], and [10]. In contrast, the Five Color Theorem (5CT) [7] admits a very short, human-verifiable proof [11].

This paper aims to bridge the gap between the 4CT and 5CT by solving an intermediate problem: one that is more challenging than the 5CT but does not require computer assistance for its proof. One existing line of research in this direction focuses on finding large independent sets in planar graphs. The 5CT trivially guarantees an independent set of size at least  $ |V|/5 $. This bound was improved by Albertson [1] to  $ 2|V|/9 $, and more recently to  $ 3|V|/13 $ by Cranston and Rabern [5], both without the aid of computers. Other related work has focused on strengthening the 5CT itself. For instance, Thomassen [11, 14] provided an elegant proof of the 5-list-coloring theorem, and Chiba, Nishizeki, and Saito [4] developed a linear-time algorithm for 5-coloring planar graphs.

We propose a different approach to generalizing the 5CT. Recall that a 5-coloring of a simple planar graph  $ G = (V, E) $ is a partition of its vertices into five independent sets, or color classes,  $ \{V_1, \ldots, V_5\} $. Our goal is to prove the existence of a 5-coloring where the size of the smallest color class (say  $ V_5 $) is bounded. While the pigeonhole principle and 5CT imply a trivial bound of  $ |V_5| \leq \frac{1}{5}|V| $, 4CT implies that one color class can be empty ( $ |V_5| = 0 $). To bridge this gap, we

seek to establish a non-trivial bound,  $ |V_5| \leq k|V| $ for some constant  $ k < 1/5 $, using a proof that is entirely human-checkable. We aim for a proof that, while more technical than that of the 5CT, is significantly simpler than the proof of the 4CT.

We answer this affirmatively for  $ k = \frac{1}{6} $, giving a relatively simple and entirely human-checkable proof of the following theorem.

Theorem 1.1. Any planar graph  $ G = (V, E) $ has a 5-coloring such that one color class contains at most  $ |V|/6 $ vertices. In other words, there exists a partition of  $ V $ into five independent sets  $ \{V_1, \cdots, V_5\} $ such that  $ |V_5| \leq |V|/6 $.

Our proof utilizes the method of reducible configurations and discharging, both of which are central to the proof of the 4CT. However, we employ a significantly smaller set of rules and configurations. Specifically, our argument relies on 10 families of reducible configurations and 5 discharging rules (compared to 633 reducible configurations and 32 rules for the proof of 4CT [12]). On top of this, the reducibility criterion that we employ, which we call 1/6-reducibility, is significantly easier to check by hand compared to the existing reducibility criteria used in 4CT, such as D-reducibility and C-reducibility.

This paper is organized as follows. Section 2 presents basic definitions. Section 3 defines reducibility and introduces the set of reducible configurations used in our proof. Section 4 details the discharging argument, which completes the proof of Theorem 1.1. In Section 5, we present an algorithm that finds the desired 5-coloring in  $ O(|V|^2) $ time. Finally, Section 6 offers concluding remarks.

## 2 Preliminaries

Let  $ G = (V, E) $ be a planar graph that we want to color. In this paper, we assume that G is loopless (or else it is impossible to obtain a proper coloring) and simple (the removal of one of the duplicated edges will not change its colorability). Furthermore, we assume G is maximal: no edges can be added to G without breaking its planarity. This can be done because after adding edges, a coloring of the resulting graph still yields a proper coloring of the original graph. The embeddings of maximal planar graphs only have triangular faces; hence it is called a triangulation.

Since $G$ is a simple triangulation, it is 3-connected (if $|V(G)| \geq 4$) and can be uniquely embedded on the sphere (plane). We denote the degree of $v$ in $G$ by $d_G(v)$. We denote the local rotation of $v$ in $G$ by $\pi_v$, which is a cyclic permutation of all the edges incident to $v$, ordered counterclockwise on the embedding of $G$. We denote the collection of all local rotations of $v \in V(G)$ by $\Pi$, which we call the rotation system.

We now introduce configurations. A configuration is essentially a subgraph of a triangulation  $ G $, but it specifies not just the graph structure but also how it is embedded in  $ G $.

Definition 2.1. Let  $ H = (V_H, E_H) $ be a connected subgraph of  $ G $ (not necessarily induced). We call  $ \mathcal{H} = (H, d_G|_{V_H}, \Pi_H) $ a configuration in  $ G $, where:

- H is called the underlying graph of H.

•  $ d_G|_{V_H} $ is the restriction of  $ d_G: V(G) \to \mathbb{Z}_{\geq 0} $ to  $ V_H $. In later sections, we may just write it as  $ d_G $.

- $\Pi_{H}$ is a collection of local rotations of $\pi_{v}$ over all $v \in V_{H}$, but for all edges not in $E_{H}$, each such edge is replaced by a newly assigned element which we call a halfedge. The resulting cyclic permutation is denoted as $\pi_{v}^{H}$.

An example of a configuration is given in Figure 2. For the values of  $ d_{G} $ for each node in  $ V_{H} $, we use the notation introduced by Heesch [8], which we show in Figure 1.

 $$ \begin{array}{c|cccccc}{{{Shape~of~v}}}&{{{\bullet}}}&{{{\cdot}}}&{{{\bigcirc}}}&{{{\Box}}}&{{{\bigtriangleup}}} \\{{{d_{G}|_{V_{H}}(v)}}}&{{{5}}}&{{{6}}}&{{{7}}}&{{{8}}}&{{{9}}}\end{array} $$ 

Figure 1: The chart for the Heesch notation. We depict vertices of degree 5 by a filled circle, 6 by a dot, 7 by an unfilled circle, 8 by a square, and 9 by a triangle.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//d8459189-fd0e-43a5-aa8f-60ce7af3ddc4/markdown_2/imgs/img_in_image_box_524_568_709_792.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A02Z%2F-1%2F%2F5b8ccbcaa19ca4e8a47b7147fbd1f96bdd3a94475107a7448f91265f26d4a3a8" alt="Image" width="15%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 2: A drawing of an example configuration $\mathcal{H} = (H, d_G|V_H, \Pi|_{V_H})$. The vertices are depicted by Heesch notation (corresponding to the value of $d_G$, which is $d_G(v_1) = 8$, $d_G(v_3) = 7$, $d_G(v_6) = 5$, $d_G(v_2) = d_G(v_4) = d_G(v_5) = 6$). The gray lines represent halfedges in $\Pi_H$. For example, $\pi_{v_1}^H$ is the cyclic permutation $(v_1 v_5, v_1 v_6, v_1 v_2, f_{11}, f_{12}, f_{13}, f_{14}, f_{15})$, $\pi_{v_2}^H$ is the cyclic permutation $(v_2 v_1, v_2 v_6, v_2 v_3, f_{21}, f_{22}, f_{23})$, and so on. (Here, $f_{ij}$ is some halfedge connected to $v_i$).</div> </div>


For some pair of configurations $\mathcal{H}_1 = (H_1, d_G|_{V_1}, \Pi|_{H_1})$ and $\mathcal{H}_2 = (H_2, d_G|_{V_2}, \Pi_{H_2})$, even if $H_1$ and $H_2$ are isomorphic and have matching degrees with respect to $d_G|_{V_1}$ and $d_G|_{V_2}$, if the local rotation $\Pi_{H_1}$ and $\Pi_{H_2}$ differ, we must distinguish these two configurations. This is especially important when $H_1, H_2$ both have a cutvertex, as shown in Figure 3.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//d8459189-fd0e-43a5-aa8f-60ce7af3ddc4/markdown_2/imgs/img_in_image_box_461_1151_762_1303.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A02Z%2F-1%2F%2F3d1ceb59a051d87257d4fa14ff8161b05d2466b164b367ddb6a2703f67c5b101" alt="Image" width="24%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 3: An example of two configurations having isomorphic graphs and matching degrees but different local rotation on the central vertex.</div> </div>


On the other hand, if $H$ does not contain a cutvertex, there is a trivial local rotation for all of the vertices (excluding symmetry). In these cases, we may omit $\Pi_H$ and just say $\mathcal{H} = (H, d_G)$ is a configuration.

## 3 Reducibility

Our goal is to find a configuration  $ \mathcal{H} = (H, d_G, \Pi_H) $ in  $ G $ so that the vertices in  $ H $ can always be colored given that the vertices in  $ G - H $ are pre-colored. (For now, let us consider the problem with only four colors.) This property is referred to as  $ reducibility^1 $ of graphs in previous works. The reducibility of a single vertex of small degree is straightforward. If a vertex  $ v $ has  $ d_G(v) \leq 3 $, it can be colored with a color not used by its neighbors.

When $G$ has a single vertex $v$ of $d_{G}(v)=4$, we try to color $v$ with an available color, but this may not be possible when the four neighbors all are assigned to exactly one of the four colors (that is, colors that are not the fifth color). In this case, we utilize Kempe chains. $i,j$-Kempe chains are connected components of a colored graph induced by the union of two color classes $V_{i}$ and $V_{j}$. By reassigning all vertices in a particular $i,j$-Kempe chain that are colored in $i$ to $j$ and vice versa (commonly known as the Kempe change), we can obtain a different proper coloring of $G$.

The key observation here is that two Kempe chains, each being a $i,j$-Kempe chain and a $k,l$-Kempe chain respectively (assuming $i,j,k,l$ are all different colors) do not overlap, so when a four cycle $v_1v_2v_3v_4$ exists in a colored planar graph $G$ such that they all are assigned different colors, it is not possible that the diagonally crossed pairs $v_1,v_3$ and $v_2,v_4$ are both connected via Kempe chains (which would violate planarity of $G$). Using this technique, one can alter the color of only a certain neighboring vertex around $v$. After the Kempe changes, the neighbors of $v$ only have three distinct colors assigned, and hence $v$ can be colored with an unused color from the four colors.

This method of reducing vertices of degree four or less can be applied multiple times. For example, a configuration  $ \mathcal{H} $ of two vertices  $ v_1, v_2 $ with  $ d_G(v_1) = 4, d_G(v_2) = 5 $ can be regarded as reducible, since after deleting  $ v_1 $ from  $ G $ (where  $ \mathcal{H} $ appears),  $ v_2 $ will have degree four in the remaining graph  $ G - v_1 $. We generalize this method and define the following reducibility criteria called 0-reducibility. (The naming “0”-reducibility comes from the fact that the vertices inside  $ H $ can be colored without using the fifth color, in contrast to the 1/6-reducibility that we will define later.)

Definition 3.1. Let  $ (H, d_G, \Pi_H) $ be a configuration in  $ G $. We say it is 0-reducible if the vertices in  $ H $ can be sequentially deleted so that all vertices are of degree at most four at the time of deletion.

Now, let us introduce the fifth color.

In this paper, we aim to 5-color the entire graph  $ G = (V, E) $ with at most  $ |V|/6 $ vertices colored with the fifth color. Hence, a reducibility of a configuration suffices with 5-coloring the vertices in the underlying graph  $ H $ with at most  $ \lfloor|H|/6\rfloor $ vertices colored with the fifth color. When  $ |V(H)| \geq 6 $, the impact is massive: we are allowed to assign some vertex in  $ H $ with the fifth color, relaxing the coloring constraint significantly. Therefore, we define a new, more lax reducibility criterion for these graphs, which we name  $ 1/6 $-reducibility.

The key idea here is that we introduce a sequence of vertices that we color the fifth color, each being the backup plan in case all vertices preceding fail to be colored by the fifth color. We believe following an example is best suited for laying out the ideas, so we do this first and state the formal definitions afterwards.

Let us consider the configuration drawn in Figure 2, where $H$ is a graph of order 6, and $d_{G}(v_{1}),\cdots,d_{G}(v_{6})$ equals 8, 6, 7, 6, 6, 5, respectively. (We encourage the reader to refer to Figure 4 as well while reading this passage.)

Let us assume there already is a 5-coloring of the vertices in $G-V(H)$. Then, we first consider $v_1$, which has degree $d_G(v_1) = 8$. $v_1$ has three neighbors inside $H$, so there must be five neighbors outside $H$. Among those five neighbors, if there are no vertices colored with the fifth color, we can assign the fifth color to $v_1$. Then, the rest of the graph $H_1$ (with the degree function $d_{G-v_1}$ mapping $v_2, \cdots, v_6$ to $5, 7, 6, 5, 4$, respectively) is 0-reducible and can be 4-colored.$^{2}$

Conversely, if $v_1$ has an outer neighbor colored with the fifth color, we look at another vertex, $v_3$ of degree $d_G(v_3) = 7$. $v_3$ also has three neighbors inside $H$, so there must be four neighbors outside $H$. Among those four neighbors, if there are no vertices colored with the fifth color, we can assign the fifth color to $v_3$. In this case, the rest of the graph $H_3$ (with $d_{G-v_3}$ mapping $v_1, v_2, v_4, v_5, v_6$ to 8, 5, 5, 6, 4, respectively) is unfortunately not 0-reducible, because of $v_1$ having too large a degree. However, in this case, we still have a way of proving reducibility. Deleting vertices of degree four in $H$ recursively, we are left with one vertex $v_1$ having degree 5. Remember that $v_1$ had a neighbor (outside $H$) having the fifth color. (Say, $u_1$.) We want to color $v_1$ with one of the four colors, and we have at most four neighbors of $v_1$ that are assigned a non-fifth color. Therefore, $v_1$ can essentially be regarded as a degree 4 vertex, and the Kempe change strategy we discussed with degree 4 vertices works here as well! Using the reducibility terms, one can say that the graph $H_3$ with $d_{G-v_3-u_1}$ ($u_1$ being the vertex adjacent to $v_1$ colored with the fifth color) assigning $v_1, v_2, v_4, v_5, v_6$ to 7, 5, 5, 6, 4, respectively, is 0-reducible.

We proceed to the case where both $v_{1}$ and $v_{3}$ cannot be colored with the fifth color due to their outer neighbors. We now start with $v_{2}$ and color this with the fifth color, if possible. The remaining graph (with the degrees in $G-v_{2}-u_{1}-u_{3}$, where $u_{3}$ is a vertex adjacent to $v_{3}$ colored with the fifth color) is 0-reducible. (Here, $u_{3}$ may be identical to $u_{1}$, but the same argument holds.)

The final case is when $v_1, v_3, v_2$ all have neighboring vertices colored with the fifth color. In this case, we choose $v_6$ as the vertex to color with the fifth color. The remaining graph (with the degrees in $G - v_6 - u_1 - u_3 - u_2$, where $u_2$ is a vertex adjacent to $v_2$ colored with the fifth color) is 0-reducible, and fortunately, $v_6$ does not have any neighbors outside $H$, meaning that we can always color $v_6$ regardless of the colorings outside $H$. (Again, $u_2$ may be identical to $u_1$ or $u_3$, but the same argument holds.) Hence, we finally have the scheme to color the vertices in $H$ with at most one vertex having the fifth color, regardless of how the vertices in $G - H$ are colored.

We depict the discussion above as graph images in Figure 4.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//3b544346-8f8f-4e62-a890-4713d84798f3/markdown_1/imgs/img_in_image_box_326_143_907_308.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A01Z%2F-1%2F%2F8775e3b7994f433e1be3d6dfc9424420c70eeb8dc52c9654211fa92ff28cd75f" alt="Image" width="47%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 4: A visualization of how the example configuration should be 5-colored, shown from left to right. The red vertex (labeled (0)) of each graph is the vertex that we color with the fifth color, and the gray vertices are the vertices that we know have a neighboring vertex of the fifth color (hence, having 1 less degree compared to the previous graphs). We can confirm that all the non-red-vertices form a 0-reducible configuration, by deleting the 5 vertices in labeled order from 1 to 5 and by seeing that they are degree 4 or less at the time of deletion.</div> </div>


1/6-reducibility can be defined formally as follows.

Definition 3.2. Let  $ \mathcal{H} = (H, d_G, \Pi_H) $ be a configuration with  $ |V(H)| \geq 6 $. We say  $ \mathcal{H} $ is 1/6-reducible if there exists a finite sequence called the trial sequence of its vertices  $ (v_1, v_2, \cdots, v_k) $ that guarantees a valid 5-coloring of  $ H $ with at most one vertex using the fifth color, given any 5-coloring of  $ G - V(H) $.

The coloring strategy is as follows: For a given coloring of  $ G-V(H) $, let  $ U_{5} $ be the set of vertices in  $ G-V(H) $ with the fifth color.

1. Find the first vertex  $ v_{i} $ in the trial sequence that  $ v_{i} $ is not adjacent to any vertex in  $ U_{5} $.

2. If such a vertex $v_{i}$ is found, color it with the fifth color. The proof of reducibility requires showing that the remaining $H-v_{i}$ is 0-reducible (and thus 4-colorable), considering that for every $j<i$, the vertex $v_{j}$ has its degree effectively lowered by its adjacency to at least one vertex in $U_{5}$.

3. If all vertices  $ v_1, \cdots, v_k $ are adjacent to a vertex in  $ U_5 $, H as a whole must be 0-reducible (and 4-colorable) after the degrees are lowered by the removal of vertices in  $ U_5 $.

To conclude, we introduce one lemma that directly follows from the definition of 0 and 1/6-reducibility.

Lemma 3.3. Let there exist two isomorphic graphs  $ H $ and  $ H' $ such that  $ d_G(v) \leq d_G(v') $ for every corresponding vertex pair  $ v \in V_H, v' \in V_{H'} $. Then, if the configuration  $ (H', d_G|_{V_H'}, \Pi_{H'}) $ is 0 or 1/6-reducible, the configuration  $ (H, d_G|_{V_H}, \Pi_H) $ is also 0 or 1/6-reducible, respectively.

### 3.1 List of 0, 1/6-reducible configurations

We now prove the reducibility of several configurations.

The first lemma is for 0-reducibility and is trivial.

Lemma 3.4. Let  $ H = (\{v\}, \varnothing) $ be a singleton vertex of degree at most four. Then,  $ (H, d_G) $ is 0-reducible.

For the upcoming 1/6-reducible configurations, we provide a figure for each and every configuration. The images are equipped with the information of the trial sequence, labeled with parenthetical numbers. ((1), (2), etc.)

Lemma 3.5. Let H be a graph containing 6 vertices $v_{1},\cdots,v_{6}$ such that $v_{1},\cdots,v_{5}$ induces a 5-cycle and $v_{6}$ is adjacent to all of $v_{1},\cdots,v_{5}$. Let $d_{G}(v_{6})=5$, and the multiset $\{d_{G}(v_{1}),\cdots,d_{G}(v_{5})\}$ equals to $\{6,6,6,7,8\}$. Then, $(H,d_{G})$ is 1/6-reducible.

Proof. By rotation and inversion symmetry, we only need to check for the following two cases: when the degree 8 vertex and the degree 7 vertex are adjacent, and when they are separated by a degree 6 vertex (both cases drawn in Figure 5). The case where they are separated is exactly the example we have shown in the Preliminaries in Figures 2 and 4. The case where the two vertices are adjacent can be proved similarly, by using the trial sequence  $ v_1, v_2, v_3, v_6 $, where  $ d_G(v_1) = 8, d_G(v_2) = 7, d_G(v_6) = 5 $, and  $ v_3 $ is any vertex of degree 6.  $ \square $

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//3b544346-8f8f-4e62-a890-4713d84798f3/markdown_2/imgs/img_in_image_box_459_549_577_661.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A02Z%2F-1%2F%2Fbfc73e8fe4ff39de618f15acc0d518f76a9882ce8f54b2de5fc5f6fc3372d7bd" alt="Image" width="9%" /></div>


<div style="text-align: center;"><div style="text-align: center;">(2)</div> </div>


<div style="text-align: center;"><div style="text-align: center;">(3)</div> </div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//3b544346-8f8f-4e62-a890-4713d84798f3/markdown_2/imgs/img_in_image_box_642_551_758_664.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A02Z%2F-1%2F%2F17905b738644eaf4ae3e4364255753c51f9246c24e722e72c8c04ae101cf1b23" alt="Image" width="9%" /></div>


<div style="text-align: center;"><div style="text-align: center;">(3)</div> </div>


<div style="text-align: center;"><div style="text-align: center;">(2)</div> </div>


<div style="text-align: center;"><div style="text-align: center;">Figure 5: The two cases to consider in Theorem 3.5.</div> </div>


Lemma 3.6. Let $H$ be a graph that consists of 6 vertices $v_1, \cdots, v_6$ such that $d_G(v_1) = 7$, $d_G(v_2) = 8$, $d_G(v_3), \cdots, d_G(v_6) = 5$, and $v_2, \cdots, v_6$ are all neighbors of $v_1$. Additionally, let $v_3, v_4$ be neighbors of $v_2$. Then, $H$ is 1/6-reducible.

Proof. By Theorem 2.1, the overall structure of the configuration is one of the graphs drawn in Figure 6. In either one of these cases, 1/6-reducibility can be shown by the trial sequence  $ v_2, v_1, v_i $ (where  $ v_i $ is one of the vertices of degree 5 adjacent to another vertex of degree 5 in H).

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//3b544346-8f8f-4e62-a890-4713d84798f3/markdown_2/imgs/img_in_image_box_386_997_838_1143.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A02Z%2F-1%2F%2Fbd0a065a39ab2b4a7cfd202b19fd486c3c96d4429751af2275e713775140d443" alt="Image" width="36%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 6: The four cases to consider in Theorem 3.6.</div> </div>


Lemma 3.7. Let  $ H $ be a graph that consists of 6 vertices  $ v_1, \cdots, v_6 $, such that  $ v_1 $ is adjacent to all of  $ v_2, \cdots, v_5 $,  $ v_2 v_3 v_4 v_5 $ is a path of order four, and  $ v_6 $ is connected in such a way that  $ \mathcal{H} = (H, d_G, \Pi) $ is one of the three configurations drawn in Figure 7. Then,  $ \mathcal{H} $ is 1/6-reducible.

Proof. We can show each of its reducibility by the trial sequence  $ v_{6}, v_{1}, v_{2} $.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//3b544346-8f8f-4e62-a890-4713d84798f3/markdown_3/imgs/img_in_image_box_429_150_795_286.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A02Z%2F-1%2F%2Fdf58433a30f45e7a37c56bee1c596d96d3ded22dc9293a1a6272fd109f1cbb1f" alt="Image" width="29%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 7: The three cases to consider in Theorem 3.7. (Note that  $ d_{G}(v_{6}) = 7 $ in the left and right cases, whereas  $ d_{G}(v_{6}) = 6 $ in the center case.)</div> </div>


Lemma 3.8. The four configurations depicted in Figure 8 are 1/6-reducible.

Proof. Every configuration has a trial sequence of length 3, starting from the degree 7 vertex, followed by a degree 6 vertex adjacent to the previous degree 7 vertex (if there are multiple, whichever is fine), and finally the degree 5 vertex adjacent to the previous two vertices. □

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//3b544346-8f8f-4e62-a890-4713d84798f3/markdown_3/imgs/img_in_image_box_368_568_853_696.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A02Z%2F-1%2F%2Fabf159ad63cb0f06449b1a72827393604def1aa8bc1c89940e14233f34d1b03e" alt="Image" width="39%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 8: The four cases to consider in Theorem 3.8.</div> </div>


Lemma 3.9. The two configurations depicted in Figure 9 are 1/6-reducible.

Proof. Both of the configurations have trial sequences of length two, consisting of a degree 6 vertex followed by a degree 5 vertex.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//3b544346-8f8f-4e62-a890-4713d84798f3/markdown_3/imgs/img_in_image_box_471_916_753_998.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A02Z%2F-1%2F%2Fd4362b7f2e701ee52007b651bed160c9f76b0026808cad67e538878227ec5328" alt="Image" width="23%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 9: The two cases to consider in Theorem 3.9.</div> </div>


### 3.2 Virtually 1/6-reducible configurations

We finally introduce a class of configurations that are technically not 1/6-reducible, but have a coloring scheme that is almost identical to the strategy we use in 1/6-reducible configurations. We say that they are virtually 1/6-reducible and treat them as reducible configurations. We explain their definition along with the proof of the following lemma.

Lemma 3.10. Let  $ d \geq 8 $ be an integer and let H be a graph that consists of  $ d - 2 $ vertices v and  $ v_1, \cdots, v_{d-3} $ such that v is adjacent to all of  $ v_1, \cdots, v_{d-3} $. Assume  $ d_G(v) = d $ and  $ d_G(v_i) = 5 $ for all  $ i = 1, \cdots, d-3 $. Then, there is a way to color the vertices in H with at most one vertex assigned the fifth color, given a precoloring of G - H, where  $ \mathcal{H} = (H, d_G, \Pi_H) $ appears in G.

Proof. Let us name the neighbors of $v$ as $u_0, u_1, \cdots, u_{d-1}$ (ordered counterclockwise), indexed with $i \in \mathbb{Z}/d\mathbb{Z}$. Since the edge $u_i u_{i+1}$ exists for every $i$ in $G$, there are at most three connected components in $H - v$. The connected components can be expressed as a range over the cycle $u_0 u_1 \cdots u_{d-1}$, separated by $u_i, u_j, u_k \notin V(H)$.

We now provide the coloring scheme. Assume that $G - V(H)$ is already colored. We first try to color $v$ with the fifth color, if none of $u_i, u_j, u_k$ are colored with the fifth color. After this, $d_{G-v}(v_i) = 4$ for all $v_i \in V(H)$, so $(H - v, d_{G-v})$ is 0-reducible.

If one of $u_{i}, u_{j}, u_{k}$ is colored with the fifth-color, we use a backup plan. Fix $u_{i}$ as the vertex with the fifth color without loss of generality. We consider the following three cases (See Figure 10 for a visualization.).

- When $H - v$ is connected: Let us select some $v' \in V(H - v)$. The configuration $(H - v', d_{G-v'-u_i})$ is 0-reducible, since the removal of $v'$ will allow all vertices of degree 5 to be deleted sequentially. Note that if we cannot color $v'$ with the fifth-color, then $v'$ also becomes degree four, and hence we can delete all the vertices of degree five.

- When  $ H - v $ has two connected components: At least one of them must be adjacent to  $ u_i $, which we call  $ H_1 $. Let the other connected component be called  $ H' $. Then, by selecting some  $ v' \in V(H') $, the configuration  $ (H - v', d_{G-v' - u_i}) $ is 0-reducible, since the vertices in  $ H_1 $ will be deleted due to  $ u_i $ being removed, and the removal of  $ v' $ will allow all vertices in  $ H' $ to be deleted sequentially. Again, if we cannot select such a vertex to give the fifth-color, we can also delete all the vertices in  $ H' $.

- When  $ H - v $ has three connected components: At least two of them must be adjacent to  $ u_i $, which we call  $ H_1, H_2 $. Let the third connected component be called  $ H' $. Then, by selecting some  $ v' \in V(H') $, the configuration  $ (H - v', d_{G-v'-u_i}) $ is 0-reducible, since the vertices in  $ H_1 $ and  $ H_2 $ will be deleted due to  $ u_i $ being removed, and the removal of  $ v' $ will allow all vertices in  $ H' $ to be deleted sequentially. Again, if we cannot select such a vertex to give the fifth-color, we can also delete all the vertices in  $ H' $.

Therefore, the vertices of H can be 5-colored with only one vertex assigned to the fifth color. □

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//59d96c3e-9468-48fc-8f0a-b67ca68ee550/markdown_0/imgs/img_in_image_box_311_1009_889_1201.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A00Z%2F-1%2F%2F3b3038c3d81f8a29889f34bea3c06847b405579bd5ccbb8ccf41500c9403a599" alt="Image" width="47%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 10: The examples for the three cases for when d = 8.</div> </div>


## 4 Discharging

### 4.1 Discharging rule

We now apply the discharging method to prove that one reducible configuration appears in any given planar (triangulation) graph G.

We initially assign a value called the charge to every vertex  $ v \in G $, equal to  $ 6 - d_G(v) $. Then, for every vertex v and its neighbor u, we send  $ c(v, u) $ charge from v to u. The value of  $ c(v, u) $ is determined by the discharging rule defined as follows and depicted in Figure 11. (We denote  $ N_d(v) $ as the set of neighbors of v of degree exactly d.)

Rule A: When  $ d_G(v) = 5 $ and  $ d_G(u) \geq 7 $,

 $$ c(v,u):=\left\{\begin{aligned}&1/3&(d_{G}(u)=7)\\ &1/2&(d_{G}(u)=8)\\ &\max(1/3,r(v)/|N_{9+}(v)|)&(d_{G}(u)\geq9)\end{aligned}\right. $$ 

Here,  $ r(v) $ is the remaining charge of v after distributing charges to neighbors of degree 8 or less, which equates to  $ 1 - |N_7(v)| \times 1/3 - |N_8(v)| \times 1/2 $ ( $ N_{9+}(v) $ is the set of neighbors of v of degree 9 or above).

Rule B: When  $ d_{G}(v)=7 $, and  $ \left|N_{5}(v)\right|=4 $.

– If the neighbors of $v$ in $N_{5}(v)$ do not form a path: $c(v, u) = 1/3$ if $u \in N_{9+}(v)$ and $u$ is adjacent to two vertices in $N_{5}(v)$.

– If the neighbors of v in  $ N_{5}(v) $ do form a path:  $ c(v, u) = 1/6 $ if u is the endpoint of the path.

• Otherwise,  $ c(v, u) = 0 $.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//59d96c3e-9468-48fc-8f0a-b67ca68ee550/markdown_1/imgs/img_in_image_box_459_911_749_1187.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A02Z%2F-1%2F%2F0168533764f3c22e2819001d50ea78bd4463a4d3f30f54c47d074e40f2638cb3" alt="Image" width="23%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 11: The subgraphs where positive charge is being sent. The three cases on the left correspond to Rule A, and the two cases on the right correspond to Rule B.</div> </div>


The final charge of each vertex v is equal to the following:

 $$ c(v)=(6-d_{G}(v))-\sum_{u\in N(v)}(c(v,u)-c(u,v)) $$ 

The summation of all the charges of the vertices $\sum_{v} c(v) = 6|V| - \sum_{v} d_{G}(v) = 6|V| - 2|E|$, which equals 12 by Euler's formula. (Note that the charge movements $-\sum_{u \in N(v)}(c(v, u) - c(u, v))$ cancel out when they are summed up over all the vertices.) Therefore, the following lemma holds.

Lemma 4.1. For any triangulation G, there is at least one vertex with  $ c(v) > 0 $.

### 4.2 Separating Cycle

In the following section, in order to prove the existence of a particular configuration  $ \mathcal{H} = (H, d_G, \Pi) $ in  $ G $, we typically find a set of  $ h = |V(H)| $ vertices  $ \{v_1, \cdots, v_h\} $, and check that the degree matches  $ d_G $, the local rotation matches  $ \Pi $, and the edges in between  $ v_1, \cdots, v_h $ comply with the structure of  $ H $.

We also need to check that the vertices  $ v_1, \cdots, v_h $ are distinct, that is, no two vertices  $ v_i $ and  $ v_j $ are actually the same. This is trivial when  $ H $ is of diameter 2, since an identified vertex with a path of order one or two between them implies that  $ G $ contains a loop or a multiple edge. On the other hand, when  $ v_i $ and  $ v_j $ that are of distance 3 in  $ H $ exist, we cannot say for sure that  $ v_i $ and  $ v_j $ are different, since separating 3-cycles are allowed in  $ G $.

Still, we can show that some degree constraints hold if such a 3-cycle exists.

Lemma 4.2. Let $u, v, w$ be three vertices in $G$ such that $uv, vw, wu \in E(G)$, but $uvw$ is not a facial cycle. Then, $d_G(u) + d_G(v) + d_G(w) \geq 18$, or a vertex of degree 3 exists in $G$.

Proof. Let us fix a connected component  $ G' $ in  $ G - \{u, v, w\} $. Let us denote the number of edges connecting u and a vertex in  $ G' $ as  $ n_u $, and let us define  $ n_v $ and  $ n_w $ likewise.

We now use the fact that $G$ is a triangulation and $G$ is simple. Suppose $n_u + n_v + n_w < 6$. The only cases where $G$ is simple are the following: $|V(G')| = 1$ where $n_u + n_v + n_w = 3$, or $|V(G')| = 2$ where $n_u + n_v + n_w = 5$. In either case, $G'$ contains a vertex of degree 3 in $G$.

We can prove this for both sides of the connected component of  $ G - \{u, v, w\} $. This sets a lower bound of the number of edges coming out of the three vertices, and the sum of the degrees of  $ u, v $, and  $ w $ is at least  $ 6 + 6 + 6 = 18 $.

Looking at all reducible configurations  $ \mathcal{H} = (H, d_G, \Pi) $ of diameter 3 or more which we use in our paper (Theorems 3.6 to 3.9), we can see that for all vertex pairs  $ v_i, v_j $ of distance exactly 3 in  $ H $, there exists a path  $ v_i u_1 u_2 v_j $ such that  $ \min\{d_G(v_i), d_G(v_j)\} + d_G(u_1) + d_G(u_2) < 18 $, and the edges  $ v_i u_1 $ and  $ u_2 u_1 $ are not consecutive in  $ \pi(u_1) $, and the edges  $ u_1 u_2 $ and  $ v_j u_2 $ are not consecutive in  $ \pi(u_2) $. This, along with Theorem 4.2, derives the following.

Lemma 4.3. Let $G$ be a triangulation of minimum degree 4 or more. Suppose that a reducible configuration $\mathcal{H} = (H, d_G, \Pi_H)$ defined in one of Theorems 3.5 to 3.10 exists in $G$ such that there is a graph $\text{homomorphism}$ (not necessarily a graph $\text{isomorphism}$) $\phi$ from $H$ to $(V = \{v_1, \cdots, v_k\}) \subset V(G), E \subset E(G)$ (satisfying the degree condition by $d_G$). Then, the $\text{homomorphism}$ $\phi$ is actually an $\text{isomorphism}$, i.e. $v_1, \cdots, v_k$ must be pairwise distinct, and $G[V]$ induces a graph that contains $H$ as a subgraph.

### 4.3 Unavoidability

Hereafter, we assume that $G$ is a minimal counterexample of Theorem 1.1, i.e. a triangulation with the smallest order that contradicts Theorem 1.1. Let a reducible configuration $\mathcal{H}$ be contained in

G. Then, the graph  $ G - V(H) $ (where H is the underlying graph of H) must be colorable with respect to Theorem 1.1 by the minimality of G. By reducibility of H, the vertices in H can also be colored; hence, a contradiction.

Therefore, there must be no reducible configuration in G.

Now, we will show the resulting charge $c(v) \leq 0$ for all $v \in V(G)$. (This contradicts Theorem 4.1, thus proving Theorem 1.1 by contradiction.) In the following proofs, let $v_0, v_1, \cdots, v_{d-1}$ ($d := d_G(v)$) be the neighbors of $v$, indexed with $\mathbb{Z}/d\mathbb{Z}$, such that $v_0 v_1 \cdots v_{d-1}$ forms a cycle ordered counterclockwise in $G$.

Hereafter, we divide the proof into five cases,  $ d_{G}(v) = 5, 6, 7, 8 $, and  $ 9+ $. In each case, we will show that v ends up with a non-positive charge when there is no reducible configuration in G. Note that, by Theorem 4.3, it suffices to find a vertex set having the same structure and degree count to ensure that it exists in G.

#### 4.3.1  $ d_{G}(v)=5 $

The vertex v initially has charge 1. First, by Rule A, v sends some charge to the neighboring vertices of degree 7 or more. Combining Theorems 3.3 and 3.5, at least one of the following is satisfied.

• One neighbor  $ v_i $ has  $ d_G(v_i) \geq 9 $.  $ v $ sends charge 1 to  $ v_i $.

• Two neighbors  $ v_i, v_j $ has  $ d_G(v_i) \geq 8, d_G(v_j) \geq 8 $.  $ v $ sends charge 1/2 or more to each of  $ v_i, v_j $.

• Three neighbors  $ v_i, v_j, v_k $ has  $ d_G(v_i) \geq 7 $,  $ d_G(v_j) \geq 7 $,  $ d_G(v_k) \geq 7 $. v sends charge 1/3 or more to each of  $ v_i, v_j, v_k $.

In either of these cases, v sends a total charge 1 or more to the neighboring vertices, resulting in a non-positive charge.

Next, by Rule B, v may receive 1/6 charge from some neighbors of degree 7. We now prove the following.

Lemma 4.4. Let v receive 1/6 charge by Rule B from a vertex  $ v_{i} $ of degree 7. Then, v has four neighbors (including  $ v_{i} $) of degree at least 7, in which at least two of them are of degree at least 8.

Proof. By Rule B, the four vertices of degree 5 neighboring $v_{i}$ are aligned in a path. Let this path be $u_{1}u_{2}u_{3}u_{4}$. Additionally, $v$ is the endpoint of this path (i.e., $v = u_{1}$). Since $v_{i}u_{1}u_{2} = v_{i}u_{2}$ is a facial triangle, $u_{2}$ is identical to $v_{i-1}$. (The positioning of each vertex is depicted in Figure 12.) The remaining three neighbors of $v$ are $v_{i+1}$, $v_{i+2}$, and $v_{i+3}$.

Now, if  $ d_{G}(v_{i+1}) \leq 7 $, the vertices  $ v_{i}, u_{1}, u_{2}, u_{3}, u_{4} $ along with  $ v_{i+1} $ constitute a 1/6-reducible configuration by Theorems 3.3 and 3.7. Similarly, if  $ d_{G}(v_{i+3}) \leq 7 $ or  $ d_{G}(v_{i+2}) \leq 6 $, the vertices  $ v_{i}, u_{1}, u_{2}, u_{3}, u_{4} $ along with  $ v_{i+3} $ or  $ v_{i+2} $ constitute a 1/6-reducible configuration, respectively.

Therefore, the three inequalities  $ d_{G}(v_{i+1}) \geq 8 $,  $ d_{G}(v_{i+3}) \geq 8 $, and  $ d_{G}(v_{i+2}) \geq 7 $ hold.

With Theorem 4.4, we know the lower bound of the degree of the surrounding vertices of a vertex $u_{1}$ sending 1/6 charge back to $v$, as shown in Figure 12. (By symmetry, both the endpoints of the paths of order four that consist of degree 5 are given 1/6 charge.) From this argument, one can confirm that $v$ sends out a net minimum of charge one, even after the 1/6 charge received from $v_{i}$, by giving out a total of $1/3 \times 4 = 4/3$ charge when Rule A is applied. Thus, $v$ ends up with a non-positive charge.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//9639098a-7983-4874-b38f-0f463b077dd8/markdown_0/imgs/img_in_image_box_314_171_913_466.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A41%3A00Z%2F-1%2F%2F33fb89b0f991c6ba5a32d1b4fa49bb4f9c16cac98efe61098bdb4442f9b224fe" alt="Image" width="48%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 12: A vertex of degree 7 surrounded by four vertices of degree 5, aligned in a path. Here, the overall charge movement (value of  $ c(u, v) - c(v, u) $) of all edges from the degree 5 vertices is shown by color, where red sends at least 1/3, orange sends 1/3, green sends at least 1/3, and blue sends 1/6. The vertex of degree 5 sends a minimum of  $ 1/6 + 1/6 + 1/3 + 1/3 = 1 $ charge, whereas the vertex of degree 7 receives  $ 1/6 + 1/3 + 1/3 + 1/6 = 1 $ charge.</div> </div>


#### 4.3.2  $ d_{G}(v)=6 $

The vertex v has an initial charge 0, and no charge is sent to v. Thus v ends up with charge 0.

#### 4.3.3  $ d_{G}(v)=7 $

The vertex $v$ has an initial charge -1. Recall that $N_{5}(v): = \{v_{i} \mid d_{G}(v_{i}) = 5\}$.

When  $ |N_5(v)| \leq 3 $, the total charge that will be sent from them is at most  $ 1/3 \times 3 = 1 $, resulting in a non-positive charge. On the other hand, by Theorems 3.3 and 3.6, when  $ |N_5(v)| \geq 5 $,  $ v $ along with the neighbors, will exhibit  $ 1/6 $-reducibility.

The remaining case is $|N_5(v)| = 4$, where the vertices in $N_5(v)$ send total charge $1/3 \times 4 = 4/3$. Suppose a vertex $u = v_i$ such that $d_G(v_{i-1}) = d_G(v_{i+1}) = 5$ exists. When $d_G(u) \leq 8$, by Theorems 3.3 and 3.6, the four vertices in $N_5(v)$ along with $v$ and $u$ consist of a 1/6-reducible configuration. When $d_G(u) \geq 9$, this vertex receives 1/3 charge, and the resulting charge of $v$ is exactly 0.

On the other hand, when no such $u$ exists, the induced graph $G[N_{5}(v)]$ must be a path, i.e. an $i$ with $N_{5}(v) = \{v_{i}, v_{i+1}, v_{i+2}, v_{i+3}\}$ exists. In this case, 1/6 charge is sent to each of $v_{i}$ and $v_{i+3}$, and the resulting charge of $v$ is exactly 0. (See the vertex of degree 7 in Figure 12.)

#### 4.3.4  $ d_{G}(v)=8 $

The vertex $v$ has an initial charge of $-2$. When there are four or fewer neighbors of degree 5, the total charge that will be sent from them is $1/2 \times 4 = 2$ or less, resulting in a non-positive charge. On the other hand, by Theorem 3.10 (with $d = 8$), when there are five or more neighbors of degree 5, $v$ along with the neighbors will exhibit 1/6-reducibility.

#### 4.3.5  $ d_{G}(v) \geq 9 $

First, let us prove some lemmas regarding the charges being sent to v. Looking back at the discharging rule, the following can be directly shown.

Lemma 4.5. v only receives charge from neighboring vertices of degree 5 or 7. The amount of charge from a vertex of degree 7 will always be 1/3 or 0, and the amount of charge from a vertex of degree 5 (let us call it u) can be determined by the following case analysis:

Let us remind that  $ N_{7+}(u) $ is the set of neighbors of u of degree at least 7. Then,

• If  $ N_{7+}(u) = \{v\} $, v receives 1 charge from u.

• If  $ N_{7+}(u) = \{v, v'\} $ and  $ d_G(v') = 7 $,  $ v $ receives 2/3 charge from  $ u $.

• If  $ N_{7+}(u) = \{v, v'\} $ and  $ d_G(v') \geq 8 $,  $ v $ receives 1/2 charge from  $ u $.

- Otherwise, v receives no more than 1/3 charge from u.

We also prove the following.

Lemma 4.6. When v receives 1/3 charge from a vertex  $ v_{i} $ of degree 7,  $ v_{i-1} $ and  $ v_{i+1} $ must both be of degree 5, and they each only send at most 1/3 charge to v.

Proof. The fact that  $ v_{i-1} $ and  $ v_{i+1} $ are of degree 5 directly follows from the statement of Rule B. If  $ v_{i-1} $ sends more than 1/3 charge, this means  $ v_{i-1} $ has only two neighbors of degree at least 7, by Theorem 4.5. The other three neighbors of degree at most 6 are aligned in such a way that it matches the rightmost configuration depicted in Figure 8, in which the reducibility is proved in Theorem 3.8. Therefore, for no reducible configuration to appear,  $ v_{i-1} $ can only send charge at most 1/3. By symmetry, the same is true for  $ v_{i+1} $.  $ \square $

Let the number of vertices of degree 5 neighboring v be m. If  $ m \leq d_G(v) - 6 $, even if all of the vertices of degree 5 send charge 1, which is the maximum charge possible by Theorem 4.5, the resulting charge of v will be 0, a non-positive charge. (Some vertices of degree 7 may send charge too, but it hinders neighboring vertices from sending large charge by Theorem 4.6, thus resulting in the overall charge sent to v even smaller.) On the other hand, if  $ m \geq d_G(v) - 3 $, the vertices of degree 5 along with v produce a 1/6-reducible configuration.

Therefore, the only cases to consider are when m = d_{G}(v) - 5 and m = d_{G}(v) - 4.

Now, let us denote the amount of charge sent from  $ v_i $ to  $ v $ as  $ c_i := c(v_i, v) - c(v, v_i) $, indexed with  $ i \in \mathbb{Z}/d_G(v)\mathbb{Z} $.

Lemma 4.7. If  $ v_i $ and  $ v_{i+2} $ are both of degree 5,  $ c_i + c_{i+2} \leq 1 $.

Proof. By Theorems 3.3 and 3.8, if  $ 2/3 \leq c_i \leq 1 $ and  $ d_G(v_{i+2}) = 5 $, we have a reducible configuration. Therefore,  $ c_i \leq 1/2 $, and by symmetry,  $ c_{i+2} \leq 1/2 $ too. Therefore, the lemma holds.

We can use Theorem 4.7 (along with Theorem 4.6) to bound the amount of charge that $v$ is receiving, $\sum_{i} c_{i}$. Notably, for $m = d_{G}(v) - 5$, it suffices to find one pair of vertices $v_{i}$ and $v_{i+2}$ that are both of degree 5, and for $m = d_{G}(v) - 4$, it suffices to find two disjoint pairs of vertices $v_{i}$, $v_{i+2}$, and $v_{j}$, $v_{j+2}$ that are all of degree 5.

From here, we provide a proof specialized for  $ d_{G}(v) = 9 $, and a general proof for all  $ d_{G}(v) \geq 10 $.

(a) When  $ d_{G}(v) = 9, m = d_{G}(v) - 5 = 4 $: We can assume no i exists such that  $ v_{i} $ and  $ v_{i+2} $ are both of degree 5. This means that no two neighboring vertices in the cyclic permutation  $ \pi_{9} = (v_{0}, v_{2}, v_{4}, v_{6}, v_{8}, v_{1}, v_{3}, v_{5}, v_{7}) $ are both of degree 5. Excluding rotational symmetry, the only solution is when  $ v_{0}, v_{4}, v_{8}, v_{3} $ are the four vertices. Even then, two of the four vertices must send charge 1 for the sum to exceed 3. However, by Theorem 3.9,  $ c_{0} + c_{8} \leq 4/3 $ and  $ c_{3} + c_{4} \leq 4/3 $. As a result, the total charge does not exceed 3.

(b) When  $ d_{G}(v) = 9 $,  $ m = d_{G}(v) - 4 = 5 $: We can assume no i, j exists such that the four distinct vertices  $ v_{i} $,  $ v_{i+2} $,  $ v_{j} $, and  $ v_{j+2} $ are all of degree 5. Looking again at the cyclic permutation  $ \pi_{9} = (v_{0}, v_{2}, v_{4}, v_{6}, v_{8}, v_{1}, v_{3}, v_{5}, v_{7}) $, the only way to select 5 vertices with at most one neighboring pair in  $ \pi_{9} $ (excluding symmetry) is to select  $ \{v_{0}, v_{2}, v_{6}, v_{1}, v_{5}\} $. These five vertices, along with v, constitute a configuration that is similar to the configurations defined in Theorem 3.10, but having  $ d - 3 $ vertices instead of  $ d - 2 $ vertices. Still, we can say that this is (virtually) 1/6-reducible because the five vertices induce two connected components,  $ \{v_{0}, v_{1}, v_{2}\} $ and  $ \{v_{5}, v_{6}\} $, and this is the second case of the case analysis shown in Figure 10.

(c) When  $ d_{G}(v) \geq 10 $, m =  $ d_{G}(v) - 5 $: We use a similar method to case (a), by constructing a cyclic permutation and then selecting m elements from it so that no two elements are adjacent in the cyclic permutation. When  $ d_{G}(v) $ is odd, we have the cyclic permutation

 $$ \pi_{d_{G}(v)}=\left(v_{0},v_{2},\cdots,v_{d_{G}(v)-1},v_{1},v_{3},\cdots,v_{d_{G}(v)-2}\right) $$ 

and then selecting  $ m = d_G(v) - 5 $ elements without neighboring pairs in  $ \pi_{d_G(v)} $ is impossible given  $ d_G(v) \geq 11 $. When  $ d_G(v) $ is even, we need two cyclic permutations:

 $$ \pi_{d_{G}(v)}^{\mathrm{e v e n}}=\left(v_{0},v_{2},\cdots,v_{d_{G}(v)-2}\right) $$ 

 $$ \pi_{d_{G}(v)}^{\mathrm{o d d}}=(v_{1},v_{3},\cdots,v_{d_{G}(v)-1}) $$ 

This is equivalent to trying to select  $ d_G(v) - 5 $ vertices as a stable set from two cycles of length  $ d_G(v)/2 $, which is also impossible given that  $ d_G(v)/2 \geq 5 $.

(d) When  $ d_{G}(v) \geq 10 $, m =  $ d_{G}(v) - 4 $: We combine the techniques used in cases (b) and (c). That is, we select m vertices from  $ v_{d_{G}(v)} $ or  $ v_{d_{G}(v)}^{\text{odd}} $,  $ v_{d_{G}(v)}^{\text{even}} $, depending on the parity of  $ d_{G}(v) $, such that no two disjoint pairs of neighboring vertices exist. By simple proof using stable sets on cycles, we can also prove that such a selection is impossible.

In summary, v always ends up with a non-positive charge, and this completes the proof of Theorem 1.1. ☐

## 5 Algorithm

We are given a planar graph  $ G_{input} $. If the number of vertices is 3 or fewer, we return a trivial 3-coloring of the graph. If not, the first step is to fill in extra edges so that they become a triangulation. This can be done by finding an embedding of  $ G_{input} $, iterating over all faces of size 4 or larger, and inserting edges to triangulate the faces. The resulting graph G should be simple.

Next, we try to find a reducible configuration in $G$. We first check whether a vertex $v$ of degree at most 4 exists. If it does, the single vertex $v$ is 0-reducible, and after obtaining the coloring of $G-v$, we can color $v$ with one of the four colors. (See Theorem 3.1.)

If all vertices have degree at least 5, we now go on to search reducible configurations that we listed in Theorems 3.4 to 3.10. Since the local rotation of each vertex is fixed in a configuration, one can iterate over all vertices and their incident edges in $G$, map them to a certain vertex and edge in a configuration, and check whether the rest of the structure of the configuration matches with $G$. If the size of each configuration is constant-bounded, the whole process can be done in linear time. The exception to this is the infinite class of configurations described in Theorem 3.10, the vertex count being $d-2$ for each $d \geq 8$. For this, we have a workaround, by iterating over all vertices $v$ of degree at least 8, checking the degrees of the neighboring $d$ vertices, and finding whether all but at most 3 vertices have degree 5. Since the average degree $2|E|/|V|$ is constant bounded (less than 6), this iteration can be done in linear time as well.

We are guaranteed to find a 1/6-reducible configuration  $ \mathcal{H} $. Hereafter, we proceed to color the inner vertices by the method described in Theorem 3.2.

The running time of the algorithm  $ T(n) $ where n is the input size (proportional to  $ |V| $) can be described as  $ T(n) = O(n) + T(n-k) $ for  $ k \geq 1 $: we recursively call the coloring algorithm on a strictly smaller graph (size n-k, where the reducible configuration has k vertices), and we need  $ O(n) $ time to find a configuration and color its inner vertices. Therefore, the total running time  $ T(n) $ equates to  $ O(n^2) $.

## 6 Conclusion

This work opens several avenues for further research. The most immediate question is whether the bound of  $ k = 1/6 $ can be improved further, perhaps to  $ k = 1/7 $ or less. If we attempt to use “1/m-reducible” configurations (analogous to 1/6-reducible configurations), the graph size (at least m) will increase as  $ k = 1/m $ becomes smaller. Hence, it seems inevitable that both the complexity of the discharging rules and the reducible configuration sets will increase by a significant margin. In particular, since the configuration in Theorem 3.5 is no longer reducible for larger m, we likely would need additional rules to send charges to vertices of degree 6.

Another interesting problem will be to tackle a similar problem on the dual graph. The dual formulation of 4CT is that every 2-connected cubic planar graph is 3-edge-colorable [13], while the 4-edge-colorability is trivial by Vizing [15]. Therefore, the intermediate problem will be to find a 4-edge-coloring over a 2-connected cubic planar graph such that one color class has at most  $ k'|E| $ edges, where  $ k' < 1/4 $.

## Acknowledgements

The first author was supported by JSPS Kakenhi 22H05001, JST ASPIRE JPMJAP2302 and the Hirose Foundation Scholarship. The second author was supported by JSPS Kakenhi 22H05001, JSPS Kakenhi JP20A402 and JST ASPIRE JPMJAP2302. The third author was supported by JSPS Kakenhi 22H05001, JST ASPIRE JPMJAP2302, and JST SPRING JPMJSP2108.

## References

[1] M. O. Albertson. A lower bound for the independence number of a planar graph. Journal of Combinatorial Theory, Series B, 20(1):84–93, 1976.

[2] K. Appel and W. Haken. Every planar map is four colorable. I. Discharging. Illinois J. Math., 21(3):429–490, 1977.

[3] K. Appel, W. Haken, and J. Koch. Every planar map is four colorable. II. Reducibility. Illinois J. Math., 21(3):491–567, 1977.

[4] N. Chiba, T. Nishizeki, and N. Saito. A linear 5-coloring algorithm of planar graphs. Journal of Algorithms, 2(4):317–327, 1981.

[5] D. W. Cranston and L. Rabern. Planar graphs have independence ratio at least 3/13. The Electronic Journal of Combinatorics, pages P3–45, 2016.

[6] K. Edwards, D. P. Sanders, P. Seymour, and R. Thomas. Three-edge-colouring doublecross cubic graphs. Journal of Combinatorial Theory, Series B, 119:66–95, 2016.

[7] P. J. Heawood. Map color theorems. Quant. J. Math., 24:332–338, 1890.

[8] H. Heesch. Untersuchungen zum Vierfarbenproblem. B.I.-Hochschulskripten. Bibliographisches Institut, 1969.

[9] Y. Inoue, K. Kawarabayashi, A. Miyashita, B. Mohar, and T. Sonobe. Three-Edge-Coloring Projective Planar Cubic Graphs: A Generalization of the Four Color Theorem. In 2024 IEEE 65th Annual Symposium on Foundations of Computer Science (FOCS), pages 86–105, Los Alamitos, CA, USA, Oct. 2024. IEEE Computer Society.

[10] Y. Inoue, K. Kawarabayashi, A. Miyashita, B. Mohar, and T. Sonobe. Three-edge-coloring (Tait coloring) cubic graphs on the torus: A proof of Grünbaum's conjecture, 2025.

[11] B. Mohar and C. Thomassen. Graphs on surfaces. Johns Hopkins Studies in the Mathematical Sciences. Johns Hopkins University Press, Baltimore, MD, 2001.

[12] N. Robertson, D. Sanders, P. Seymour, and R. Thomas. The four-colour theorem. J. Combin. Theory Ser. B, 70(1):2–44, 1997.

[13] P. G. Tait. Note on a theorem in geometry of position. Trans. Roy. Soc. Edinburgh, 29:657–660, 1880.

[14] C. Thomassen. Every planar graph is 5-choosable. Journal of Combinatorial Theory, Series B, 62(1):180–181, 1994.

[15] V. G. Vizing. Critical graphs with given chromatic class (in Russian). Metody Discret. Analiz., 5:9–17, 1965.

