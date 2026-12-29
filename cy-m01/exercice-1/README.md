# F1-17 – Protection d'un texte alphabétique

## 1. Présentation de la méthode

Ce projet propose une méthode réversible de protection d'un texte alphabétique appelée **l'échange par paires**.

Le principe consiste à diviser les 26 lettres de l'alphabet en 13 paires. Chaque lettre est remplacée par l'autre lettre de sa paire.

Cette méthode garantit une correspondance unique entre chaque lettre originale et sa lettre protégée.

## 2. Principe de chiffrement

L'alphabet est divisé en 13 paires :

```text
AB CD EF GH IJ KL MN
OP QR ST UV WX YZ
```

Les correspondances sont les suivantes :

- A ↔ B
- C ↔ D
- E ↔ F
- G ↔ H
- I ↔ J
- K ↔ L
- M ↔ N
- O ↔ P
- Q ↔ R
- S ↔ T
- U ↔ V
- W ↔ X
- Y ↔ Z

Chaque lettre est remplacée par l'autre lettre de sa paire. La même règle s'applique aux lettres majuscules et minuscules.

## 3. Exemple de chiffrement et de déchiffrement

Prenons le message suivant :

**Message original :**

```text
BONJOUR
```

En appliquant les correspondances :

- B devient A
- O devient P
- N devient M
- J devient I
- O devient P
- U devient V
- R devient Q

**Message protégé :**

```text
APMIPVQ
```

En appliquant à nouveau la même méthode, on retrouve le message initial.

**Message déchiffré :**

```text
BONJOUR
```

## 4. Bijection et réversibilité

### Bijection

Chaque lettre de l'alphabet apparaît une seule fois dans les 13 paires. Ainsi, chaque lettre possède une correspondance unique.

Deux lettres différentes ne peuvent donc pas être remplacées par la même lettre. La méthode respecte la propriété de bijection.

### Réversibilité

La méthode est une involution : appliquer deux fois la même transformation permet de retrouver le texte original.

Par exemple :

```text
A → B → A
C → D → C
```

La propriété fondamentale est :

```text
proteger(proteger(message)) == message
```

## 5. Exécution des tests

Pour exécuter les tests automatisés, ouvrir un terminal dans le dossier `cy-m01/exercice-1/`, puis lancer :

```bash
python3 -m unittest
```

La suite de tests doit vérifier :

- Le chiffrement des lettres.
- Le déchiffrement du message protégé.
- La réversibilité de la méthode.
- L'absence de collisions entre les lettres.
- Les cas limites, notamment les textes vides et les différents types de caractères pris en charge.
