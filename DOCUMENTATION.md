# Documentation Technique - Calculette

## Architecture du projet

### Vue d'ensemble

Le projet est structuré autour d'un **analyseur syntaxique descendant récursif** qui transforme une expression mathématique textuelle en un résultat numérique.

```
Fichier texte → Analyseur lexical → Analyseur syntaxique → Évaluateur → Résultat
```

## Composants principaux

### 1. Analyseur lexical (Lexer)

Responsable de la lecture caractère par caractère et de l'identification des tokens.

**Fonctions clés:**
- `lire_caractere()`: Lit le prochain caractère
- `passer_espace()`: Ignore les espaces blancs
- `consommer_caractere()`: Vérifie et consomme un caractère attendu

**Tokens reconnus:**
- Chiffres: `0-9`
- Opérateurs: `+`, `-`, `*`, `/`, `%`
- Parenthèses: `(`, `)`
- Terminateur: `=`

### 2. Analyseur syntaxique (Parser)

Utilise la descente récursive pour construire l'arbre syntaxique abstrait (AST) implicite.

**Hiérarchie des fonctions:**

```
salve()
  └── calcul()
       └── expression()
            └── terme()
                 └── facteur()
                      └── nombre()
                           └── nombre_non_signe()
```

### 3. Évaluateur

L'évaluation est effectuée **pendant le parsing** (évaluation à la volée).

## Grammaire détaillée

### Grammaire LL(1)

La grammaire est **LL(1)** (Left-to-right, Leftmost derivation, 1 lookahead), ce qui permet une implémentation par descente récursive simple.

```ebnf
salve             ::= calcul*
calcul            ::= expression "="
expression        ::= terme (op_add terme)*
terme             ::= facteur (op_mult facteur)*
facteur           ::= nombre
nombre            ::= ["-"] (nombre_non_signe | "(" expression ")")
nombre_non_signe  ::= "0" | chiffre_non_nul chiffre*
chiffre_non_nul   ::= "1" | "2" | "3" | "4" | "5" | "6" | "7" | "8" | "9"
chiffre           ::= "0" | chiffre_non_nul
op_add            ::= "+" | "-"
op_mult           ::= "*" | "/" | "%"
```

### Table de prédiction

