# Gold-medalist Performance in Solving Olympiad Geometry with AlphaGeometry2

Yuri Chervonyi$^{1,\diamond}$, Trieu H. Trinh$^{1,\diamond}$, Miroslav Olšák$^{1,2}$, Xiaomeng Yang$^{1,2}$, Hoang Nguyen$^{1,3}$, Marcelo Menegali$^{1}$, Junehyuk Jung$^{1,4}$, Junsu Kim$^{1,5}$, Vikas Verma$^{1}$, Quoc V. Le$^{1}$ and Thang Luong$^{1,\diamond}$

$^{1}$Google DeepMind, $^{2}$University of Cambridge, $^{3}$Georgia Institute of Technology, $^{4}$Brown University, $^{5}$Seoul National University

This work was conducted entirely at Google DeepMind by all authors.

We present AlphaGeometry2 (AG2), a significantly improved version of AlphaGeometry introduced in (Trinh et al., 2024), which has now surpassed an average gold medalist in solving Olympiad geometry problems. To achieve this, we first extend the original AlphaGeometry language to tackle problems involving movements of objects, and problems containing linear equations of angles, ratios, and distances. This, together with support for non-constructive problems, has markedly improved the coverage rate of the AlphaGeometry language on International Math Olympiads (IMO) 2000-2024 geometry problems from 66% to 88%. The search process of AG2 has also been greatly improved through the use of Gemini architecture for better language modeling, and a novel knowledge-sharing mechanism that enables effective communication between search trees. Together with further enhancements to the symbolic engine and synthetic data generation, we have significantly boosted the overall solving rate of AG to 84% on all geometry problems over the last 25 years, compared to 54% previously. AG2 was also part of the system that achieved the silver-medal standard at IMO 2024 https://deepmind.google/blog/ai-solves-imo-problems-at-silver-medal-level/. Finally, we report progress towards using AG2 as a part of a fully automated system that reliably solves geometry problems from natural language input. Code: https://github.com/google-deepmind/alphageometry2.

Keywords: Mathematics, theorem proving, language models, search.

## Contents

1 Introduction 2    
2 More general domain language 4    
3 Stronger and faster symbolic engine 5    
3.1 Handling double points 6    
3.2 Faster algorithm 6    
3.3 Faster implementation 7    
4 Better synthetic training data 7    
5 Novel search algorithm 9    
6 Better language model 11

6.1 Training setup ..... 11    
6.2 Inference setup ..... 13    
7 Results ..... 13    
8 Conclusions and Future Work ..... 15    
A Related work ..... 20    
B Fine-tuning of math specialized language models on AG data ..... 21    
C Multi-modal ..... 22    
D Featured AlphaGeometry2 solutions ..... 23    
E Additional evaluation on the hardest IMO shortlist problems ..... 28    
F Towards generating full proofs with a language model ..... 28    
G Automated problem formalization and diagram generation ..... 29    
H Inequality rules ..... 32    
H.1 Definitions ..... 32    
H.2 How to write some of the common geometric inequality statements using  $ \omega $ ..... 32    
H.3 Trivial rules ..... 32    
H.4 Rules for relating  $ \omega $ and  $ \eta $ ..... 32    
H.5 Basic rules using P in polygon ..... 32    
H.6 Basic rules using “ $ \in O $” and “ $ \notin O $” ..... 33    
H.7 Acute and obtuse angles ..... 33    
H.8 Some inequalities ..... 33    
H.9 General  $ \omega $ and  $ \eta $ deduction rules ..... 34

## 1. Introduction

Advancing reasoning capabilities of artificial intelligence (AI) systems, especially in tackling complex mathematical problems, has been a decade-long holy grail of AI research. Even with the rapid developments of large language models, most systems until now still struggle with the fundamental understanding of geometric objects (e.g., points, lines, circles) and their interactions. This had motivated our previous work, AlphaGeometry (Trinh et al., 2024), a neuro-symbolic system capable of solving Euclidean geometry problems at the Olympiad level. Specifically, AlphaGeometry (AG1) combines the power of a neural language model, that is creative in suggesting insights for tackling

challenging problems, with a symbolic engine, that uses a formal language to describe geometric constructs and deduction rules to reliably derive new properties. Trained on 100M synthetically generated examples of diverse levels of complexity, AG1 was able to solve geometry problems at the level of the International Mathematical Olympiad (IMO), a prestigious competition for the world's brightest high-school mathematicians.

Broadly speaking, there are two main approaches for automatically solving geometry problems. The first group is about bashing the geometry problems algebraically with Wu's method (Chou, 1985; Wu, 2008), Area method (Chou et al., 1993, 1994), or Gröbner bases (Kapur, 1986a,b). The second group, on the other hand, relies on synthetic techniques, such as Deduction database (Chou et al., 2000), or Full angle method (Chou et al., 1996). AG1 uses the latter, as a more human-like approach suitable for transferring the research knowledge to other domains. The neuro-symbolic system that AG1 employed has demonstrated a significant step towards mastering the domain of Euclidean geometry. However, despite its success, AG1 exhibited limitations in several key areas. Its performance was constrained by the scope of its domain-specific language, the efficiency of the symbolic engine, and the capacity of the initial language model. As a result, when considering all the recent IMO geometry problems from the year 2000 until now, AG1 can only achieve a solving rate of 54%.

This paper introduces AlphaGeometry2 (AG2), a substantial upgrade that addresses the aforementioned limitations and significantly enhances performance. First, we expand the domain language to encompass a wider range of geometric concepts, including locus theorems with moving constructs and linear equations of angles, ratios, and distances. We also introduce a significantly faster and more robust symbolic engine, incorporating optimizations such as a reduced rule set and enhanced handling of double points. AG2 leverages a more powerful language model based on Gemini (Gemini Team, 2024) and trained on an order of magnitude larger and more diverse dataset. To further improve performance, we develop a novel search algorithm, Shared Knowledge Ensemble of Search Trees (SKEST), that explores a broader range of auxiliary construction strategies and employs a knowledge-sharing mechanism to expand and accelerate the search process. Finally, we make progress towards building a fully automated and reliable system that solves geometry problems in natural language. To do this we utilize Gemini to translate problems from natural language into the AlphaGeometry language and implement a new automated diagram generation algorithm.

These enhancements culminate in a substantial improvement in performance. Specifically, AG2 achieves a new state-of-the-art solving rate of 84% on all IMO geometry problems from 2000 to 2024, compared to 54% achieved in AG1. This demonstrates a significant leap forward in AI's ability to tackle challenging mathematical reasoning tasks, surpassing an average IMO gold medalist. In summary, the key improvements in AlphaGeometry2 include:

• Expanded domain language: covering locus-type theorems of moving objects, linear equations of angles/ratios/distances, and non-constructive problem statements.

- Stronger and faster symbolic engine: introducing an optimized rule set, better handling of double points, and a two-order-of-magnitude faster implementation in C++.

- Enhanced Language Model: leveraging the Gemini architecture, trained on an order of magnitude larger and more diverse dataset.

• Advanced Novel Search Algorithm: introducing Shared Knowledge Ensemble of Search Trees (SKEST) that enables utilizing multiple search trees with knowledge sharing.

For related work and a discussion on how the AlphaGeometry2 positions among other systems reported in the literature, we refer the readers to Appendix A.

## 2. More general domain language

First introduced in (Trinh et al., 2024), AG1 uses a simple domain-specific language that consists of nine basic “predicates” listed in Table 1. While these predicates are sufficient to cover 66% of all geometry problems for 2000-2024 IMO, AG1 language does not allow talking about linear equations, movements of points/lines/circles or common computational problems such as “Find the angle …” (e.g., IMO 2009 P4). Below, we explain how AG2 addresses these and other challenges.



<table border=1 style='margin: auto; word-wrap: break-word;'><tr><td style='text-align: center; word-wrap: break-word;'>Name</td><td style='text-align: center; word-wrap: break-word;'>Meaning</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>cong  $ a^{b} $  $ c^{d} $</td><td style='text-align: center; word-wrap: break-word;'>$ AB = CD $</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>perp  $ a^{b} $  $ c^{d} $</td><td style='text-align: center; word-wrap: break-word;'>$ AB \perp CD $</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>para  $ a^{b} $  $ c^{d} $</td><td style='text-align: center; word-wrap: break-word;'>$ AB \parallel CD $</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>collab  $ c $</td><td style='text-align: center; word-wrap: break-word;'>A, B, C are collinear</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>cyclic  $ a^{b} $  $ c^{d} $</td><td style='text-align: center; word-wrap: break-word;'>A, B, C, D are concyclic points</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>eqangle  $ a^{b} $  $ c^{d} $defgh</td><td style='text-align: center; word-wrap: break-word;'>Directed angle between AB and CD is equal to the one between EF and GH</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>eqratio  $ a^{b} $  $ c^{d} $defgh</td><td style='text-align: center; word-wrap: break-word;'>$ AB/CD = EF/GH $</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>aconst  $ a^{b} $  $ c^{d} $x</td><td style='text-align: center; word-wrap: break-word;'>Angle between AB and CD is equal to x, where  $ x \in [0, 180) $</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>rconst  $ a^{b} $  $ c^{d} $y</td><td style='text-align: center; word-wrap: break-word;'>$ AB : CD = y $ where y is a constant</td></tr></table>

<div style="text-align: center;"><div style="text-align: center;">Table 1 | AG1 predicates.</div> </div>


First of all, AG2 adds two predicates to allow questions of type "Find x":

1. a compute a b c d means “Find the angle between AB and CD”.

2. rcompute a b c d means “Find the ratio AB/CD”.

In some geometry problems, including the one appearing at IMO 2024, there are linear equations of geometric quantities (angles, distances) that AG1 cannot capture. To express these notions, AG2 adds the following three predicates:

1.  $ \operatorname{distmeq} a1 \; b1 \; a2 \; b2 \ldots \; \text{an bn } t1 \; t2 \ldots \; \text{tn y means } t_1 \log(A_1 B_1) + t_2 \log(A_2 B_2) + \ldots + t_n \log(A_n B_n) + y = 0. $

2. distseq a1 b1 a2 b2  $ \ldots $ an bn t1 t2  $ \ldots $ tn means  $ t_1 A_1 B_1 + t_2 A_2 B_2 + \ldots + t_n A_n B_n = 0 $.

3.  $  \text{angeq a1 b1 a2 b2} \ldots \text{an bn t1 t2} \ldots \text{tn y means } t_1 d(A_1 B_1) + t_2 d(A_2 B_2) + \ldots + t_n d(A_n B_n) + y = 0  $ where  $  d(AB)  $ is the angle between the undirected line AB and the horizontal line.

Another category that was not supported in AG1, so-called locus problems, talk about movements of objects such as points, lines, and circles. AG2 captures this through a new predicate syntax. Table 2 lists 11 locus cases with the corresponding predicate and their syntax. Here we make use of one new token * to serve as the fixed-point placeholder.

Furthermore, in AG2 proofs, we include explicit predicates to represent diagram checks for topological/non-degeneracy conditions:

1. sameclock a b c d e f means the direction  $ A \to B \to C $ has the same clockwise direction to  $ D \to E \to F $.

2. novelap a b means A and B are distinct points.

3. lessthan a b c d means AB < CD, which is a statement used in the SSA triangle congruence theorem.



<table border=1 style='margin: auto; word-wrap: break-word;'><tr><td style='text-align: center; word-wrap: break-word;'>Case</td><td style='text-align: center; word-wrap: break-word;'>Name</td><td style='text-align: center; word-wrap: break-word;'>Subcase</td><td style='text-align: center; word-wrap: break-word;'>Syntax for question</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>1</td><td style='text-align: center; word-wrap: break-word;'>circle through fixed points</td><td style='text-align: center; word-wrap: break-word;'>circumcircle a b c</td><td style='text-align: center; word-wrap: break-word;'>? cyclic a b c * : X</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>2</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>center a radius b c</td><td style='text-align: center; word-wrap: break-word;'>? cong b c a * : X</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>3</td><td style='text-align: center; word-wrap: break-word;'>line through fixed points</td><td style='text-align: center; word-wrap: break-word;'>line a b</td><td style='text-align: center; word-wrap: break-word;'>? coll a b * : X</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>4</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>bline of a b</td><td style='text-align: center; word-wrap: break-word;'>? cong a * b * : X</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>5</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>pline of a b c</td><td style='text-align: center; word-wrap: break-word;'>? para b c a * : X</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>6</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>tline of a b c</td><td style='text-align: center; word-wrap: break-word;'>? perp b c a * : X</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>7</td><td style='text-align: center; word-wrap: break-word;'>point on fixed line</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>? coll a ** : X</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>8</td><td style='text-align: center; word-wrap: break-word;'>point on fixed circle</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>? cyclic a * * * : X</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>9</td><td style='text-align: center; word-wrap: break-word;'>fixed distance</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>? cong a b * * : X</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>10</td><td style='text-align: center; word-wrap: break-word;'>fixed direction</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>? para a b * * : X</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>11</td><td style='text-align: center; word-wrap: break-word;'>fixed angle</td><td style='text-align: center; word-wrap: break-word;'></td><td style='text-align: center; word-wrap: break-word;'>? eangle a b a c * * * * : X</td></tr></table>

