# REDUCIBILITY IN THE FOUR-COLOR THEOREM 

Neil Robertson*1Department of Mathematics Ohio State University 231 W. 18th Ave.Columbus, Ohio 43210, USA 

Daniel P. Sanders2School of Mathematics Georgia Institute of Technology Atlanta, Georgia 30332, USA 

Paul Seymour 

Bellcore 

445 South St.

Morristown, New Jersey 07960, USA 



and 

Robin Thomas *3School of Mathematics Georgia Institute of Technology Atlanta,Georgia 30332, USA 

## ABSTRACT 

We give details of the "reducibility" part of our proof of the Four Color theorem [1].

29 March 1995Revised 27 January 1997

### 1. CONFIGURATIONS 

We assume familiarity with [1]. The purpose of this manuscript is to provide more details about the proof of [1, theorem (3.2)]. As a first step we need to explain how configurations are stored.



Let R be a circuit with vertices 1,2,.. .,r in order, let $e_{1},e_{2},\ldots,e_{r}$ be the edges of R, in order and such that for $i\;=\;2,3,\ldots,r$ , the ends of $e_{i}$ are i and $i-1$ . Let $\kappa,\lambda\;:\;E(R)\;\rightarrow\;\{-1,0,1\}$ betwo colorings of R. We say that κ and λ are similar if $\{\kappa^{-1}(-1),\kappa^{-1}(0),\kappa^{-1}(1)\}\;=\;\{\lambda^{-1}(-1),\lambda^{-1}(0),\lambda^{-1}(1)\}$ . We say that κ is canonicalif either $\kappa(e)=0$ for every edge e of R, or there exists an integer k such that $1\leq k<r$ $\kappa(e_{r})\;=\;\kappa(e_{r-1})\;=\;\cdot\cdot\cdot\;=\;\kappa(e_{k+1})\;=\;0$ and $\kappa(e_{k})\;=\;1$ . Clearly every coloring of R is similar to a unique canonical coloring. The code of a coloring $\kappa:E(R)\rightarrow\{-1,0,1\}$ is $\textstyle\sum_{i=1}^{r}\kappa^{\prime}(e_{i})3^{i-1}$ ,where $\kappa^{\prime}$ is the canonical coloring similar to κ.

Let K be a configuration, let G be the free completion of K with ring R, and let either X be empty or a contract for K. Let the vertices of G be 1,2,. ..,n, where 1,$2,\ldots,r$ are the vertices of R in clockwise order around the infinite region of G. Let ${\mathcal{C}}(K)$ be the set of all restrictions to $E(R)$ of tri-colorings of G, and let ${\mathcal{C}}^{\prime}(K)$ be the maximal consistent subset of $\mathcal{C}^{*}-\mathcal{C}(K)$ ,where $\mathcal{C}^{*}$ is the set of all mappings of $E(R)\to\{-1,0,1\}$ A matrix $A=\left(a_{i,j}\right)$ is a configuration matrix of K if 



(i)for $i=1,2,\ldots,n,\;a_{i,0}$ is the degree of vertex i of G, and $a_{i,1},a_{i,2},\ldots,a_{i,a_{i,0}}$ are the neighbors of i listed in clockwise order as they appear around $i;$ moreover, if $i\leq r$ then $a_{i,1}$ and $a_{i,a_{i,0}}$ belong to $V(R)$ 



(ii)$a_{0,0}=n\mathrm{a n d}a_{0,1}=r,$ 

$a_{0,2}$ $a_{0,3}$ ${\mathcal{C}}(K)$ ${\mathcal{C}}^{\prime}(K)$ .,respectively,

(iv)$a_{0,4}=|X|$ ,and $X=\{f_{1},f_{2},\ldots,f_{k}\}$ ,where $k=\left|X\right|$ ,and for $i=1,2,\ldots,k,\;f_{i}$ has 

ends a0,2i+3 and $a_{0,2i+4}$ 

Each of the 633 good configurations is presented in terms of a configuration matrix, and so we need to verify that an input matrix is indeed a configuration matrix of some configuration. Let r and n be integers, let $A=\left(a_{i,j}\right)$ be an integer matrix with rows corresponding to $i=0,1,\ldots,n$ , and let us consider the following conditions, where for notational convenience we put $d_{i}=a_{i,0}$ 



$$2\leq r<n, 1$$