| Non-terminal | Lookahead | Production |
|--------------|-----------|------------|
| expression | chiffre, -, ( | terme (op_add terme)* |
| terme | chiffre, -, ( | facteur (op_mult facteur)* |
| facteur | chiffre, -, ( | nombre |
| nombre | - | "-" (nombre_non_signe \| "(" expression ")") |
| nombre | chiffre, ( | nombre_non_signe \| "(" expression ")" |

## Algorithmes

### Parsing d'une expression

```
Algorithme: expression(analyseur)
Entrée: analyseur pointant sur le début d'une expression
Sortie: analyseur->le_nombre contient le résultat

1. terme(analyseur)
2. resultat ← analyseur->le_nombre
3. Tant que le_caractere est un op_add:
   a. Sauvegarder l'opérateur
   b. op_add(analyseur)
   c. terme(analyseur)
   d. Appliquer l'opérateur sur resultat et analyseur->le_nombre
   e. resultat ← résultat de l'opération
4. analyseur->le_nombre ← resultat
```

### Parsing d'un terme

```
Algorithme: terme(analyseur)
Entrée: analyseur pointant sur le début d'un terme
Sortie: analyseur->le_nombre contient le résultat

1. facteur(analyseur)
2. resultat ← analyseur->le_nombre
3. Tant que le_caractere est un op_mult:
   a. Sauvegarder l'opérateur
   b. op_mult(analyseur)
   c. facteur(analyseur)
   d. Appliquer l'opérateur sur resultat et analyseur->le_nombre
   e. resultat ← résultat de l'opération
4. analyseur->le_nombre ← resultat
```

## Gestion de la priorité

La priorité des opérateurs est gérée **structurellement** par la grammaire:

1. **Niveau le plus bas** (expression): `+`, `-`
2. **Niveau intermédiaire** (terme): `*`, `/`, `%`
3. **Niveau le plus haut** (facteur): nombres et parenthèses

### Exemple de dérivation

Pour `2 + 3 * 4`:

```
expression
├── terme (2)
│   └── facteur (2)
│       └── nombre (2)
├── op_add (+)
└── terme (3 * 4)
    ├── facteur (3)
    │   └── nombre (3)
    ├── op_mult (*)
    └── facteur (4)
        └── nombre (4)
```

Évaluation:
1. terme(2) → 2
2. terme(3 * 4) → 12
3. 2 + 12 → **14** ✅

## Gestion des erreurs

### Types d'erreurs détectées

1. **Erreur de fichier**
   - Fichier inexistant
   - Permissions insuffisantes

2. **Erreur syntaxique**
   - Caractère inattendu
   - Opérateur manquant
   - Parenthèse non fermée

3. **Erreur sémantique**
   - Division par zéro (non gérée actuellement)

### Mécanisme de gestion

```c
void consommer_caractere(t_analyseur* analyseur, char attendu){
    if(analyseur->le_caractere != attendu){
        printf("caractere trouve : %c, caractere attendu : %c\n", 
               analyseur->le_caractere, attendu);
        exit(-1);  // Arrêt immédiat
    }
    lire_caractere(analyseur);
}
```

## Complexité

### Complexité temporelle

- **Parsing**: O(n) où n = longueur de l'expression
  - Chaque caractère est lu exactement une fois
  - Chaque opération est effectuée en temps constant

### Complexité spatiale

- **Mémoire**: O(d) où d = profondeur maximale de récursion
  - Proportionnelle au nombre de parenthèses imbriquées
  - Exemple: `((((5))))` → d = 4

## Limitations actuelles

1. **Pas de nombres décimaux**: Seulement des entiers
2. **Pas de fonctions**: sin, cos, sqrt, etc.
3. **Pas de variables**: Impossible de définir `x = 5`
4. **Division entière**: `5 / 2 = 2` (pas 2.5)
5. **Pas de gestion de débordement**: Overflow possible
6. **Messages d'erreur basiques**: Pas de numéro de ligne

## Améliorations possibles

### Court terme

- [ ] Ajout de la gestion de division par zéro
- [ ] Meilleurs messages d'erreur avec position
- [ ] Support des nombres hexadécimaux (`0x...`)
- [ ] Support des nombres octaux (`0...`)

### Moyen terme

- [ ] Support des nombres à virgule flottante
- [ ] Ajout de fonctions mathématiques
- [ ] Support des constantes (`PI`, `E`)
- [ ] Mode interactif (REPL)

### Long terme

- [ ] Support des variables et affectations
- [ ] Optimisation des expressions constantes
- [ ] Génération de code (compilation)
- [ ] Machine virtuelle pour l'exécution

## Références

### Théorie des compilateurs

- **Dragon Book**: "Compilers: Principles, Techniques, and Tools" - Aho, Sethi, Ullman
- **Tiger Book**: "Modern Compiler Implementation in C" - Andrew W. Appel
- **Parsing Techniques**: Dick Grune & Ceriel J.H. Jacobs

### Ressources en ligne

- [Recursive Descent Parsing](https://en.wikipedia.org/wiki/Recursive_descent_parser)
- [LL Parser](https://en.wikipedia.org/wiki/LL_parser)
- [Operator Precedence](https://en.wikipedia.org/wiki/Order_of_operations)

## Glossaire

- **AST**: Abstract Syntax Tree (Arbre Syntaxique Abstrait)
- **BNF**: Backus-Naur Form (notation pour grammaires)
- **Lexer**: Analyseur lexical
- **Parser**: Analyseur syntaxique
- **Token**: Unité lexicale (nombre, opérateur, etc.)
- **Lookahead**: Caractère(s) suivant(s) examiné(s) sans être consommé(s)
- **LL(1)**: Left-to-right, Leftmost derivation, 1 lookahead
- **REPL**: Read-Eval-Print Loop (boucle interactive)