<div style="text-align: center;"><div style="text-align: center;">Table 2 | The 11 types of locus-type statements, and their corresponding predicate syntax in the AG domain language.</div> </div>


AG2 can also prove points being non-distinct by introducing a new predicate, overlap a b (points A and B are overlapping points), where any predicate involving A can also be used for B and vice versa. During the deduction closure, overlapping points can be defined by being a center of the same circle; we therefore introduce another predicate cyclic_with_center to capture this scenario. Here, cyclic_with_center a1 a2  $ \ldots $ an x means  $ a_1 = a_2 = \cdots = a_x $ is the center of the circle that goes through  $ a_{x+1} \ldots a_n $ (in case x = 0, it is equivalent to cyclic).

Notice that, when describing a problem, AG1 uses at most 2 predicates to define a point, i.e. each point is defined as the intersection between at most two objects (line or circle). This limits AG1 to only constructive problems - problems where all points can be straightforwardly constructed by following their definition order and taking the intersection of two well-defined objects. In AG2, we relax this constraint to cover more problems where points can be defined by at least three predicates, making the diagram construction non-trivial. Our approach for automating this process is discussed in the next section.

All changes described in this section improve the AG domain language coverage from 66 to 88% on all 2000-2024 IMO geometry problems. The remaining 12% contain 3D geometry, inequalities, non-linear equations, and countably many points (i.e. problems that have n points where n is an arbitrary positive integer). All problems (covered and not covered) by AG1 and AG2 can be found on Figure 8. Not covered are referred to as "Not attempted".

## 3. Stronger and faster symbolic engine

A symbolic engine is a core component of AlphaGeometry. We call it DDAR, Deductive Database Arithmetic Reasoning. It is an algorithm to compute the deduction closure, i.e. the set of all deductible facts given a core set of initial facts. DDAR builds this deduction closure by following a fixed set of deduction rules, iteratively adding new facts into the deduction closure until no more can be added.

DDAR drives both the training data generation for our language model and the search for deduction steps during the test-time proof search. In both scenarios, speed is crucial. Faster data generation allows larger and more aggressive data filtering, while faster proof search enables more extensive search, which increases the likelihood of finding a solution within a given time budget.

There are three main DDAR improvements that will be discussed in the next three sections.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//277722ed-7443-40fe-acce-b2cea097dbe1/markdown_1/imgs/img_in_image_box_132_179_1026_491.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A57%3A45Z%2F-1%2F%2F307481e4c036a57b3201be6cd07fe445665a4a773c15114ae8c323077e6052f4" alt="Image" width="75%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 1 | Handling “double” points in AG2. It is hard to prove that the intersection of  $ a $,  $ b $ is on  $ \omega $. But if a language model suggests a construction  $ X' \in a \cap \omega $, then DDAR can prove the goal by proving  $ X' \in b $, and hence  $ X = X' $.</div> </div>


- Capability of handling double points.

• Faster algorithm.

• Faster implementation.

### 3.1. Handling double points

While re-implementing DDAR, we tried to keep approximately the same logical strength as the original algorithm, just a little stronger because of the implementation differences (for example Thales Theorem was replaced with a more general Central Angle Theorem). However, DDAR1 is missing one key feature, which is crucial for tackling hard problems: it is unable to accept two points with different names and the same coordinates.

For example, imagine a problem where we intersect two lines $a, b$ at a point $X$, and intend to prove that $X$ lies on a certain circle $\omega$. The most plausible approach might be via a reformulation — instead of proving that the intersection of $a, b$ is on $\omega$, we prove that the intersection of $a, \omega$ lies on $b$. This is equivalent, yet can be much easier to prove because we can move angles on the circle. For illustration see Figure 1. To do such “reformulation” of reasoning with double points, we proceed through the following 4 steps:

• Construct a new point  $ X' $ as the intersection of  $ a, \omega $ (we don't know yet that  $ X' $ coincides with X). This is an auxiliary construction that must be predicted by a language model.

• Prove that X lies on b.

• Since both X and  $ X' $ lie on both, a, b, we conclude  $ X = X' $.

• Consequently X lies on  $ \omega $.

### 3.2. Faster algorithm

The DDAR1 algorithm is processing a list of rules and tries to apply each rule to all combinations of points. This process involves a candidate searching step, whose time complexity is polynomial in the number of points, and a clause matching step, whose time complexity is exponential in the number of clauses per premise. In theory, the worst case for searching similar triangle candidates in AG1

is  $ O(N^{8}) $, which is one of the most time-consuming steps. The exponential clause matching step is another expensive step. To make the search more efficient, we take all essential rules and hard-code search for their application, which reduces the number of queries for the AR sub-engine to at most cubic. Furthermore, we discard the explicit rules for angles and distances (e.g., about perpendicular or parallel lines) – all such deductions happen automatically in the AR engine.

The two main time-consuming parts of DDAR are a search for similar triangles and a search for cyclic quadrilaterals. In AG2, we designed an improved DDAR2 algorithm. For similar triangles, we go through all triples of points, hash their “shape”, and detect a similar pair if the shape is recognized twice. For cyclic quadrilaterals, we go through all pairs (point X, segment AB), and hash the value of  $ (A, B, \angle AXB) $. If such a triple repeats, we get a cyclic quadrilateral. By the “value” of segment AB, or  $ \angle AXB $, we mean a symbolic normal form calculated by the AR-submodule. This submodule keeps track of known linear equations between angles, distances, and log-distances, understands its algebraic consequences, and can reduce any linear expression to its normal form.

### 3.3. Faster implementation

While the new algorithm already significantly accelerates DDAR, we make further speed improvements by implementing its core computation (Gaussian Elimination) in C++. The new C++ library, which is exported into Python via pybind11 (Jakob et al., 2017), is over 300 times faster than DDAR1. In order to benchmark the speed improvement, we select a set of 25 IMO problems that cannot be solved by DDAR (see Figure 8), and run the test 50 times on a machine with AMD EPYC 7B13 64-core CPU. While on average DDAR1 finishes its computations in 1179.57 ± 8.055 seconds, DDAR2 is much faster - finishing in 3.44711 ± 0.05476 seconds $ ^{1} $.

## 4. Better synthetic training data

Supplementing the symbolic engine with a language model was a key to AG1's success, bringing the solve rate from 14 (pure deduction proofs) to 25 out of 30 selected IMO problems (Trinh et al., 2024). This language model was trained on a large amount of algorithmically generated synthetic data. In AG2, we use the same procedure.

Similar to AG1, our synthetic data generation method starts by sampling a random diagram, and uses the symbolic engine to deduce all possible facts from it. For each of the deduced facts, a traceback algorithm is used to extract the corresponding premises, auxiliary points, and deduction steps that prove the fact. Our data generation method deliberately avoids the use of human-crafted problems as initial diagram seeds, and strictly starts from random diagrams. This design choice eliminates the risk of data contamination and allows for the exploration of theorem distributions that may extend beyond established human knowledge. This approach contrasts with methods like TongGeometry (Zhang et al., 2024), which rely on human expertise and existing problem diagrams to guide and filter data generation. In AG2, we keep using random diagrams as initial seeds and continue to push for better synthetic training data.

Larger, more complex diagrams and better data distribution. First of all, we scale up resources for data generation, and do more careful re-balancing of the data distribution. As demonstrated on Figure 2, compared to AG1, AG2:

• Explores random diagrams at twice the size, allowing for extracting much more complex

problems.

• Produces theorems at up to 2x more complex, i.e. number of points and premises.

• Produces up to 10x more complex proofs, i.e. 10x more proof steps.

- Has a more balanced data distribution between question types.

- Has a more balanced data distribution between problems with and without auxiliary points.

<div style="text-align: center;"><div style="text-align: center;">Problem size distribution in the training data</div> </div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//277722ed-7443-40fe-acce-b2cea097dbe1/markdown_3/imgs/img_in_chart_box_129_402_1057_791.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A57%3A47Z%2F-1%2F%2Fca41ea002335f9d7758c2b73fb9d0786501f63e01ea55eff03552df7027016dd" alt="Image" width="77%" /></div>


<div style="text-align: center;"><div style="text-align: center;">(a) AG2 includes more complicated/longer problems compared to AG1.</div> </div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//277722ed-7443-40fe-acce-b2cea097dbe1/markdown_3/imgs/img_in_chart_box_124_849_641_1226.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A57%3A47Z%2F-1%2F%2Ff1e289697579a5e61f7a67cde555c47ef69da5536e7b8bd5e908742b2b6512d1" alt="Image" width="43%" /></div>


<div style="text-align: center;"><div style="text-align: center;">(b) AG2 has a more balanced distribution of examples per question type.</div> </div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//277722ed-7443-40fe-acce-b2cea097dbe1/markdown_3/imgs/img_in_chart_box_736_873_1063_1182.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A57%3A47Z%2F-1%2F%2Fe2034d19b5b9a7101bf2692a682b23bbada9bd6e015f5f5756931042288b43bd" alt="Image" width="27%" /></div>


<div style="text-align: center;"><div style="text-align: center;">(c) AG2 has a much more balanced mix between proofs with auxiliary points and proofs without (50:50 in AG2 vs 9:91 in AG1).</div> </div>


<div style="text-align: center;"><div style="text-align: center;">Figure 2 | Training data distributions for AG2 compared to AG1.</div> </div>


More types of theorems. Besides generating theorems that prove classic statements such as “AB = CD”, AG2 data generating algorithm also produces problems of “locus” type, i.e. asserting statements such as “When X moves on line/circle Y, then Z moves on a fixed line/circle T”. Introduced in Section 2, these statements are not supported in the AG1 data generation algorithm, as there is no notion of

movement and movement dependency. In AG2, we record the movement dependency for each point X during random diagram generation through a function  $ P(.) $ with the following definition:

 $ P(A) $: the set of points that control the movements of A, where A is a point or a set of points, defined in a constructive problem statement. Two examples of P are presented in Table 3 and all cases where locus-type statements are detected are shown in Table 5.

 $$ \begin{array}{l|l}If&\mathrm{Then}\\ \hline a=midpoint\;b\;c,\;d=midpoint\;a\;c&P(d)=\{b,c\}\\ a=on\_line\;b\;c&P(a)=\{a,b,c\}\end{array} $$ 

Table 3 | Two examples of  $ P $. Top row: since  $ d $ is uniquely defined as the midpoint of  $ a $ and  $ c $, and  $ a $ is uniquely defined as the midpoint of  $ b $ and  $ c $, the source of movement for  $ d $ is  $ b $ and  $ c $. Second row: Since  $ a $ can be anywhere on line  $ bc $, a itself is also a part of its movement source.

Faster data generation algorithm. We also improved the speed of the data generation algorithm. Recall that in AG1, we first run deduction closure on random diagrams, and “traceback” to obtain the minimal problem and minimal proof that proves each fact in the closure. To obtain the minimal problem in AG1, we have to exhaustively remove different subsets of points from the problem and rerun DDAR to check provability. Such a search can find the subset with the smallest cardinality, however, as an exponential search, it is infeasible for a larger number of points. Therefore, we switched to a greedily discarding algorithm shown in Figure 3, which uses just a linear number of checks for whether a set of points suffices to prove the goal. The greedy algorithm is guaranteed to find a minimal set of points with respect to inclusion as long as the check is monotonic (if  $ A \subseteq B $, then check_provable(A)  $ \Rightarrow $ check_provable(B)). In reality, we also require the pruned set to remain closed under construction dependencies (so that we can still run a random construction). If we incorporate this condition into the check_provable predicate, it stops being monotonic. This difficulty can be fixed by processing the points via the algorithm from Figure 3 in a reverse-topological order (first points that do not depend on any other points, and last the initial points of the construction).

def prune_points(
    points : set[Point],
    check_provable: Callable[[set[Point]], bool]):
    pruned = set(points)
    for p in reverse_topological(points):
        if check_provable(pruned - {p}):
            pruned = pruned - {p}
    return

Figure 3 | Basic greedy algorithm to find a minimal set of points satisfying a monotonic predicate check.

## 5. Novel search algorithm

In AG1, we use a simple beam search to discover proofs. In AG2, we design a novel search algorithm, in which several differently configured beam searches are executed in parallel and are allowed to help each other through a knowledge sharing mechanism (see Figure 4). To improve the robustness

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//ce50e602-a4fc-49bd-af6f-25d5d6a62fb0/markdown_1/imgs/img_in_image_box_124_167_1063_1065.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A57%3A45Z%2F-1%2F%2F4e3c273ef7ab3cc705f50f01a4305019e2920dbd6dfdf3c264bad5d3c28328b2" alt="Image" width="78%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 4 | Overview of our search algorithm. We employ several different search trees which can share facts they proved via a special knowledge sharing mechanism.</div> </div>