$$3\leq d_{i}\leq n-1$$

$$i=1,2,\ldots,r,$$

$$5\leq d_{i}\leq n-1$$

$$i=r+1,r+2,\ldots,n $$

$$1\leq a_{i,j}\leq n{\mathrm{~f o r~}}i=1,2,\ldots,n{\mathrm{~a n d~}}j=1,2,\ldots,d_{i},$$

(4) if $i=1,2,\ldots,r$ ,then $a_{i,1}=i+1{\mathrm{~(o r~1~i f~}}i=r{\mathrm{)}},\;a_{i,d_{i}}=i-1{\mathrm{~(o r~}}r{\mathrm{~i f~}}i=1{\mathrm{)}}$ ,and 

$r+1\leq a_{i,j}\leq n{\mathrm{~f o r~}}j=2,3\ldots,d_{i}-1.$ 



$$d_{1}+d_{2}+\cdots+d_{n}=6n-6-2r,$$

(6) for every $i=r+1,r+2,\ldots,n$ there exist at most two integers j such that $a_{i,j}>r$ and $a_{i,j+1}\leq r$ ,and if there are two then $a_{i,j+2}>r$ for both such integers (where $a_{i,d_{i}+1}$ and $a_{i,d_{i}+2}$ mean $a_{i,1}$ and $a_{i,2}$ , respectively), and 

(7) let $i=1,2,\ldots,n$ , let j = 1,2,. . .,di −1if i ≤ r and j = 1,2, . . .,d if ii > r, and let $k=a_{i,j}$ . Then there exists an integer p such that $a_{i,j+1}=a_{k,p}~(\mathrm{o r}~a_{i,1}=a_{k,p}$ if $j=d_{i})$ ,and $i=a_{k,p+1}{\mathrm{~(o r~}}i=a_{k,1}{\mathrm{~i f~}}p=d_{k}$ ,in which case $k>r)$ 

(1.1) Let r, n and $A=\left(a_{i,j}\right)$ satisfy (1)-(7). Then there exist a configuration K and a free completion G of K with ring R such that (i) and (ii) hold.

Proof. It is straightforward to construct a graph G with vertex-set $\{1,2,\ldots,n\}$ such that for $i=1,2,\ldots,n$ ,the neighbors of i are $a_{i,1},a_{i,2},\ldots,a_{i,d_{i}}$ . From (7) we deduce that the cyclic orderings $a_{i,1},a_{i,2},\ldots,a_{i,d_{i}}$ of the neighbors of i for $i=1,2,\ldots,n$ define an embedding of G into a surface Σ such that every face is a triangle, except one bounded by 

a circuit R. By (4) the vertices of R are 1,2,.. .,r in order. From (5) we deduce by Euler s formula that Σ is the sphere, and so G may be regarded as a near-triangulation. Let K be defined by $G(K)=G\backslash V(C)$ ,and for $v\in V(K)$ let $\gamma_{K}(v)=d_{G}(v)$ . We claim that K is a configuration. By (4) R is an induced circuit of G, and hence $G(K)$ is connected.Thus $G(K)$ is a near-triangulation, and we must verify conditions (i),(ii) and (iii) in the definition of a configuration. Condition (i) follows from (6), condition (ii) follows from (2),because every vertex on the infinite region of $G(K)$ is adjacent to a vertex of $R,$ and (iii)follows from (1), because r is the ring-size of K.



### 2. EXTENDABLE COLORINGS 

The objective of this section is to explain how we compute $\mathcal{C}(K)$ .We compute all tricolorings of G and record their restrictions to $E(R)$ . We first number the edges of G as $e_{1},e_{2},\ldots,e_{m}$ ,where $m=3(n-1)-r$ and the edges of R are $e_{1},e_{2},\ldots,e_{r}$ . All that matters for the correctness is that $e_{m}$ and $e_{m-1}$ are on a common triangle. Using the algorithm below we compute all mappings c :$E(G)-E(R)\to\{1,2,4\}$ ·such that $c(e_{m})=1$ 1$c(e_{m-1})=2$ and $c(e)\neq c(f)$ if e and f are on a common triangle. During the course of the algorithm we maintain a variable $F_{i}$ defined for $i<m-1$ as the set of all $c(e_{j})$ such that_$j>i$ and $e_{i}$ and $e_{j}$ are on a common triangle. At the begining we set $c(e_{m})=1$ $c(e_{m-1})=2,\;F_{m-1}=\{1,4\}$ and_$j=m-1$ , and keep repeating steps 1, 2, 3 below.

