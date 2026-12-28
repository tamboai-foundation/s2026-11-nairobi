\# F1-17 — Méthode et règle d'or



\*\*Responsable prévu :\*\* Abdoul-Hafiz DAOUDA SAIBOU  

\*\*Livrables :\*\* `methode.py` et ce document.



\## 1. Domaine et convention



Un message est une chaîne Python (`str`). Chaque lettre ASCII de A à Z ou

de a à z est remplacée par sa partenaire de même casse. Les autres caractères

(espaces, nombres, ponctuation, accents précomposés, emoji, contrôles, etc.)

sont conservés. Aucun caractère n'est supprimé ni ajouté. On ne normalise

pas Unicode : une lettre ASCII suivie d'un accent combinant est transformée

seulement sur sa partie ASCII; l'aller-retour conserve la chaîne exacte.



\## 2. Les 13 paires



| Paire | Correspondances |

|---|---|

| AB | A → B et B → A |

| CD | C → D et D → C |

| EF | E → F et F → E |

| GH | G → H et H → G |

| IJ | I → J et J → I |

| KL | K → L et L → K |

| MN | M → N et N → M |

| OP | O → P et P → O |

| QR | Q → R et R → Q |

| ST | S → T et T → S |

| UV | U → V et V → U |

| WX | W → X et X → W |

| YZ | Y → Z et Z → Y |



Les paires constituent une partition des 26 lettres : elles sont disjointes,

contiennent deux lettres chacune et couvrent l'alphabet exactement une fois.

La même construction est répétée en minuscules.



\## 3. Preuve de réversibilité



Soit f la fonction de transformation d'un caractère.



\- Si x est une lettre ASCII, f(x) est sa partenaire. Par construction,

&#x20; la partenaire de f(x) est x, donc f(f(x)) = x.

\- Si x est hors de cet alphabet, f(x) = x, donc f(f(x)) = x également.



Ainsi, pour tout caractère du domaine, \*\*f(f(x)) = x\*\*. La fonction f est une

involution, c'est-à-dire sa propre inverse.



Pour un message m = c₁ … cₙ, on définit F(m) = f(c₁) … f(cₙ). La fonction

conserve l'ordre et le nombre de caractères. En appliquant F une seconde fois,

on obtient F(F(m)) = f(f(c₁)) … f(f(cₙ)) = c₁ … cₙ = m. Le texte vide vérifie

aussi cette propriété.



\## 4. Preuve de l'absence de collision



Supposons que deux caractères x et y vérifient f(x) = f(y).

Appliquons f aux deux membres :



1\. f(f(x)) = f(f(y))

2\. x = y (propriété d'involution).



Donc, si x ≠ y, f(x) ≠ f(y). Aucune collision ne peut se produire.

La même preuve s'applique aux messages : si F(m₁) = F(m₂), appliquer F

aux deux membres donne m₁ = m₂. La méthode est bijective sur ses domaines

(caractères et chaînes), car F est sa propre inverse.



L'ensemble des lettres majuscules est permuté sur lui-même, celui des

minuscules aussi; les autres caractères restent identiques. Ces trois

ensembles étant disjoints, il n'existe pas de collision entre catégories.



\## 5. Exemple détaillé



| Original | B | O | N | J | O | U | R |

|---|---|---|---|---|---|---|---|

| Protégé | A | P | M | I | P | V | Q |

| Restauré | B | O | N | J | O | U | R |



`BONJOUR → APMIPVQ → BONJOUR`



\## 6. Choix techniques



\- Python et une table de correspondance commune de 52 lettres.

\- Validation des 13 paires (couverture exacte, aucune répétition).

\- Table en lecture seule, grâce à MappingProxyType, pour limiter les

&#x20; modifications accidentelles après sa construction.

\- Un seul algorithme de transformation, réutilisé à l'inverse.

\- Temps O(n) et mémoire O(n) pour construire une sortie de n caractères;

&#x20; taille de la table constante pour cet alphabet.

\- Pas de clé secrète pour cet exercice.



Cette substitution conserve les fréquences des lettres et se renverse

facilement quand les paires sont connues. Elle ne protège pas de véritables

données confidentielles et ne garantit ni intégrité ni authentification.



\*\*Point à valider par l'équipe :\*\* le guide CY-M01 (p. 7) exige une méthode

différente de celle vue en séance. Vérifier l'enregistrement de la séance 4

avant le choix définitif. Si l'échange par paires voisines y a été présenté,

retenir une alternative acceptée par Foundation (par exemple le miroir, si

non présenté) et adapter la table, la documentation ainsi que les exemples.