of our system, we use multiple different language models for each search tree configuration. We call this search algorithm Shared Knowledge Ensemble of Search Trees (SKEST).

It works as follows. In each search tree, a node corresponds to one attempt at auxiliary construction followed by one attempt of the symbolic engine run. If the attempt succeeds, all search trees terminate. If the attempt fails, the node will write down the facts that the symbolic engine managed to prove into a shared facts database. These shared facts are filtered such that they are not the auxiliary point specific to the node itself, but only relevant to the original problem. This way, these facts can also be useful to the other nodes in the same search tree, and the nodes in different search trees. Below we list various types of search trees, which we employ to make sure different parts of the search space are explored effectively:

• “Classic” search tree: the same beam tree search used in AG1, where a language model is asked to produce one auxiliary point at each node.

- Tree predicting multiple auxiliary points at each node: a language model is allowed to produce as many auxiliary points as it wants at each tree node. Recall that this is possible because our LM is trained to produce full proofs, starting with auxiliary points and followed by the deduction steps $ ^{2} $. Note that even though we want our models to generate all necessary auxiliary points in one query, in practice, we observe the need to call the model multiple times given previously produced auxiliary points. Allowing the model to produce multiple auxiliary points accelerates finding a solution and effectively increases the tree search depth.

- Tree predicting different types of aux points uniformly. Recall that LM outputs for auxiliary points look like x00 a : cong a b c d (00) coll a e f (01), i.e. “construct point a such that a b = c d and a e f are collinear”. Typically, to predict aux points, we prompt the language model with the first token x00 and let it generate the rest. Here, instead, we prompt the LM with x00 a : cong, x00 a : coll, x00 a : cyclic, x00 a : perp, etc. to force uniform distribution across the first 4 tokens, and then let the LM generate the rest.

• Deep but narrow tree (e.g. beam size 64 and depth 10).

• Shallow but wide tree (e.g. beam size 512 and depth 4).

System design details. For proof search, we use TPUv4 to serve multiple replicas per model $ ^{3} $ and let different search trees within the same model to query the same server under their own search strategy. Besides running these search trees asynchronously, we also run the LM workers asynchronously with DDAR workers. The LM workers write down the content of the nodes they explored to a database, and the DDAR workers asynchronously pick up these nodes and attempt them. The DDAR workers coordinate between themselves to make sure they divide work equally. A single DDAR worker pool is shared across different problems (if multiple problems are solved at once), such that problems that got solved earlier release its own DDAR compute resources for the rest of the problems that are being solved.

## 6. Better language model

The final AG2 improvement is a new language model. In this section we discuss our new training and inference setups.

### 6.1. Training setup

AG1 language model, a custom transformer, was trained in an unsupervised fashion in two phases: training on problems with and without auxiliary constructions followed by training on only problems that contain auxiliary constructions. For AG2, we leverage the Gemini training pipeline and simplify training to just one phase: unsupervised learning on all data. Our new language model is a sparse mixture-of-expert Transformer-based model that builds on Gemini (Gemini Team, 2024) and is trained on AG2 data described in Section 4. We train multiple models of different sizes using three training setups:

1. Training from scratch with a custom tokenizer in the domain-specific language (AG1 setup).

2. Fine-tuning already pre-trained custom math specialized Gemini models in natural language (for more details see Appendix B).

3. Multimodal training from scratch with an additional image input - a diagram of the given geometry problem (for more details see Appendix C).

Apart from a large synthetic training set of around 300 million theorems, we create three evaluation sets:

1. Synthetic problem set with and without auxiliary points, “eval”.

2. Synthetic problem set with only auxiliary points, "eval_aux".

3. Special set of geometry problems from IMO 2000-2024 that have been solved by AlphaGeometry previously, "imo_eval".

All these sets contain full proofs, and we compute perplexity loss on them during training. Note, however, that these are only proxy metrics for two reasons. First, during inference (just like in AG1), we only use auxiliary points suggested by the language model, while the perplexity is computed on the entire proof. Second, there might be multiple ways to solve a given problem, but perplexity is computed for one particular solution. Just like in AG1, our main downstream metric is the solve rate on IMO problems, where the language model produces auxiliary points followed by a DDAR run via beam search described in section 5. These results will be discussed in Section 7.

We train our models with the largest possible batch size allowed by the hardware $ ^{4} $ using TPUv4. A learning rate schedule is a linear warm-up followed by the cosine anneal. Learning rate hyperparameters are determined from scaling laws. On Figure 5, we illustrate learning curves for different-sized Gemini models in terms of parameter count. As expected, increasing the model size decreases perplexity loss for train, eval and our special IMO evaluation set.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//ce50e602-a4fc-49bd-af6f-25d5d6a62fb0/markdown_3/imgs/img_in_chart_box_131_854_1060_1326.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A57%3A46Z%2F-1%2F%2F537c18babb20109d024920a6ac860c339ea5a34f0ceb73b08850fef1f5a19dac" alt="Image" width="78%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 5 | Learning curves for AlphaGeometry2 language models of different sizes in terms of parameter count (“m” - million, “B” - billion, for example, “3p3B” means a model with 3.3 billion parameters). Increasing the model size results in decreasing loss for train, eval and IMO evaluation sets.</div> </div>


### 6.2. Inference setup

A new problem is solved via the search algorithm described in section 5 with multiple search trees and multiple language models of different sizes. In contrast to AG1, we use top-k sampling with temperature  $ t = 1.0 $ and k = 32. Note that a high temperature and multiple samples are essential for solving IMO problems. With the greedy decoding  $ t = 0.0 $, k = 1, and no tree search, our models can solve only two problems out of 26 that require auxiliary constructions. Increasing the temperature to t = 1.0 and using k = 32 samples (without a search tree) allows our language models to solve 9 out of 26 problems. Lower temperatures t < 1.0 do not produce diverse enough auxiliary constructions (see Figure 6), while higher temperatures result in an increasing number LM outputs with a wrong domain language syntax.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//700e03b4-1758-4f38-8917-5567d43e7d24/markdown_0/imgs/img_in_chart_box_126_496_575_693.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A57%3A45Z%2F-1%2F%2F4613fe831894e656acbffe4fa6f44a0bdb2d24a40dadb4145fd768bca8683184" alt="Image" width="37%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 6 | Ratio of unique samples for various temperatures for top-k sampling.</div> </div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//700e03b4-1758-4f38-8917-5567d43e7d24/markdown_0/imgs/img_in_chart_box_614_482_1063_682.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A57%3A45Z%2F-1%2F%2F759c229bd6a0fe868b0ec39818ad6c367df92b7ad17448259c3e3bc2c37a9957" alt="Image" width="37%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 7 | Number of 2000-2024 IMO problems solved by one language model as a function of seen tokens during training.</div> </div>


The analysis string. In AG1, the interface between LM and DDAR is minimal: DDAR takes auxiliary constructions proposed by LM, and the LM stops proposing auxiliary constructions when DDAR succeeds in finding a solution. In AG2, we enrich this neuro-symbolic interface by letting the LM know about the deductions made by DDAR before proposing auxiliary constructions. Namely, we feed the following information into the LM:

-  $ S_{1} $: Set of facts deductible by DDAR given the original problem premises.

-  $ S_{2} $: Set of facts deductible by DDAR given the original problem premises and assuming the goal predicate is also true.

-  $ S_{3} $: Set of facts that is correct numerically (by inspecting the diagram).

Note that by definition,  $ S_1 \subset S_2 \subset S_3 $. Once these three sets are computed, we initialize and concatenate them into a string called analysis string, using our domain-specific language. This string is fed into the LM, together with the original problem statement as follows: <problem_statement> serialized( $ S_1 $) serialized( $ S_2 - S_1 $) serialized( $ S_3 - S_2 $). In contrast, the input to the AG1 LM is simply <problem_statement>.

## 7. Results

Our main downstream metric is the solve rate on IMO geometry problems. There are a total of 45 geometry problems in 2000-2024 IMO, which we translate into 50 AlphaGeometry problems (we call this set IMO-AG-50). Some problems are split into two due to the specifics of our formalization. Figure 8 demonstrates our main result: AlphaGeometry2 solves 42 out of 50 of all 2000-2024 IMO.

geometry problems, thus surpassing an average gold medallist for the first time $ ^{5} $. More details are presented in Table 4, which compares various AG2 configurations with other systems, such as AG1 (Trinh et al., 2024) and TongGeometry (Zhang et al., 2024). We also perform an additional evaluation on a new set of 30 hardest IMO shortlist problems, which are formalizable in the AG2 language, and which have never appeared at IMO. For these additional results, see Appendix E.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//700e03b4-1758-4f38-8917-5567d43e7d24/markdown_1/imgs/img_in_image_box_145_352_1047_796.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A57%3A46Z%2F-1%2F%2F31ff3ee2a69caf78bc64b57f50cb30e62c99f77ed7c7183c54debcae94a54a53" alt="Image" width="75%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 8 | AlphaGeometry2 results on all 2000-2024 IMO geometry problems. Problems are grouped together based on their status, and ordered chronologically within the groups.</div> </div>


On Figure 7, we present the IMO solve rate as a function of training time (seen tokens during training) for one language model coupled with DDAR via the "classical" tree search described in Section 5. Interestingly, AlphaGeometry2 can already solve 27 out of 50 problems after only 250 training steps with a batch size of 256, or around 200 million tokens $ ^{6} $. We also run ablation studies on how inference settings affect the overall performance (see Figure 9). For a single search tree, we find that the optimal configuration is a beam size of 128, a beam depth of 4, and 32 samples. More samples or a larger beam search do not help solve more problems.

Our geometry experts and IMO medalists consider many AlphaGeometry solutions to exhibit superhuman creativity. In Appendix D we provide several such examples with the detailed analysis. Out of the unsolved IMO problems, we have 2 attempted but not solved and 6 unformalizable problems. The unformalizable problems involve inequalities and variable number of points, which are currently not covered by the AlphaGeometry2 language. Two of the remaining unsolved IMO problems (IMO 2018 P6, IMO 2023 P6) involve advanced geometry problem-solving techniques such as inversion, projective geometry or radical axis, which are not implemented in our current DDAR. While such problems in theory can be solved without these techniques, such solutions would require longer inference time, longer proofs and more auxiliary constructions to make up for the lack of the aforementioned machinery in our current DDAR, which hinders AlphaGeometry's current



<table border=1 style='margin: auto; word-wrap: break-word;'><tr><td style='text-align: center; word-wrap: break-word;'>System description</td><td style='text-align: center; word-wrap: break-word;'>IMO-AG-50 solved</td><td style='text-align: center; word-wrap: break-word;'>IMO-AG-30 solved</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>OpenAI o1</td><td style='text-align: center; word-wrap: break-word;'>0</td><td style='text-align: center; word-wrap: break-word;'>0</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Gemini thinking</td><td style='text-align: center; word-wrap: break-word;'>0</td><td style='text-align: center; word-wrap: break-word;'>0</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>AG1 DDAR (Trinh et al., 2024)</td><td style='text-align: center; word-wrap: break-word;'>14</td><td style='text-align: center; word-wrap: break-word;'>14</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>AG2 DDAR</td><td style='text-align: center; word-wrap: break-word;'>16</td><td style='text-align: center; word-wrap: break-word;'>15</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>TongGeometry DD (Zhang et al., 2024)</td><td style='text-align: center; word-wrap: break-word;'>-</td><td style='text-align: center; word-wrap: break-word;'>18</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Average bronze medalist</td><td style='text-align: center; word-wrap: break-word;'>27.1</td><td style='text-align: center; word-wrap: break-word;'>19.3</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Wu with AG1 DDAR (Sinha et al., 2024)</td><td style='text-align: center; word-wrap: break-word;'>-</td><td style='text-align: center; word-wrap: break-word;'>21</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Average silver medalist</td><td style='text-align: center; word-wrap: break-word;'>33.9</td><td style='text-align: center; word-wrap: break-word;'>22.9</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>AG1 (Trinh et al., 2024)</td><td style='text-align: center; word-wrap: break-word;'>27</td><td style='text-align: center; word-wrap: break-word;'>25</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Average gold medalist</td><td style='text-align: center; word-wrap: break-word;'>40.9</td><td style='text-align: center; word-wrap: break-word;'>25.9</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>Wu + AG1 (Sinha et al., 2024)</td><td style='text-align: center; word-wrap: break-word;'>-</td><td style='text-align: center; word-wrap: break-word;'>27</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>TongGeometry w/o value (Zhang et al., 2024)</td><td style='text-align: center; word-wrap: break-word;'>-</td><td style='text-align: center; word-wrap: break-word;'>28</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>AG2 with AG1 setup (a single search tree)</td><td style='text-align: center; word-wrap: break-word;'>38</td><td style='text-align: center; word-wrap: break-word;'>28</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>TongGeometry full setting (Zhang et al., 2024)</td><td style='text-align: center; word-wrap: break-word;'>-</td><td style='text-align: center; word-wrap: break-word;'>30</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>AG2 full setting (multiple search trees)</td><td style='text-align: center; word-wrap: break-word;'>42</td><td style='text-align: center; word-wrap: break-word;'>30</td></tr></table>