Step 1. While $c(e_{j})\in F_{j}$ we keep repeating steps (i) and (ii) below.

(i) Double $c(e_{j})$ _,and 

(ii) while $c(e_{j})=8$ repeat the following steps:

(a) if_$j\geq m-1$ terminate computation,

(b) increase j by one and double $c(e_{j})$ 

Step 2.If $j=r+1$ then a tri-coloring of G can be read off from c. Record the code of its restriction to $E(R)$ . Double $c(e_{j})$ and while $c(e_{j})=8$ repeat steps (a) and (b) above.Step 3.If_$j>r+1$ decrease j by one, set $c(e_{j})=1$ , and compute $F_{j}$ 

We record the codes of restrictions of tri-colorings of G to $E(R)$ in an array called "live”,so that fori= 0,1, .. .,(3r−1−1)/2,$\mathrm{l i v e}[i]=0$ if some (and hence every) coloring of $E(R)$ with code i is the restriction to $E(R)$ of a tri-coloring of G, and $\mathrm{l i v e}[i]=1$ otherwise.

### 3. CONSISTENT SETS 

We now explain how we compute ${\mathcal{C}}^{\prime}(K)$ . Let K,G, R,C be as in Section 1. We say that a coloring κ of R is balanced if $|\kappa^{-1}(-1)|,|\kappa^{-1}(0)|,|\kappa^{-1}(1)|$ and r all have the same parity.It is easy to see that every member of ${\mathcal{C}}^{\prime}(K)$ is balanced. Let $M=\{(m_{1},\mu_{1}),(m_{2},\mu_{2}),\ldots$ ,$(m_{k},\mu_{k})\}$  be a signed matching in R. We say that M is balanced if $r-\textstyle\sum_{i=1}^{k}(\mu_{i}-1)/2$ is even. Let $\mathcal{C}_{0}=\mathcal{C}^{*}-\mathcal{C}(K)$ ,and let $\mathcal{M}_{0}$ be the set of all balanced signed matchings in R.Let $i\geq0$ be an integer, and assume that $\mathcal{M}_{0},\mathcal{M}_{1},\dots,\mathcal{M}_{i}$ and $\mathcal{C}_{0},\mathcal{C}_{1},\ldots,\mathcal{C}_{i}$ have already been defined. Define $\mathcal{M}_{i+1}$ to be the set of all signed matchings $M\in\mathcal{M}_{i}$ such that $\mathcal{C}_{i}$ contains every coloring κ of R that θ-fits M for some $\theta\in\{-1,0,1\}$ ,and let $\mathcal{C}_{i+1}$ bethe set of all colorings $\kappa\in\mathcal{C}_{i}$ such that for every $\theta\in\{-1,0,1\}$ there is a signed matching $M\in\mathcal{M}_{i+1}$ such that κ θ-fits M.We need the following proposition.

(3.1)$\mathit{I f}\mathcal{C}_{i}=\mathcal{C}_{i+1}$ ,then $\mathcal{C}^{\prime}(K)=\mathcal{C}_{i}$ 

Proof. We first show that $\mathcal{C}_{i}$ is consistent. To this end we notice that $\mathcal{M}_{i+1}=\mathcal{M}_{i+2}$ Let $\kappa\in\mathcal{C}_{i}$ ,and let $\theta\in\{-1,0,1\}$ Since $\kappa\in\mathcal{C}_{i+1}$ we deduce that there exists a signed matching $M\in\mathcal{M}_{i+1}$ such that κ θ-fits M.Since $M\in\mathcal{M}_{i+2}$ by the above observation, if a coloring κ′ θ-fits M, then $\kappa^{\prime}\in\mathcal{C}_{i+1}=\mathcal{C}_{i}$ ,as desired.



To complete the proof we must show that ${\mathcal{C}}^{\prime}(K)\subseteq{\mathcal{C}}_{j}$ for all $j=0,1,\ldots$ . We proceed 

