# Exemples d'utilisation

Ce fichier contient des exemples d'expressions mathématiques que vous pouvez utiliser pour tester la calculette.

## Exemples basiques

### Nombres simples
```
42 =
0 =
999 =
```

### Addition et soustraction
```
10 + 5 =
20 - 8 =
100 + 200 + 300 =
50 - 20 - 10 =
```

### Multiplication, division et modulo
```
6 * 7 =
100 / 4 =
17 % 5 =
2 * 3 * 4 =
```

## Exemples avec priorité

### Priorité des opérateurs
```
2 + 3 * 4 =
10 - 2 * 3 =
100 / 5 + 10 =
20 + 30 / 3 =
```

### Avec parenthèses
```
(2 + 3) * 4 =
(10 - 2) * 3 =
(100 / 5) + 10 =
2 * (3 + 4) =
```

## Exemples avec nombres négatifs

### Nombres négatifs simples
```
-5 =
-100 =
-1 + 1 =
```

### Double négation
```
--5 =
12 - -5 =
-10 + -5 =
```

### Avec parenthèses
```
-(5 + 3) =
-(-5) =
-(10 - 3) =
```

## Exemples complexes

### Expressions imbriquées
```
((2 + 3) * 4) + 5 =
2 * (3 + (4 * 5)) =
((10 + 5) * 2) - (3 * 4) =
```

### Combinaisons avancées
```
100 / (2 + 3) =
(20 - 5) * (3 + 2) =
50 % (3 * 4) =
```

### Expressions longues
```
1 + 2 + 3 + 4 + 5 + 6 + 7 + 8 + 9 + 10 =
100 - 10 - 10 - 10 - 10 - 10 =
2 * 2 * 2 * 2 * 2 =
```

## Exemples avec espaces

### Espaces variés
```
1+2 =
1 + 2 =
1  +  2 =
1     +     2 =
```

### Espaces et parenthèses
```
( 5 + 3 ) * 2 =
(5+3)*2 =
( 5 + 3 ) * ( 2 + 1 ) =
```

## Cas limites

### Zéro
```
0 + 0 =
0 * 100 =
100 - 100 =
0 / 1 =
```

### Grands nombres
```
9999 + 1 =
1000000 / 1000 =
999 * 999 =
```

## Comment utiliser ces exemples

1. Copiez les expressions qui vous intéressent dans un fichier texte
2. Exécutez la calculette avec ce fichier:
   ```bash
   ./calculette.exe mon_fichier.txt
   ```

## Créer vos propres tests

Vous pouvez créer vos propres fichiers de test en suivant ces règles:

1. Une expression par ligne (ou plusieurs sur la même ligne)
2. Chaque expression doit se terminer par `=`
3. Les espaces sont optionnels
4. Les expressions peuvent être aussi complexes que vous le souhaitez

### Exemple de fichier de test personnalisé

```
# Mes tests personnalisés
10 + 20 =
(5 * 5) - 10 =
100 / (2 + 3) =
```

Sauvegardez ce contenu dans `mes_tests.txt` et exécutez:
```bash
./calculette.exe mes_tests.txt
```