<div style="text-align: center;"><div style="text-align: center;">Table 4 | Evaluation on IMO-AG-50 benchmark. IMO-AG-50 contains all IMO 2000-2024 geometry problems, while IMO-AG-30 introduced in (Trinh et al., 2024) contains only a subset formalizable in terms of the AG1 language.</div> </div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//700e03b4-1758-4f38-8917-5567d43e7d24/markdown_2/imgs/img_in_chart_box_129_755_459_1083.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A57%3A46Z%2F-1%2F%2F36e07956c4835e5d0e88944f6e12f6e4d0e6be26d572cb25bf32f9152b5ebb2a" alt="Image" width="27%" /></div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//700e03b4-1758-4f38-8917-5567d43e7d24/markdown_2/imgs/img_in_chart_box_488_736_760_1084.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A57%3A46Z%2F-1%2F%2Fb36cdcdf0d5a556d0d547ee87dc47f5f2ea16f5ba6a5c22eed724a08ff6820d4" alt="Image" width="22%" /></div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//700e03b4-1758-4f38-8917-5567d43e7d24/markdown_2/imgs/img_in_chart_box_790_766_1060_1081.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A57%3A46Z%2F-1%2F%2F07fce7acf1c7c1b3fe1a27862fe072e790aec3b5f94dfc0c9f2b59b0ffb737e3" alt="Image" width="22%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 9 | Number of 2000-2024 IMO geometry problems solved for different inference settings with one search tree. We start with beam size 512, beam depth 4, 32 samples and vary one of the parameters while keeping others fixed.</div> </div>


problem-solving capabilities.

## 8. Conclusions and Future Work

This paper introduced AlphaGeometry2, a significant upgrade to AlphaGeometry that addresses previous limitations and enhances performance in several key areas. AG2 incorporates a more powerful language model trained on a larger and more diverse dataset, a faster and more general symbolic engine, an expanded domain language, and a novel proof search algorithm. These improvements have resulted in a substantial leap in performance, with AG2 achieving an 84% solve rate on 2000-2024 IMO geometry problems, significantly improving upon the 54% solve rate achieved by its predecessor.

We also present several studies related to language models in general. First, in Appendix B we demonstrate that for AlphaGeometry neither a tokenizer, nor a domain language used to train the model, plays a decisive role. We obtained similar results for custom tokenizers with small vocabularies and the generic large Gemini tokenizer. Training in the domain-specific language achieves similar results compared to training in natural language. Second, in the same appendix, we compare training from scratch and fine-tuning language models pre-trained on math datasets. We find that despite training on the same AlphaGeometry dataset, these models learn slightly different skills, and combining them into our novel search algorithm, Shared Knowledge Ensemble of Search Trees, improves the overall solve rate. Third, in Appendix F, we show that our models are quite capable in generating not only auxiliary constructions, but also full proofs, demonstrating a potential for modern language models to operate without external tools, such as symbolic engines. Finally, in Appendix G we show that AlphaGeometry2 can be used to build a fully automated geometry problem-solving system that takes inputs in natural language and reliably outputs corresponding diagrams and full solutions without any hallucinations.

Despite achieving an impressive 84% solve rate on all 2000-2024 IMO geometry problems, there is still room for improvement. First, our domain language does not allow talking about variable number of points, non-linear equations, and problems involving inequalities, which must be addressed in order to fully "solve the Euclidean geometry". Extending AlphaGeometry to encompass these topics is a substantial undertaking that falls beyond the scope of this work. To illustrate the complexity involved, in Appendix H we present the list of inequality rules the symbolic engine would need to incorporate. Second, AG2 has not solved all IMO and IMOSL problems. We hypothesize that breaking problems into subproblems and applying Reinforcement learning approaches could close this gap.

## Code availability

Code for the Python implementation of the symbolic engine (DDAR2), along with multiple examples of proven IMO problems, will be shared at https://github.com/google-deepmind/alphageometry2. Code for training Gemini models is not provided because it uses internal Google infrastructure. Code for running the full tree search with multiple Gemini models is not provided because it relies on internal Google infrastructure and running many workers in parallel.

## Data availability

We share 27 IMO problems translated to the AlphaGeometry language along with their diagrams and solutions. They can be found in the file test.py within the provided repository.

## Acknowledgments

Special thanks to Dawsen Hwang, Edward Lockhart, and Steven Creech for contributions to the development of AlphaGeometry2. We would also like to thank Yifeng Lu, Henryk Michalewski, Ed Chi, David Silver, Pushmeet Kohli, and Demis Hassabis for their thoughtful discussions and support.

## References

H. Chae, S. Yoon, C. Y. Chun, G. Go, Y. Cho, G. Lee, and E. K. Ryu. Decomposing complex visual comprehension into atomic visual skills for vision language models. In The 4th Workshop on Mathematical Reasoning and AI at NeurIPS'24, 2024. URL https://openreview.net/forum?id=nFU4xCyoeO.

X. Chen, M. Lin, N. Schärli, and D. Zhou. Teaching large language models to self-debug. In The Twelfth International Conference on Learning Representations, 2024. URL https://openreview.net/forum?id=KuPixIqPiq.

S.-C. Chou. Proving and discovering geometry theorems using Wu's method. The University of Texas at Austin, 1985.

S.-C. Chou, X.-S. Gao, and J.-Z. Zhang. Automated production of traditional proofs for constructive geometry theorems. In [1993] Proceedings Eighth Annual IEEE Symposium on Logic in Computer Science, pages 48–56. IEEE, 1993.

S.-C. Chou, X. Gao, and J.-Z. Zhang. Machine proofs in geometry: Automated production of readable proofs for geometry theorems, volume 6. World Scientific, 1994.

S.-C. Chou, X.-S. Gao, and J.-Z. Zhang. Automated generation of readable proofs with geometric invariants: I. multiple and shortest proof generation. Journal of Automated Reasoning, 17(3): 325–347, 1996.

S.-C. Chou, X.-S. Gao, and J.-Z. Zhang. A deductive database approach to automated geometry theorem proving and discovering. Journal of Automated Reasoning, 25(3):219–246, 2000.

B. Deiseroth, M. Brack, P. Schramowski, K. Kersting, and S. Weinbach. T-free: Tokenizer-free generative llms via sparse representations for memory-efficient embeddings, 2024. URL https://arxiv.org/abs/2406.19223.

Gemini Team. Gemini 1.5: Unlocking multimodal understanding across millions of tokens of context. arXiv preprint arXiv:2403.05530, 2024.

Y. Hu, W. Shi, X. Fu, D. Roth, M. Ostendorf, L. Zettlemoyer, N. A. Smith, and R. Krishna. Visual sketchpad: Sketching as a visual chain of thought for multimodal language models. In NeurIPS 2024 Workshop on Behavioral Machine Learning, 2024. URL https://openreview.net/forum?id=prJ4bOGMSB.

J. Huang, X. Chen, S. Mishra, H. S. Zheng, A. W. Yu, X. Song, and D. Zhou. Large language models cannot self-correct reasoning yet. In The Twelfth International Conference on Learning Representations, 2024. URL https://openreview.net/forum?id=IkmD3fKBPQ.

W. Jakob, J. Rhinelander, and D. Moldovan. pybind11 – seamless operability between c++11 and python, 2017. https://github.com/pybind/pybind11.

P. Jha, P. Jana, P. Suresh, A. Arora, and V. Ganesh. Rlsf: Reinforcement learning via symbolic feedback, 2024. URL https://arxiv.org/abs/2405.16661.

A. Q. Jiang, W. Li, and M. Jamnik. Multilingual mathematical autoformalization. arXiv preprint arXiv:2311.03755, 2023.

D. Kapur. Geometry theorem proving using hilbert's nullstellensatz. In Proceedings of the fifth ACM symposium on Symbolic and algebraic computation, pages 202–208, 1986a.

D. Kapur. Using grobner bases to reason about geometry problems. Journal of Symbolic Computation, 2(4):399–408, 1986b.

R. Krueger, J. M. Han, and D. Selsam. Automatically building diagrams for olympiad geometry problems. In CADE, pages 577–588, 2021.

Z. Li, Z. Li, W. Tang, X. Zhang, Y. Yao, X. Si, F. Yang, K. Yang, and X. Ma. Proving olympiad inequalities by synergizing LLMs and symbolic reasoning. In The Thirteenth International Conference on Learning Representations, 2025. URL https://openreview.net/forum?id=FiYSOecSm0.

H. Lightman, V. Kosaraju, Y. Burda, H. Edwards, B. Baker, T. Lee, J. Leike, J. Schulman, I. Sutskever, and K. Cobbe. Let's verify step by step. In The Twelfth International Conference on Learning Representations, 2024. URL https://openreview.net/forum?id=v8L0pN6EOi.

A. Madaan, N. Tandon, P. Gupta, S. Hallinan, L. Gao, S. Wiegreffe, U. Alon, N. Dziri, S. Prabhumoye, Y. Yang, S. Gupta, B. P. Majumder, K. Hermann, S. Welleck, A. Yazdanbakhsh, and P. Clark. Self-refine: Iterative refinement with self-feedback. In Thirty-seventh Conference on Neural Information Processing Systems, 2023. URL https://openreview.net/forum?id=S37h0erQLB.

S. Mouselinos, H. Michalewski, and M. Malinowski. Beyond lines and circles: Unveiling the geometric reasoning gap in large language models. In Y. Al-Onaizan, M. Bansal, and Y.-N. Chen, editors, Findings of the Association for Computational Linguistics: EMNLP 2024, pages 6192–6222, Miami, Florida, USA, Nov. 2024. Association for Computational Linguistics. doi: 10.18653/v1/2024.findings-emnlp.360. URL https://aclanthology.org/2024.findings-emnlp.360/.

L. Murphy, K. Yang, J. Sun, Z. Li, A. Anandkumar, and X. Si. Autoformalizing euclidean geometry. In Forty-first International Conference on Machine Learning, 2024. URL https://openreview.net/forum?id=by1ZbZOsGA.

S. Peng, D. Fu, Y. Liang, L. Gao, and Z. Tang. GeoDRL: A self-learning framework for geometry problem solving using reinforcement learning in deductive reasoning. In A. Rogers, J. Boyd-Graber, and N. Okazaki, editors, Findings of the Association for Computational Linguistics: ACL 2023, pages 13468–13480, Toronto, Canada, July 2023. Association for Computational Linguistics. doi: 10.18653/v1/2023.findings-acl.850. URL https://aclanthology.org/2023.findings-acl.850/.

A. Poiroux, G. Weiss, V. Kunčak, and A. Bosselut. Improving autoformalization using type checking. arXiv preprint arXiv:2406.07222, 2024.

S. Polu and I. Sutskever. Generative language modeling for automated theorem proving, 2020. URL https://arxiv.org/abs/2009.03393.

N. Shinn, F. Cassano, A. Gopinath, K. R. Narasimhan, and S. Yao. Reflexion: language agents with verbal reinforcement learning. In Thirty-seventh Conference on Neural Information Processing Systems, 2023. URL https://openreview.net/forum?id=vAElhFcKW6.

A. K. Singh and D. Strouse. Tokenization counts: the impact of tokenization on arithmetic in frontier llms, 2024. URL https://arxiv.org/abs/2402.14903.

S. Sinha, A. Prabhu, P. Kumaraguru, S. Bhat, and M. Bethge. Wu's method can boost symbolic ai to rival silver medalists and alphageometry to outperform gold medalists at imo geometry, 2024. URL https://arxiv.org/abs/2404.06405.

K. Stechly, K. Valmeekam, and S. Kambhampati. On the self-verification limitations of large language models on reasoning and planning tasks. In The Thirteenth International Conference on Learning Representations, 2025. URL https://openreview.net/forum?id=400v4s3IzY.

C. Szegedy. A promising path towards autoformalization and general artificial intelligence. In Intelligent Computer Mathematics: 13th International Conference, CICM 2020, Bertinoro, Italy, July 26–31, 2020, Proceedings 13, pages 3–20. Springer, 2020.

T. H. Trinh, Y. Wu, Q. V. Le, H. He, and T. Luong. Solving olympiad geometry without human demonstrations. Nature, 625(7995):476, 2024.

B. Tversky and M. Suwa. Thinking with sketches. In Tools for Innovation, pages 75–84. Oxford University Press, Nov. 2009.

X. Wang, Y. Wang, W. Zhu, and R. Wang. Do large language models truly understand geometric structures? In The Thirteenth International Conference on Learning Representations, 2025. URL https://openreview.net/forum?id=FjQOXenaXK.

C. Wei, M. Sun, and W. Wang. Proving olympiad algebraic inequalities without human demonstrations. In The Thirty-eight Conference on Neural Information Processing Systems Datasets and Benchmarks Track, 2024. URL https://openreview.net/forum?id=8kFctyli9H.