by induction. Clearly ${\mathcal{C}}^{\prime}(K)\subseteq{\mathcal{C}}_{0}$ . Assume now that ${\mathcal{C}}^{\prime}(K)\subseteq{\mathcal{C}}_{j}$ for some integer $j\geq0$ ;we wish to show that if $\kappa\in\mathcal{C}_{j}-\mathcal{C}_{j+1}$ ,then κ$\not\in{\mathcal{C}}^{\prime}(K)$ . Let κ be as stated. Then there exists $\theta\in\{-1,0,1\}$ ·such that κ θ-fits no $M\in\mathcal{M}_{j+1}$ . If κ θ-fits no signed matching in R then $\kappa\not\in\mathcal{C}^{\prime}(K)$ ,and so we may assume that κ θ-fits a signed matching M.If $M\not\in\mathcal{M}_{0}$ ,then κ is unbalanced, and hence $\kappa\not\in\mathcal{C}^{\prime}(K)$ . We may therefore assume that $M\in\mathcal{M}_{0}$ . Then $M\in\mathcal{M}_{k}-\mathcal{M}_{k+1}$ for some integer k with $0\leq k\leq j$ .Hencethere exists $\theta^{\prime}\in\{-1,0,1\}$ and a coloring κ′ Ck θ-fitting M. By replacing $\kappa^{\prime}$ by a similar coloring if necessary we may assume that $\theta=\theta^{\prime}$ . Since $\kappa^{\prime}\not\in{\mathcal{C}}^{\prime}(K)$ by the induction hypothesis, we deduce that $\kappa\not\in\mathcal{C}^{\prime}(K)$ ,as desired.



To compute ${\mathcal{C}}^{\prime}(K)$ we iteratively compute $\mathcal{M}_{i}$ and $\mathcal{C}_{i}$ until $\mathcal{C}_{i}=\mathcal{C}_{i+1}$ . Instead of $\mathcal{C}_{i}$ we compute the codes of members of $\mathcal{C}_{i}$ , and store this information by updating the array $ \text{"}l i v e\text{"}$ . To complete the description we need to explain how we store and compute $\mathcal{M}_{i}$ To this end we need the following definitions. Let $M=\{{\big(}m_{1},\mu_{1}{\big)},{\big(}m_{2},\mu_{2}{\big)},\ldots,{\big(}m_{k},\mu_{k}{\big)}\}$ be a signed matching in R, where for $i=1,2,\ldots,k,m_{i}=\{a_{i},b_{i}\},b_{i}<a_{i}$ and $a_{1}=$ max $\{a_{1},a_{2},\ldots,a_{k}\}$ . We define the code of M to be $\textstyle\sum_{i=1}^{k}\left(3^{a_{i}-1}+\mu_{i}3^{b_{i}-1}\right)$ if $a_{1}\:<\:r$ and $\begin{array}{r}{(3^{r}-1)/2-\sum_{i=1}^{k}\left(3^{a_{i}-1}+(3-\mu_{i})3^{b_{i}-1}/2\right)}\end{array}$ otherwise. We define $(h_{2},h_{3},\ldots,h_{k})$ ,the choice sequence of M, by $h_{i}=2(3^{a_{i}-1}+\mu_{i}3^{b_{i}-1})$ if $a_{1}\;<\;r$ and $h_{i}=3^{a_{i}-1}+\mu_{i}3^{b_{i}-1}$ otherwise. The following is straightforward to verify.



(3.2) Let M be a signed matching with code c and choice sequence $(h_{2},h_{3},\ldots,h_{k})$ . Then $\begin{array}{r}{\left\{\left|c+\sum_{i=2}^{k}\epsilon_{i}h_{i}\right|\colon\epsilon_{i}\in\{0,1\}\right\}}\end{array}$ is the set of codes of all colorin gs of R that θ-fit M for some $\theta\in\{-1,0,1\}$ . Moreover, let $a_{1}$ be as above, and let κ be a canonical coloring θ-fftting M for some $\theta\in\{-1,0,1\}$ ·. Let the code of κ be $\begin{array}{r}{d=c+\sum_{i=2}^{k}\epsilon_{i}h_{i}}\end{array}$ :,where $\epsilon_{i}\in\{0,1\}$ for i = 2,3, . . . ,k. If _$a_{1}<r$ then $\theta=0$ .If $a_{1}=r$ then $\theta=1{\it~i f~}d<0$ ,and $\theta=-1{\it~i f~}d>0$ 

The function "augment" generates all the membersof $\mathcal{M}_{0}$ always in the same order,