W.-t. Wu. On the decision problem and the mechanization of theorem-proving in elementary geometry. In Selected Works Of Wen-Tsun Wu, pages 117–138. World Scientific, 2008.

Y. Wu, A. Q. Jiang, W. Li, M. N. Rabe, C. Staats, M. Jamnik, and C. Szegedy. Autoformalization with large language models, 2022. URL https://arxiv.org/abs/2205.12615.

Y. Yan, Y. Lu, R. Xu, and Z. Lan. Do phd-level llms truly grasp elementary addition? probing rule learning vs. memorization in large language models, 2025. URL https://arxiv.org/abs/2504.05262.

C. Zhang, J. Song, S. Li, Y. Liang, Y. Ma, W. Wang, Y. Zhu, and S.-C. Zhu. Proposing and solving olympiad geometry with guided tree search. arXiv preprint arXiv:2412.10673, 2024.

L. Zhang, A. Hosseini, H. Bansal, M. Kazemi, A. Kumar, and R. Agarwal. Generative verifiers: Reward modeling as next-token prediction. In The Thirteenth International Conference on Learning Representations, 2025. URL https://openreview.net/forum?id=Ccwp4tFEtE.



<table border=1 style='margin: auto; word-wrap: break-word;'><tr><td style='text-align: center; word-wrap: break-word;'>Given a random diagram, if DDAR proves:</td><td style='text-align: center; word-wrap: break-word;'>Then let  $ X =  $</td><td style='text-align: center; word-wrap: break-word;'>Then if X is nonempty, we create a synthetic proof that says: &quot;when X moves, ...</td><td style='text-align: center; word-wrap: break-word;'>Auxiliary constructions will be the following points and everything else they depend on</td><td style='text-align: center; word-wrap: break-word;'>Case</td></tr><tr><td rowspan="3">cong a b c d</td><td style='text-align: center; word-wrap: break-word;'>$ P(b, c, d) - P(a) $</td><td style='text-align: center; word-wrap: break-word;'>circle center b, radius cd goes through a fixed point</td><td style='text-align: center; word-wrap: break-word;'>a</td><td style='text-align: center; word-wrap: break-word;'>2</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>$ P(a) - P(b, c, d) $</td><td style='text-align: center; word-wrap: break-word;'>a moves on a fixed circle</td><td style='text-align: center; word-wrap: break-word;'>b, c, d</td><td style='text-align: center; word-wrap: break-word;'>8</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>$ P(a, b) - P(c, d) $</td><td style='text-align: center; word-wrap: break-word;'>the distance between a and b is fixed</td><td style='text-align: center; word-wrap: break-word;'>c, d</td><td style='text-align: center; word-wrap: break-word;'>9</td></tr><tr><td rowspan="2">cong a b a c</td><td style='text-align: center; word-wrap: break-word;'>$ P(a) - P(b, c) $</td><td style='text-align: center; word-wrap: break-word;'>a moves on a fixed line</td><td style='text-align: center; word-wrap: break-word;'>b, c</td><td style='text-align: center; word-wrap: break-word;'>7</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>$ P(b, c) - P(a) \geq M $</td><td style='text-align: center; word-wrap: break-word;'>b &amp; c are equidistant to a fixed point, when M move</td><td style='text-align: center; word-wrap: break-word;'>a</td><td style='text-align: center; word-wrap: break-word;'>4</td></tr><tr><td rowspan="2">cyclic a b c d</td><td style='text-align: center; word-wrap: break-word;'>$ P(b, c, d) - P(a) $</td><td style='text-align: center; word-wrap: break-word;'>the circumcircle of b c d moves through a fixed point</td><td style='text-align: center; word-wrap: break-word;'>a</td><td style='text-align: center; word-wrap: break-word;'>1</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>$ P(d) - P(a, b, c) $</td><td style='text-align: center; word-wrap: break-word;'>d moves on a fixed circle</td><td style='text-align: center; word-wrap: break-word;'>a, b, c</td><td style='text-align: center; word-wrap: break-word;'>8</td></tr><tr><td rowspan="2">coll a b c</td><td style='text-align: center; word-wrap: break-word;'>$ P(b, c) - P(a) $</td><td style='text-align: center; word-wrap: break-word;'>line b c goes through a fixed point</td><td style='text-align: center; word-wrap: break-word;'>a</td><td style='text-align: center; word-wrap: break-word;'>3</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>$ P(c) - P(a, b) $</td><td style='text-align: center; word-wrap: break-word;'>c moves on a fixed line</td><td style='text-align: center; word-wrap: break-word;'>a, b</td><td style='text-align: center; word-wrap: break-word;'>7</td></tr><tr><td rowspan="2">eqangle b a b c e d e f</td><td style='text-align: center; word-wrap: break-word;'>$ P(a, b, c) - P(d, e, f) $</td><td style='text-align: center; word-wrap: break-word;'>the angle a b c has a fixed value</td><td style='text-align: center; word-wrap: break-word;'>d, e, f</td><td style='text-align: center; word-wrap: break-word;'>11</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>$ P(b) - P(a, c, d, e, f) $</td><td style='text-align: center; word-wrap: break-word;'>the point b moves on a fixed circle</td><td style='text-align: center; word-wrap: break-word;'>a, c, d, e, f</td><td style='text-align: center; word-wrap: break-word;'>8</td></tr><tr><td rowspan="3">para a b c d</td><td style='text-align: center; word-wrap: break-word;'>$ P(b, c, d) - P(a) $</td><td style='text-align: center; word-wrap: break-word;'>The line through b and || cd moves through a fixed point</td><td style='text-align: center; word-wrap: break-word;'>a</td><td style='text-align: center; word-wrap: break-word;'>5</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>$ P(c, d) - P(a, b) $</td><td style='text-align: center; word-wrap: break-word;'>The line cd is always parallel to a fixed line</td><td style='text-align: center; word-wrap: break-word;'>a, b</td><td style='text-align: center; word-wrap: break-word;'>10</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>$ P(a) - P(b, c, d) $</td><td style='text-align: center; word-wrap: break-word;'>a moves on a fixed line</td><td style='text-align: center; word-wrap: break-word;'>b, c, d</td><td style='text-align: center; word-wrap: break-word;'>7</td></tr><tr><td rowspan="3">perp a b c d</td><td style='text-align: center; word-wrap: break-word;'>$ P(b, c, d) - P(a) $</td><td style='text-align: center; word-wrap: break-word;'>the line through b and ⊥ cd moves through fixed point</td><td style='text-align: center; word-wrap: break-word;'>a</td><td style='text-align: center; word-wrap: break-word;'>6</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>$ P(c, d) - P(a, b) $</td><td style='text-align: center; word-wrap: break-word;'>the line cd is always ⊥ to a fixed line</td><td style='text-align: center; word-wrap: break-word;'>a, b</td><td style='text-align: center; word-wrap: break-word;'>10</td></tr><tr><td style='text-align: center; word-wrap: break-word;'>$ P(a) - P(b, c, d) $</td><td style='text-align: center; word-wrap: break-word;'>a moves on a fixed line</td><td style='text-align: center; word-wrap: break-word;'>b, c, d</td><td style='text-align: center; word-wrap: break-word;'>7</td></tr></table>

<div style="text-align: center;"><div style="text-align: center;">Table 5 | 17 cases where locus-type statements are detected during data generation. These 17 cases produce 11 different types of locus-type statements, as numbered in the last column.</div> </div>


### A. Related work

Neuro-symbolic system: At the high level, AlphaGeometry is a neuro-symbolic system with a generative component (i.e. language model). This framework was motivated from the fact that a major limitation of automated theorem provers is the ability to generate original mathematical terms, which

could be addressed using language models (Polu and Sutskever, 2020). Such framework was used in several papers such as (Li et al., 2025; Trinh et al., 2024; Wei et al., 2024) to great success. Additionally, because the symbolic system is able to provide consistent and verifiable feedback, neuro-symbolic systems have been augmented with reinforcement learning techniques to give AI agents the ability to self-improve without human intervention (Jha et al., 2024; Peng et al., 2023). In contrast, our AG2 does not use any reinforcement learning techniques to achieve gold-medalist level performance on IMO geometry problems.

LLM-based feedback: In the era of large language models (LLMs), one might think of using them (instead of symbolic engines) as verifiers due to their versatility. This approach is used in (Chen et al., 2024; Lightman et al., 2024; Madaan et al., 2023; Shinn et al., 2023; Zhang et al., 2025). However, this approach lies on the assumption that LLMs are reliable verifiers and this notion has been challenged (Huang et al., 2024; Stechly et al., 2025). Solving Olympiad geometry problems involves performing numerous precise algebraic manipulations consistently throughout a potentially long solution, whereas LLMs are not orionously unreliable even for basic arithmeticics (Yan et al., 2025). And so, it is natural for AlphaGeometry to favor symbolic engines over LLMs to provide consistent feedback to the solver.

Visual reasoning: While AlphaGeometry can solve difficult Olympiad geometry problems and surpass the performance of top human experts, many papers have demonstrated the limitations of various foundation models in performing geometric reasoning (Mouselinos et al., 2024; Wang et al., 2025). As visual thinkers (Tversky and Suwa, 2009), humans want to teach AI agents to leverage visual information to further unlock its reasoning capabilities (Hu et al., 2024). Even though AlphaGeometry mostly relies on algebraic reasoning, we discuss incorporating visual modality in Appendix C.

### B. Fine-tuning of math specialized language models on AG data

Even though during the initial transition to AG2, we maintained the AG1 training setup (training from scratch using a custom tokenizer in the AG domain-specific language), it is natural to ask whether fine-tuning language models that already possess problem-solving capabilities can improve the performance. Such fine-tuning is not immediately possible due to the difference in the utilized tokenizers and training language. In this section, we explore the role of the custom tokenizer and the domain-specific language, followed by a discussion about fine-tuning of a math-specialized Gemini model on AG data.

Tokenizers. Tokenizer is an essential part of modern language models and, more broadly, any foundation models $ ^{7} $. It is generally believed that a tokenizer might be the major bottleneck in the models' abilities to do math, e.g. see (Singh and Strouse, 2024). We investigate this hypothesis in the controlled setting of AlphaGeometry. To do so, we train models of the same architecture with different tokenizers: custom tokenizers with vocabularies of a few thousand tokens and the large language model tokenizers with a vocabulary of 300k tokens. Recall that our custom tokenizers are created at word-level, i.e. each token has full meaning, as opposed to subword-level tokens. In AG language, there are the following types of tokens:

1. Point names: "a", "b", "c", ... "z", "a1", ..., "z1".

2. Predicate names: coll, cong, coll, cyclic, eqangle, eqratio, acompute, rcompute, aconst, rconst, distmeq, distseq, angeq, overlap, noverlap, sameclock, lessthan.

3. Number and fractions: 1, 2, 3, ..., -, /.

4. Predicate reference tokens: (000), (001), (002), ...(999).

5. Reserved tokens: {Analysis}, {Numerical}, {FromGoal}, {Proof}, x00, :, ;, ..

Somewhat surprisingly, we find that AlphaGeometry's performance on the 2000-2024 IMO geometry problems stays the same with different tokenizers, which suggests that modern LLM tokenizers might be flexible enough to perform mathematical manipulations.

domain-specific language. Alongside tokenizers, it is interesting to study the role of the domain-specific language in the LM's ability to solve math problems. It is natural to assume that using domain-specific languages simplifies mathematical manipulations and prevents obvious mistakes, which might occur from using a less strict language. To investigate this, we translate all AlphaGeometry2 data from the AlphaGeometry language into natural language and train a new model. Then we compare its performance against the model of the same size trained on the original AlphaGeometry data. Somewhat surprising again, we get the same results on 2000-2024 IMO geometry problems, which opens a path for fine-tuning large language models pre-trained in natural language on math data. Below, we demonstrate an example of translating AlphaGeometry into natural language.

AlphaGeometry language: d e f g : coll a d g (000) coll f a b (001) coll d b c (002)

coll e c a (003) cong d b d c (004) cong f a f b (005)

Natural language: Construct points d e f g such that a d g are collinear (000), f a b are collinear (001), d b c are collinear (002), e c a are collinear (003), |d b| = |d c| (004), |f a| = |f b| (005)

Fine-tuning of language models pre-trained on math data. Having shown that the custom tokenizer and the domain-specific language does not play a critical role for AlphaGeometry, we leverage language models pre-trained on various math data. We start with a Gemini model with 3.3B parameters trained on public math datasets (see Section 7 in (Gemini Team, 2024)), and fine-tune it in an unsupervised manner on the AlphaGeometry data. On our IMO-AG-50 evaluation set, the fine-tuned model performs on par with smaller models and the 3.3B model trained from scratch $ ^{8} $. On the other hand, we find that even though all these models are trained on the same AG data, they do produce slightly different auxiliary points proposals and do help each other via the knowledge sharing mechanism described in Section 5, thus forming an ensemble-like system (see Figure 4).

### C. Multi-modal

Until now, we have talked about AG2 as a system that couples a language model together with a symbolic engine. However, since our language model is based on Gemini 1.5, which is multi-modal by design (see (Gemini Team, 2024)), it is natural to enhance the AG system through multi-modal reasoning. For this, we train a new family of models that, alongside the problem text, take the corresponding diagram image as the input.

Despite promising results during the training, we do not observe any improvements in the solve rate on the downstream IMO problems when using this model alone. However, just like in the case of fine-tuning pre-trained models (see Section B), we find that the multimodal model produces slightly different auxiliary point proposals. Combined with other models via the knowledge sharing mechanism (see Section 5) this boosts the overall performance. We hypothesize that adding the

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//5996d04f-a95b-4f2f-867c-8331fb99ee4f/markdown_2/imgs/img_in_chart_box_131_178_1057_723.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A57%3A47Z%2F-1%2F%2Fe464e88d2957c7fa623851eb8d1ed22503854a575a9d862fc10da3d870280f12" alt="Image" width="77%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 10 | Learning curves for two 3B models: one is trained from scratch and another one pre-trained on math data and then fine-tuned on the AG data. The model pre-trained on math has initially lower loss but both converge to the same point after training for 200B tokens.</div> </div>


image on its own might not help that much due to very complicated diagrams, which become very crowded for the IMO problems. The image tokenization process might also play a negative role, as it splits the diagram into independent sequential patches, which leads to the loss of some spatial information. Recall also that some details about the diagram are already provided through the text, as mentioned in Section 6.2, and our symbolic engine, DDAR, does have access to topological aspects of the diagram, e.g., through inspecting sameclock predicates. Furthermore, (Chae et al., 2024) shows that vision-language models have poor atomic visual skills, which suggests that adding visual elements might not aid the geometry problem-solving process. Finally, note that the core of geometry problem-solving lies in algebraic reasoning, as previously demonstrated in (Trinh et al., 2024), rather than geometric reasoning. Many human IMO contestants can reliably solve geometry problems (including very hard problems such as IMO 2011 P6) using computational methods such as complex numbers, barycentric coordinates and trigonometry bashing, which means that visual information and diagrams are not critical to solving geometry problems.

### D. Featured AlphaGeometry2 solutions

Out of the solved IMO problems (see Figure 8), our geometry experts consider many AlphaGeometry solutions to exhibit superhuman creativity. One such example is the IMO 2024 P4 problem (see Figure 11).

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//5996d04f-a95b-4f2f-867c-8331fb99ee4f/markdown_3/imgs/img_in_image_box_127_189_1042_991.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A57%3A47Z%2F-1%2F%2F04cdd44438f04f73864c24b47f3e66a0649f26362bffa18db46ad88c5237deda" alt="Image" width="76%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 11 | IMO 2024 P4 diagram with AlphaGeometry auxiliary construction, point E.</div> </div>


IMO 2024 P4: Let triangle ABC with incenter I satisfying AB < AC < BC. Let X be a point on line BC, different from C, such that the line through X and parallel to AC is tangent to the incircle. Similarly, let Y be a point on line BC, different from B, such that the line through Y and parallel to AB is tangent to the incircle. Line AI intersects the circumcircle of triangle ABC again at P. Let K and L be the midpoints of AC and AB, respectively. Prove that $\angle KIL + \angle YPX = 180^{\circ}$.

The problem asks about the relationship between $\angle KIL$ and $\angle XPY$. The former is the angle formed by a midpoint and the incenter, which usually does not go well together and cannot be computed by the angles of the main triangle $ABC$. Typically, a human contestant would rely on trigonometry, complex numbers or other computational methods to find the solution. For AlphaGeometry, its DDAR system only relies on simple angle chasing and ratio chasing, so this necessitates the need for some auxiliary point constructions. To this end, AlphaGeometry constructs $E$ as a point on the line $BI$ such that $\angle AEB = 90^\circ$, which elegantly ties these seemingly unrelated geometric elements together by creating pairs of similar triangles $ABE$ and $YBI$, $ALE$ and $IPC$. These pairs of similar triangles create new pairs of equal angles and equal side length ratios. That being said, the point $E$ gives purposes to the midpoint $L$ of $AB$.

To complete the proof, we need to prove  $ \angle AIK = \angle BYP $ and  $ \angle AIL = \angle CPX $. To this end, we need to prove that triangle AKI is similar to triangle BPY and triangle ALI is similar to triangle CPX, which is done by side length ratio chasing, which is obtained from the pairs of similar triangles above. A full solution is published at https://storage.googleapis.com/deepmind-media/DeepMind.com/Blog/imo-2024-solutions/P4/index.html. This solution was obtained within 30 seconds at IMO 2024 and was given the full seven points by Joseph Myers, a two-time IMO gold medalist and Chair of the IMO 2024 Problem Selection Committee.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//95412884-2720-4472-bd8c-01aee9b1ddac/markdown_0/imgs/img_in_image_box_222_380_1074_895.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A57%3A45Z%2F-1%2F%2F52e41c43714525cecff713f6198cb512574d3715ed3179bb0cf0c0b93290e010" alt="Image" width="71%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 12 | IMO 2013 P3 diagram with AlphaGeometry auxiliary construction, point D. It allows proving  $ BA_1DI_a $ is cyclic, which is the key to solve this problem.</div> </div>


Along with IMO 2024 P4, AlphaGeometry can solve many challenging problems with only 1 extra auxiliary point, some of which involve rather unconventional constructions. One such problem is IMO 2013 P3.

IMO 2013 P3: Let the excircle of triangle ABC opposite the vertex A be tangent to the side BC at the point $A_{1}$. Define the points $B_{1}$ on CA and $C_{1}$ on AB analogously, using the excircles opposite B and C, respectively. Suppose that the circumcenter of triangle $A_{1}B_{1}C_{1}$ lies on the circumcircle of triangle ABC. Prove that triangle ABC is right-angled.

In this problem, AlphaGeometry simply takes the midpoint  $ D $ of arc  $ \widehat{ABC} $ containing  $ B $ as the extra point, which is a highly unconventional construction as it is non-symmetric. Yet, it allows AlphaGeometry to uncover the fact that  $ B, A_1, D, I_a $ are concyclic points, which is a key result that is only true if and only if  $ AB \perp AC $. To prove this fact, AlphaGeometry exploits the fact that  $ O_1 $ and  $ D $ give rise to the similar triangle pairs  $ \triangle O_1C_1B_1 \sim \triangle O_1BC $ and  $ \triangle DA_1B_1 \sim \triangle DBA $ and then uses these results to facilitate angle chasing, which gives  $ \angle DA_1I_a = \angle DBI_a $ and the fact that  $ B, A_1, D, I_a $ are concyclic points follows.

Another example is IMO 2014 P3, one of the hard geometry problems given at the IMO.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//95412884-2720-4472-bd8c-01aee9b1ddac/markdown_1/imgs/img_in_image_box_117_182_1013_683.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A57%3A46Z%2F-1%2F%2F82d429bdd863aaf219eed1ff4094835e138e90d5eba1a076121679b785a7045c" alt="Image" width="75%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 13 | IMO 2014 P3 diagram with AlphaGeometry auxiliary constructions.</div> </div>


IMO 2014 P3: Convex quadrilateral  $ ABCD $ has  $ \angle ABC = \angle CDA = 90^\circ $. Point  $ H $ is the foot of the perpendicular from  $ A $ to  $ BD $. Points  $ S $ and  $ T $ lie on sides  $ AB $ and  $ AD $, respectively, such that  $ H $ lies inside triangle  $ SCT $ and  $ \angle CHS - \angle CSB = 90^\circ $,  $ \angle THC - \angle DTC = 90^\circ $. Prove that line  $ BD $ is tangent to the circumcircle of triangle  $ TSH $.

To our surprise, AlphaGeometry manages to prove a more generalized result  $ OH \perp BD $, which implies that the circumcircle of  $ \triangle HST $ touches BD when combining with the condition  $ H \in BD $ in the original problem. To do this, AlphaGeometry constructs points E, F, G, I as reflections of S w.r.t OH, H w.r.t AT, H w.r.t AS, H w.r.t ST respectively. Since the given conditions  $ \angle CHS - \angle CSB = 90^\circ $,  $ \angle THC - \angle DTC = 90^\circ $ imply that the circumcenters of  $ \triangle CHS $,  $ \triangle CHT $ lie on AB, AD respectively, the constructions of F and G create cyclic quadrilaterals CHSG, CHTF, which will facilitate angle chasing. Moreover, the constructions of E and I create the cyclic quadrilateral HGIE with center S, and the points C, T now become the circumcenter of  $ \triangle FHI $ and  $ \triangle FGI $ respectively. Combining these facts altogether, AlphaGeometry obtains an extraordinary angle chasing proof, in contrast to the common approaches using ratio chasing (possibly combined with the knowledge of Apollonius circles), trigonometry or inversion by most human contestants. This shows that AlphaGeometry is capable of solving hard problems with only a simple deduction engine.

Our final example is the G7 problem from the IMO 2009 Shortlist.

IMOSL 2009 G7: Let ABC be a triangle with incenter I and let X, Y and Z be the incenters of the triangles BIC, CIA and AIB, respectively. Let the triangle XYZ be equilateral. Prove that ABC is equilateral too.

To the best of our knowledge, this problem previously had only computational solutions, e.g., by using complex numbers, trigonometric computations or proof by contradiction via an inequality argument. Since AlphaGeometry does not have access to these computational and reasoning tools, as

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//95412884-2720-4472-bd8c-01aee9b1ddac/markdown_2/imgs/img_in_image_box_119_162_1070_685.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A57%3A46Z%2F-1%2F%2F454b34b7e6f79d103f8c18b287751a0295701960c293b9012b46db0a9c57d163" alt="Image" width="79%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 14 | IMOSL 2009 G7 diagram with AlphaGeometry auxiliary constructions (colored red), key cyclic properties (colored polygons) and key similar triangle pairs (colored triangle pairs).</div> </div>


well as advanced Euclidean geometry knowledge, we originally expected that this problem cannot be solved by AlphaGeometry. Nevertheless, AlphaGeometry was able to produce an elegant solution with only angle and ratio chasing by constructing key auxiliary constructions. First, AlphaGeometry shows that X and Z are reflections of each other w.r.t.  $ BI $, and by symmetry it follows that I is the circumcenter of  $ \triangle XYZ $. From this we can show that AB = AC, and by symmetry, we have  $ \triangle ABC $ is an equilateral triangle. However, the main challenge with this problem is to use the condition  $ \triangle XYZ $ being an equilateral triangle, i.e.,  $ XY = YZ $ and its cyclic variants. To this end, AlphaGeometry constructs a series of circumcenters of key triangles:

1. D as the circumcenter of  $ \triangle BXC $.

2. E as the circumcenter of  $ \triangle AYZ $.

3.  $ X_{1} $ as the circumcenter of  $ \triangle BIX $.

4.  $ X_{2} $ as the circumcenter of  $ \triangle A I Y $.

5. $X_{3}$ as the circumcenter of $\triangle CIX$.

6. $X_{4}$ as the circumcenter of $\triangle ABZ$.

7. $X_{5}$ as the circumcenter of $\triangle ACY$.

8. $X_{6}$ as the circumcenter of $\triangle AXZ$ (which we will later show that $A, C, X, Z$ are concyclic).

9.  $ X_{7} $ as the reflection of I w.r.t BZ

10. $X_{8}$ as the circumcenter of $\triangle AXY$ (which we will later show that $A, B, X, Y$ are concyclic).

11. $X_{9}, X_{10}$ are points such that $\triangle IZX_{9}, \triangle IZX_{10}$ are equilateral triangles.

12.  $ X_{11} $ as the reflection of Z w.r.t BI (which is shown to be equivalent to X using the point substitution technique described in Section 3.1).

At first, these constructions seem very counter-intuitive since most humans would not construct these points. Given the nature of the points X, Y, Z, there are not many geometric properties related to these points and this particular configuration as a whole, which makes this problem very hard for

humans to come up with a synthetic solution. Nevertheless, these circumcenter constructions help facilitate pairs of equal/similar triangles, which allow AlphaGeometry to exploit the fact that  $ \triangle XYZ $ is an equilateral triangle and solve the problem.

All these examples demonstrate that AlphaGeometry is very efficient in constructing auxiliary points and can offer rather elegant solutions to hard problems without using highly complex Euclidean geometry knowledge and machinery. As such, it leads to creative and efficient solutions that humans normally would not come up with.

### E. Additional evaluation on the hardest IMO shortlist problems