say $M_{1},M_{2},\ldots,M_{p}$ . We use the bits of the array "real” to store $\mathcal{M}_{i};$ ;that is, after the ith iteration the jth bit of "real" is 1 if and only if $M_{j}\in\mathcal{M}_{i}$ :. To update "real” we run through all bits of "real"that are currently set to 1, generate all the codes of colorings as in (3.2), and if for some of them the corresponding entry in "live" is zero, we set the current bit of "real" to zero. Also,if none of the corresponding entries of "live" are zero, we mark each such entry by θ, where θ is as in the second half of (3.2). To update "live”(that is,to compute $\mathcal{C}_{i+1}$ from $\mathcal{C}_{i})$ we run through all nonzero entries of "live" and set to zero all those that were not marked by every $\theta\in\{-1,0,1\}$ (except live[0],which is exceptional.

### 4. CONTRACTS 

It remains to explain how we verify that a proposed contract is indeed a contract. Let K, G, R be as in Section 1, and let X be a contract for K as specified by condition (iv) in the definition of a configuration matrix. Most of the conditions in the definition of a contract are straightforward to verify, and so we only explain how we check that no coloring in ${\mathcal{C}}^{\prime}(K)$ is the restriction to $E(R)$ of a tri-coloring of G modulo X. We do that by computing all tri-colorings of G modulo X using an algorithm similar to the one described in Section 2. More precisely,the algorithm runs as follows. Let e1, e2,. . .,$e_{m}$ be the numbering of $E(G)$ described in Section 2. We compute a mapping c :$E{\big(}G{\big)}-X\to\{1,2,4\}$ such that cc defined   by $c^{\prime}(e)=\lfloor c(e)/2\rfloor-1$ is a tri-coloring of G modulo X. For an integer i with $1\leq i\leq m$ and $e_{i}\not\in X$ let $D_{i}$ be the set of all $e_{j}$ , where $i<j\leq m$ and $e_{i}$ ,$e_{j}$ belong to a triangle none of whose edges belong to X. Let $S_{i}$ be the set of all $e_{j}$ ,where $i<j\leq m$ $e_{j}\;\not\in\;X$ ,and $e_{i}$ ,$e_{j}$ 1belong to a triangle whose third edge belongs to X. Let s be the maximum integer with $s\leq m$ and $e_{s}\not\in X$ , and let $s^{\prime}$ be the maximum integer with $s^{\prime}<s$ and $e_{s^{\prime}}\not\in X$ . During the course of the algorithm we maintain a variable $F_{i}$ defined for $i<s^{\prime}$ as $\{c(f)|f\in D_{i}\}\cup\bigcup\left\{\{1,2,4\}-\{c(f)\}|f\in\overline{{S}}_{i}\right\}$ . At the begining we set $c(e_{s})=1$ 

$c(e_{s'})=1,F_{s'}=\{4\}\cup\{c(f)\mid f\in D_{s'}\}\cup\bigcup\{\{1,2,4\}-\{c(f)\}\mid f\in S_{s'}\}$ and $j=s-1$ ,and keep repeating steps 1, 2, 3 below.



Step 1. While $c(e_{j})\in F_{j}$ we keep repeating steps (i) and (ii) below.

(i) Double (c $c(e_{j})$ ,and 

(ii) while $c(e_{j})=8$ repeat the following steps:

(a) set j to the smallest t $j^{\prime}$ with $s\geq j^{\prime}>j$ and e  X (or s +1 if no such $j^{\prime}$ exists),

(b) if $j\geq s$ terminate computation; otherwise double $c(e_{j})$ 

Step 2.If $j=1$ then c can be converted to a tri-coloring of G modulo X. Verify that its restriction to E(R) does not belong to ${\mathcal{C}}^{\prime}(K)$ .Double $c(e_{j})$ and while $c(e_{j})=8$ repeat steps (a) and (b) above.



Step 3. If $j>1$ decrease j by one, set $c(e_{j})=1$ , and compute Fj.

## ACKNOWLEDGEMENT 

We would like to express our thanks to Tom Fowler for reading this manuscript and the corresponding program.



## REFERENCE 

1. N. Robertson, D. P. Sanders, P. D. Seymour and R. Thomas, The Four-Colour Theorem, to appear in J. Combin. Theory Ser.B.