To further investigate the robustness of AG2, we perform additional evaluations on problems from the IMO shortlist that were nominated by experts but have never been selected for the IMO. Since the shortlist problems are sorted by difficulty, we select 29 problems from the end of each year's IMO shortlist that did not appear at the IMO from 2002 to 2022. These problems are selected such that they can be formalized in the AG2 language. After formalization we get 30 problems and call it IMOSL-AG-30. As demonstrated on Figure 15, the full AG2 system (see Figure 4) solves 20 out of 30 problems. This shows that even though AG2 is a very capable system that can solve a wide range of Olympiad geometry problems, there is still a room for future improvements.

<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//95412884-2720-4472-bd8c-01aee9b1ddac/markdown_3/imgs/img_in_image_box_147_731_683_1176.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A57%3A47Z%2F-1%2F%2Fb61e76c58e5d2ef5f4c9c42b5604d8716673ebfb09a14959180743a8cd9c9c8a" alt="Image" width="45%" /></div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//95412884-2720-4472-bd8c-01aee9b1ddac/markdown_3/imgs/img_in_image_box_748_827_794_870.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A57%3A47Z%2F-1%2F%2F3ffc65fa4e892aa1eddc92607cb32b7060f7a25ff1371c596788c92a19b15bef" alt="Image" width="3%" /></div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//95412884-2720-4472-bd8c-01aee9b1ddac/markdown_3/imgs/img_in_image_box_753_881_791_920.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A57%3A47Z%2F-1%2F%2F272815858d882169381bbb3e483bce601ae9257b79b38d3662fd5f6c2de15572" alt="Image" width="3%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 15 | AlphaGeometry2 results on the hardest IMO shortlist problems.</div> </div>


### F. Towards generating full proofs with a language model

As discussed in the rest of the paper, our inference setup utilizes a language model only to produce auxiliary points followed by a symbolic engine run. On the other hand, the model is trained on whole proofs, so it is natural to ask how good the model is at generating full proofs without using the symbolic engine. Given that with greedy decoding, our model + DDAR can only solve 2 IMO problems, it is not surprising that without any further tuning, the model cannot generate complete full proofs. But can it generate partial solutions? To investigate this question we build tools to verify

validity of each deduction proof step. Namely, we isolate the predicates in the premise of the proof step, and add them to a new DDAR engine, then run a deduction closure with respect to only the deduction rule being used in that step. If the new DDAR manages to prove the conclusion of the step, and the numerical check of the conclusion in the diagram passed, the step is considered verified.

Our step verification recognizes the following errors:

• Wrong grammar: The step has wrong grammar.

- Theorem name error: The step refers to a name of a theorem (deduction rule) that does not exist.

Step reference error: The step refers to a previous step that does not exist.

- Point not found error: The step refers to a point that does not exist, or a point with an invalid construction.

• Numerical error: DDAR fails due to numerical instability.

- Unverified: The premises of the step do not imply the conclusion of the step under the deduction rule that it uses.

- Invalid auxiliary point: The auxiliary point is invalid because the step is wrong in grammar, or it is geometrically invalid (e.g. intersection of two parallel lines, etc.)

• Verified: all checks passed and no error from above found.

For evaluation, we query our language models with the 2000-2024 IMO problems and 32 samples at temperature 1.0. The models are queried without any end-of-sentence tokens such that they generate full proofs. Then we compute how many valid proof steps the models produce on average across samples and all problems. It turns out our models do not make many syntax mistakes (see Figure 16), the majority of generated steps are either valid (either fully verified or correct but unverified). One surprising find is that both small and larger models perform similarly. These results support the idea that large language models can be self-sufficient without depending on external tools, but until inference speed is improved and hallucinations are completely resolved, the tools will stay essential for math applications.

### G. Automated problem formalization and diagram generation

In this section we describe our progress in building a fully-automated AG2 system taking input in natural language and outputting the full proof along with automatically constructed diagrams. This system was used at IMO 2025 to solve the geometry problem (P2) from natural language in 20 seconds.

Automated formalization. A major weakness of AlphaGeometry, and other similar neuro-symbolic systems, is the need to manually transform input problems from natural language into a domain-specific language. For example, a simple geometry problem in natural language, “Given a triangle ABC with two equal sides AB = AC, prove that angles B and C are equal”, becomes triangle  $ a b c $;  $ a b = a c $ ?  $ e q \text{angle } b a b c c b c $ in the AlphaGeometry domain language.

Automating this process, called formalization, is an active area of research (see for example, (Jiang et al., 2023; Murphy et al., 2024; Poiroux et al., 2024; Szegedy, 2020; Wu et al., 2022)). It is a significantly more complicated problem compared to a translation between human languages. While translation aims to preserve meaning, formalization frequently requires re-formulating the original problem into an alternative form, and sometimes disambiguating the nuances in the original problem statement. Automated formalization (auto-formalization), therefore, demands significant background

<div style="text-align: center;"><div style="text-align: center;">Proof step validity stats on post 2000 IMO</div> </div>


<div style="text-align: center;"><img src="https://pplines-online.bj.bcebos.com/deploy/official/paddleocr/pp-ocr-vl-16-online//3a90b343-3edf-4f5b-b342-07297b4d556f/markdown_1/imgs/img_in_chart_box_144_208_1047_938.jpg?authorization=bce-auth-v1%2FALTAKDN8mY5KlNI7zaRpLmOqrw%2F2026-08-26T01%3A57%3A46Z%2F-1%2F%2Fa0b0045cef489e0895e3a72b02118ed9803add47e9bdce52bbbbcac911f3a0c5" alt="Image" width="75%" /></div>


<div style="text-align: center;"><div style="text-align: center;">Figure 16 | Proof steps validity statistics. Models almost do not make any syntax errors. Small and larger models perform similarly.</div> </div>


knowledge and problem-solving skills on its own. Given that recently foundation models started demonstrating such capabilities, we use one such model, Gemini (Gemini Team, 2024), to automate the problem formalization for AlphaGeometry. We start by manually translating several dozens of geometry problems into the AG language. Then we use these examples to write a few-shot prompt asking Gemini to translate a given geometry problem from natural language into the AG language. We query Gemini five times with this prompt, followed by another Gemini call asking to combine these results into one final answer. With this approach, we are able to formalize 33 out of 44 formalizable IMO 2000-2024 geometry problems. For easier geometry problems, it is very consistent and makes almost no mistakes.

Automated diagram generation. Another manual part of our pipeline was diagram generation. In AG1, each point is defined by at most two basic predicates recalled in Table 1, the problem is therefore defined constructively and diagrams can be generated automatically. In AG2, we allow one or multiple points to be defined simultaneously by an arbitrary number of predicates, allowing us to also cover non-constructive problems. Consider a non-constructive problem statement, "Let ABC be a

triangle with incenter I, such that IA = 2IB ...", here point I is not only defined as an incenter, i.e. the intersection of two internal bisectors, but also defined by a third predicate IA = 2IB and there is no general strategy to construct such four points. Since AG2 covers non-constructive problems, diagram construction becomes a non-trivial part of the pipeline and generally requires human intervention. Similar to (Krueger et al., 2021), below we propose a new algorithm to automatically generate diagrams given non-constructive problem specifications.

We start by initializing the points. We have three initialization methods, which we alternate in different attempts:

1. Random – the points are chosen randomly using the normal distribution.

2. Construction in order.

3. Construction in a heuristically chosen order.

In order to construct a new point $X$, we look at each predicate $p(X, A_1, \ldots, A_k)$ involving $X$ point, and already constructed points $A_1, \ldots, A_k$, and find a circle or line that $X$ must be on. For example, if we know $|A_1A_2| = |A_3X|$, we have already constructed, we know $X$ should be on a circle with center $A_3$, and radius $|A_1A_2|$. If we cannot obtain such a circle, or a line, we skip that predicate. If there is not such set, $X$ is sampled randomly with a normal distribution. If there is exactly one such set, $X$ is sampled from it. If there are more such sets, $X$ is sampled to be any intersection of any two of them. We sample 10 examples for $X$, and choose one which minimizes the loss described below (with added noise to improve exploration).

After point initialization, we optimize their coordinates. Let  $ \bar{x} \in \mathbb{R}^{2n} $ be a vector representing all coordinates of all points. We encode every exact constraint  $ c $ in the diagram, including the goal, as  $ f_c(\bar{x}) = 0 $ with a nonlinear function  $ f_c $, and each topological constraint as  $ g_c(\bar{x}) < 0 $, or  $ h_c(\bar{x}) \neq 0 $. We numerically search for a suitable  $ \bar{x} $ in two steps. The overall loss for the Adam optimizer consists of

1.  $ \sum_{c\in C}f_c(\bar{x})^2 $ where C is the set of all the exact constraints,

2.  $ \sum_{c\in C} \mathrm{softplus}(g_c(\bar{x})) $ where  $ C $ is the set of all the topological constraints requiring  $ g_c(\bar{x}) < 0 $,

3.  $ \sum_{c \in C} \text{softplus}(\min(h_c(\bar{x}), -h_c(\bar{x})) \text{ where } C \text{ is the set of all the topological constraints requiring } h_c(\bar{x}) = 0, $

4. non-degeneracy loss of the form of a fraction of  $ L_{2} $ norm of all the point coordinates,

5. non-degeneracy loss of the form of $1/(|AB|^2 + \epsilon)$ for all pairs of distinct points $A, B$.

We run the ADAM gradient descent optimization for a fixed number of steps simultaneously for 10 initial setups. Afterwards, we filter only the diagrams where the loss got below a given threshold, and all the topological constraints are satisfied. Finally, we switch from a gradient descent optimization to the Gauss-Newton-Levenberg method to look for a numerical solution of a combined under- and over-determined system of nonlinear equations.

This three-stage optimization method is similar to the methodology introduced in (Krueger et al., 2021). The final stage addresses the practical limitations encountered when tuning the gradient descent optimization in the original method, where achieving a consistently satisfactory error margin proved challenging.

We benchmark this method on 44 IMO problems formalized in AG language (see Figure 8) and are able to find diagrams for 43. We run the three-stage convergence procedure in a loop which restarts and generates another random initial configuration after a failure. This way, 43 / 44 problems got their diagram sequentially generated within 1 hour.

### H. Inequality rules

This section details a set of inequality rules. Although potentially useful for many inequality-related questions from Euclidean geometry, these rules were not included in the AlphaGeometry2 system.

### H.1. Definitions

•  $ P(A_1A_2 \ldots A_n) $ is a polygon formed by  $ A_1, A_2, \ldots, A_n $.

 $ \omega(ABC) = 1 $ if ABC is clockwise, -1 otherwise.

•  $ \eta(ABC) = 1 $ if ABC collinear and B is between A and C, -1 if A and C are on the same side with respect to B.

$\angle ABC$ the angle formed by the segments $AB$ and $BC$ whose measure is less than $\pi$.

$\angle 0(ABC)$: traditional unoriented measure of $\angle ABC$ Ranges from $0$ to $\pi$.

$\angle 1(ABC)$: angle measured from line AB to BC counterclockwise. Ranges from 0 to $\pi$.

$\angle2(ABC)$: angle measured from ray BA to BC. Positive if counterclockwise and negative if clockwise. Ranges from $-\pi$ to $\pi$.

### H.2. How to write some of the common geometric inequality statements using  $ \omega $

• C and D separated by AB:  $ \omega(ABC) = \omega(ADB) $

• $D$ is contained in $P(ABC)$: $\omega(DBC) = \omega(ADC) = \omega(ABD) = \omega(ABC)$

•  $ P(A_1A_2 \ldots A_n) $ is convex:  $ \omega(A_1A_2A_3) = \omega(A_2A_3A_4) = \ldots = \omega(A_nA_1A_2) $.

•  $  p \in P(A_1A_2 \ldots A_n)  $ is convex:  $  \omega(pA_1A_2) = \omega(pA_2A_3) = \ldots = \omega(pA_nA_1) (= \omega(A_1A_2A_3)) =  $

 $ \omega(A_2A_3A_4) = \ldots = \omega(A_nA_1A_2)) $

• D is in the (minor) sector determined by the ray AB and ray AC:  $ \omega(BAD) = \omega(BAC) = \omega(DAC) $

### H.3. Trivial rules

• ncol A B C  $ \Rightarrow \omega(ABC) = \omega(BCA) $

• ncol A B C  $ \Rightarrow \omega(ABC) \neq \omega(ACB) $

•  $ \Rightarrow \eta(ABC) = \eta(CBA) $

•  $ \omega(ABC) \neq \omega(DEF) \Rightarrow \omega(ABC) = \omega(DFE) $

•  $ \Leftrightarrow \angle_0(ABC) = \omega(ABC)\angle_2(ABC) $

•  $ \Leftrightarrow \angle_0(ABC) = |\angle_2(ABC)| $

 $$ \bullet \quad \Rightarrow\angle_{1}(ABC)=\angle_{2}(ABC)+\pi(1-\omega(ABC))/2 $$ 

### H.4. Rules for relating  $ \omega $ and  $ \eta $

•  $ \eta(ABC) = 1 $, ncol  $ X A B \Rightarrow \omega(XAB) = \omega(XBC) = \omega(XAC) $

•  $ \eta(ABC) = -1 $, ncol  $ X\ A\ B \Rightarrow \omega(XBA) = \omega(XBC) $

• ncol X A B, col A B C,  $ \omega(XAB) = \omega(XBC) \Rightarrow \eta(ABC) = 1 $

• ncol X A B, col A B C,  $ \omega(XBA) = \omega(XBC) \Rightarrow \eta(ABC) = -1 $

### H.5. Basic rules using P in polygon

• ncol  $ A_1\ A_2\ A_3 \Rightarrow P(A_1 A_2 A_3) $: convex

•  $ \omega(A_1A_2A_3) = \omega(A_2A_3A_4) = \ldots = \omega(A_nA_1A_2) \Rightarrow P(A_1A_2 \ldots A_n) $: convex

•  $ P(A_1A_2 \ldots A_n) $: convex  $ \Rightarrow \omega(A_1A_2A_3) = \omega(A_iA_jA_k) $ with any  $ i < j < k $

 $$ \bullet \quad P(A_{1}A_{2}\ldots A_{n})\colon\mathrm{c o n v e x},\;\omega(p A_{1}A_{2})=\omega(p A_{2}A_{3})=\ldots=\omega(p A_{n}A_{1})\Rightarrow p\in P(A_{1}A_{2}\ldots A_{n}) $$ 

 $$ \bullet \quad p\in P(A_{1}A_{2}\ldots A_{n})\Rightarrow\omega(p A_{1}A_{2})=\omega(A_{1}A_{2}A_{3}) $$ 

 $$ \bullet \quad p\in P(A_{1}A_{2}\ldots A_{n}),P(A_{1}A_{2}\ldots A_{n}A_{n+1})\colon\mathrm{c o n v e x}\Longrightarrow p\in P(A_{1}A_{2}\ldots A_{n}A_{n+1}) $$ 

 $$ p\in P(ABC),\eta(DBC)=1\Rightarrow p\in P(ADC) $$ 

 $$ \bullet \quad p\in P(A_{1}A_{2}\ldots A_{n}),\operatorname{c o l}X A_{n}A_{1},\operatorname{c o l}X A_{n-1}A_{n-2}\Rightarrow p\in P(A_{1}A_{2}\ldots A_{n-2}X) $$ 

 $$ \bullet \quad P(A_{1}\ldots A_{n})\colon\operatorname{c o n v e x}\Rightarrow P(A_{1}\ldots A_{n}-1)\colon\operatorname{c o n v e x} $$ 

•  $ P(ABCD) $: convex, col  $ A \times C $, col  $ B \times D \Rightarrow X \in P(ABCD) $

### H.6. Basic rules using “ $ \in O $” and “ $ \notin O $”

Here, $O(P, AB)$ is a circle centered at $P$ with the radius $AB$, and $O(ABC)$ is the circumcircle of $P(ABC)$.

 $$ \bullet \quad \operatorname{c o l}A\;O\;B,\;O A=O B,\;\eta(A O B)=1,\;\angle_{0}A C B<\pi/2\Rightarrow C\notin O(O,A O) $$ 

 $$ \bullet \quad \operatorname{c o l}A\circ B,O A=O B,\eta(A O B)=1,\angle_{0}A C B>\pi/2\Rightarrow C\in O(O,A O) $$ 

 $$ \bullet \quad \omega(A D B)=\omega(A C B),\;\angle_{0}A C B>\angle_{0}A D B\Rightarrow D\notin O(A B C) $$ 

 $$ \bullet \quad \omega(A D B)=\omega(A C B),\;\angle_{0}A C B<\angle_{0}A D B\Rightarrow D\in O(A B C) $$ 

 $$ \bullet \quad \omega(A D B)=-\omega(A C B),\;\pi-\angle_{0}A C B>\angle_{0}A D B\Rightarrow D\notin O(A B C) $$ 

 $$ \bullet \quad \omega(A D B)=-\omega(A C B),\;\pi-\angle_{0}A C B<\angle_{0}A D B\Rightarrow D\in O(A B C) $$ 

 $$ \bullet \quad D\notin O(A B C),\;\omega(A D B)=\omega(A C B)\Rightarrow\angle_{0}A C B>\angle_{0}A D B $$ 

 $$ D\notin O(ABC),\;\omega(ADB)=-\omega(ACB)\Rightarrow\pi-\angle0ACB>\angle0ADB $$ 

•  $ p \in P(ABC) \Rightarrow p \in O(ABC) $

 $$ \bullet \quad p\in O(A B C),\;\omega(p B C)=\omega(A B C)\Rightarrow\angle_{0}B p C>\angle_{0}B A C $$ 

 $$ \bullet \quad p\in O(A B C),\;\omega(p B C)=-\omega(A B C)\Rightarrow\angle_{0}B p C>\pi-\angle_{0}B A C $$ 

 $$ \bullet \quad D\in O(O,O A)\Rightarrow O D<O A $$ 

 $$ \bullet \quad O D<O A\Rightarrow D\in O(O,O A) $$ 

 $$ \bullet \quad D\notin O(O,O A)\Rightarrow O D>O A $$ 

 $$ \bullet \quad O D>O A\Rightarrow D\notin O(O,O A) $$ 

### H.7. Acute and obtuse angles

$\angle ABC$: acute $\Rightarrow \angle_0ABC < \pi/2$

 $$ \bullet \quad \pi>\angle_{2}(ABC)>\pi/2,\operatorname{circ}O A B C\Rightarrow\omega(O A C)=\omega(B C A) $$ 

 $$ \bullet \quad \pi>\angle_{2}(ABC)>\pi/2,\:H\colon{\mathrm{o r t h o c e n t e r~o f~}}P(ABC)\Rightarrow\omega(AHC)=\omega(ABC) $$ 

• G: centroid of  $ P(ABC) \Rightarrow G \in P(ABC) $

• I: incenter of  $ P(ABC) \Rightarrow I \in P(ABC) $

•  $ P(ABC) $: acute  $ \Rightarrow $ O, H  $ \in $  $ P(ABC) $

• col $B$ $D$ $C$, ncol $A$ $B$ $D$, $AB = AD$, $\angle ABC$: acute $\Rightarrow \eta(DBC) = -1$

• col $B$ $D$ $C$, ncol $A$ $B$ $D$, $AB = AD$, $\angle ABC$: obtuse $\Rightarrow \eta(DBC) = 1$

•  $ \operatorname{col} B D C, \angle_0(ABC) < \angle_0(ADC) \Rightarrow \eta(DBC) = -1 $

• midpoint $M B C$, col $A X B$, $X M \perp B C$, $A B > A C \Rightarrow \eta(A X B) = 1$

• midpoint $M$ $B$ $C$, col $A$ $X$ $B$, $XM$ $\perp$ $BC$, $AB < AC \Rightarrow \eta(XAB) = 1$

### H.8. Some inequalities

•  $ \eta(ABC) = 1 \Rightarrow AC > AB $

 $$ \bullet \quad \eta(ABC)=1\Rightarrow AC=AB+BC $$ 

 $$ \bullet \quad \operatorname{c o l}A B C,A C>A B,A C>B C\Rightarrow\eta(A B C)=1 $$ 

 $$ \bullet \quad \omega(B A D)=\omega(B A C)=\omega(D A C)\Rightarrow\angle_{0}(B A D)<\angle_{0}(B A C),\angle_{0}(D A C)<\angle_{0}(B A C) $$ 

 $$ \bullet \quad \angle_{0}(B A D)<\angle_{0}(B A C),\;\angle_{0}(D A C)<\angle_{0}(B A C)\Rightarrow\omega(B A D)=\omega(B A C)=\omega(D A C) $$ 

 $$ \bullet \quad \Rightarrow A B+B C\geq A C. $$ 

 $$ \bullet \quad A B+B C=A C\Rightarrow\operatorname{c o l}A\;B\;C,\eta(A B C)=1 $$ 

 $$ \bullet \quad \operatorname{col}B C D,\operatorname{col}A O D,O A=O B,O B=O C,P(ABC):acute,AB<AC\Rightarrow BD>DC $$ 

 $$ \bullet \quad \operatorname{col}B C D,\operatorname{col}A O D,O A=O B,O B=O C,\;\angle_{0}(B A C)>\pi/2,A B<A C\Rightarrow B D<D C $$ 

 $$ \operatorname{col}A B C,\eta(B A C)=-1,C A>B A\Rightarrow\eta(A B C)=1 $$ 

 $$ \begin{aligned}\eta(ACB)=1,\eta(ADB)=1\Rightarrow\eta(CAD)=-1\end{aligned} $$ 

 $$ \bullet \quad A B\perp B C\Rightarrow A C>A B,A C>B C $$ 

 $$ \bullet \quad A B>A C\Rightarrow\angle_{0}(A C B)>\angle_{0}(A B C) $$ 

 $$ \bullet \quad \angle_{0}(A C B)>\angle_{0}(A B C)\Rightarrow A B>A C $$ 

### H.9. General  $ \omega $ and  $ \eta $ deduction rules

 $$ \bullet \quad \omega(A B C)=\omega(B C D),\;\omega(B C D)=\omega(C D A)\Rightarrow\omega(D A B)=\omega(C D A) $$ 

 $$ \angle_{2}(ABC)>0\iff\omega(ABC)=1 $$ 

 $$ \bullet \quad \angle_{2}(A B C)<0\iff\omega(A B C)=-1 $$ 

 $$ \bullet \quad \Rightarrow\angle_{0}(ABC)+\angle_{0}(BCA)+\angle_{0}(CAB)=\pi $$ 

 $$ \bullet \quad \eta(BCX)=1\Rightarrow\angle_{2}(ACX)=\angle_{2}(ABC)+\angle_{2}(CAB) $$ 

 $$ \bullet \quad \mathrm{c i r c~O~A~B~C},\;\omega(B O A)=\omega(C O B)\Rightarrow\omega(A B C)=\omega(B O A) $$ 

 $$ \bullet \quad \eta(C A B)=-1,\eta(A C B)=-1\Rightarrow\eta(A B C)=1 $$ 

 $$ \bullet \quad \eta(ABC)=1\Rightarrow\eta(CAB)=-1,\eta(ACB)=-1 $$ 

•  $ \eta(ABC) = 1 $,  $ \eta(BCD) = 1 \Rightarrow \eta(ABD) = 1 $,  $ \eta(ACD) = 1 $

 $$ \bullet \quad \operatorname{c o l}B X C,A X\perp B C,\angle_{0}(A B C)<\pi/2,\angle_{0}(A C B)<\pi/2\Rightarrow\eta(B X C)=1 $$ 

 $$ \bullet \quad \operatorname{c o l}B X C,\angle_{2}(B A X)=\angle_{2}(X A C)\Rightarrow\eta(B X C)=1 $$ 

• midpoint  $ M \setminus A \setminus B \Rightarrow \eta(AMB) = 1 $

 $$ \bullet \quad \eta(A D B)=\eta(A E C)=1\Rightarrow P(D E C B)\colon\operatorname{c o n v e x} $$ 

•  $ X \notin O(ABC) $,  $ \omega(XAB) = \omega(CAB) $, cyclic  $ A\,B\,C\,D $,  $ \text{col}\,X\,A\,D $,  $ \angle 0(CBA) > \angle 0(CAX) \Rightarrow \eta(XDA) = 1 $

 $$ \bullet \quad X\notin O(A B C),\;\omega(X A B)=\omega(C A B),\;cyclic\;A\;B\;C\;D,\;col\;X\;A\;D,\;\angle_{0}(B C A)+\angle_{0}(X A B)<\pi\Longrightarrow\eta(X D A)=1 $$ 

•  $ X \notin O(ABC) $,  $ \omega(XAB) = \omega(CAB) $, cyclic  $ A\,B\,C\,D $,  $ \text{col}\,X\,A\,D $,  $ \angle_0(CBA) < \angle_0(CAX) \Rightarrow \eta(XAD) = 1 $

 $$ \bullet \quad X\notin O(A B C),\;\omega(X A B)=\omega(C A B),\;cyclic\;A\;B\;C\;D,\;col\;X\;A\;D,\;\angle_{0}(B C A)+\angle_{0}(X A B)>\pi\Longrightarrow\eta(X A D)=1 $$ 

 $ X \notin O(ABD) $,  $ \text{col } A \cap B $,  $ \text{col } X \cap A \cap D $,  $ \angle_0(XAB) < \pi/2 \Rightarrow \eta(XDA) = 1 $

),  $ \text{col } A \otimes B $,  $ \text{col } X \otimes D $,  $ \angle_0(XAB) > \pi/2 \Rightarrow \eta(XAD) = 1 $

 $$ X\in O(ABC),col A X B\Rightarrow\eta(AXB)=1 $$ 

•  $ \angle_2XBA + \angle_2XBC = \omega(XBA)\pi $,  $ \angle_2XCA + \angle_2XCB = \omega(XCA)\pi \Rightarrow X \notin O(ABC) $ (X will be the excenter relative to  $ A $:  $ X == I_A $)

