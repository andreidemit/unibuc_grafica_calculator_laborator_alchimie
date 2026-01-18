# Laboratorul Alchimistului Medieval - Documentație Proiect

## 📋 Prezentare Succintă

**"Medieval Alchemist's Laboratory"** este un proiect de grafică 3D care recreează o scenă complexă și atmosferică a unui laborator de alchimist medieval. Implementat în OpenGL/GLUT, proiectul oferă o experiență vizuală imersivă cu iluminare dinamică, efecte atmosferice și multiple obiecte interactive din sticlă, lemn și metal.

---

## 🎨 Conceptul Proiectului

### Viziune Artistică
Proiectul își propune să capteze esența unui laborator medieval de alchimie, unde știința și magia se întâlnesc. Scena evocă atmosfera mistică a unui spațiu de lucru dintr-o epocă apusă, cu:
- **Lumini tremurătoare de lumânări** care proiectează umbre dansante
- **Lichide fluorescente** în vase de sticlă elaborate  
- **Praf suspendat în aer** care creează o atmosferă vintage
- **Obiecte vechi** - cărți, pergamente, ierburi uscate

### Abordare Tehnică
Folosind **OpenGL Fixed Pipeline**, proiectul combină:
- **Primitive geometrice GLUT** (sfere, cilindri, conuri, toruri, cuburi)
- **Sistem de iluminare multi-sursă** (până la 5 lumini simultane)
- **Efecte atmosferice** (ceață volumetrică, particule)
- **Animații procedurale** (flăcări, bule, praf)
- **Materiale realiste** (sticlă transparentă, lemn, metal)

---

## 🔧 Elemente Include (Punctual)

### 1. **Primitive GLUT/GLU Utilizate Efectiv în Cod**

#### Obligatorii (minimum 3 tipuri diferite) - 5 PRIMITIVE IMPLEMENTATE:

- ✅ **`glutSolidSphere`** - utilizată pentru:
  - Flăcările lumânărilor (interior alb-galben + exterior portocaliu)
  - Lichidele din vasele de sticlă (sfere pentru volum)
  - Particule de praf suspendate (200 particule animate)
  - Mânerele aurii ale sertarelor
  - Frunzele plantelor uscate

- ✅ **`gluCylinder`** (funcție GLU pentru cilindri cu capace) - utilizată pentru:
  - Picioarele mesei (4 cilindri verticali)
  - Corpurile lumânărilor din ceară
  - Fitilele lumânărilor
  - Suporturile metalice ale lumânărilor (bază + cupă)
  - Gâturile lungi ale vaselor de sticlă (flask și alembic)
  - Brațele curbe ale alambicului (multiple cilindri rotiți)
  - Tulpinile plantelor uscate (5 per buchet)
  - Pergamentele rulate (formă cilindrică)
  - Roluurile pergamentelor desfășurate

- ✅ **`glutSolidTorus`** - utilizată pentru:
  - Buzele vaselor de sticlă (inele decorative la vârful gâtului)
  - Sforile de legat ierburile atârnate

- ✅ **`glutSolidCube`** - utilizată pentru:
  - Blatul masiv al mesei de lucru
  - Cele 3 sertare ale mesei
  - Podeaua camerei (lemn masiv)
  - Cei 3 pereți ai camerei (spate, stânga, dreapta)
  - Grinzile de lemn de pe tavan
  - Coperțile cărților (atât închise cât și deschise)
  - Paginile cărților
  - Pergamentele desfășurate (formă plată)

- ✅ **`gluDisk`** (funcție GLU pentru discuri) - utilizată pentru:
  - Capacele cilindrilor (partea de jos și de sus)
  - Necesară pentru închiderea cilindrilor creați cu `gluCylinder`

**Notă**: Funcția `drawCone()` cu `glutSolidCone` este definită în cod dar **nu este apelată nicăieri**, deci conurile NU sunt folosite efectiv în scenă.

### 2. **Arhitectură Modulară**

Proiectul este organizat în **6 module principale**:

```
src/
├── config.h      - Configurații și constante globale
├── globals.h/cpp - Variabile globale și funcții utilitare
├── main.cpp      - Punct de intrare și bucla principală
├── render.h/cpp  - Sistem de randare și iluminare
├── input.h/cpp   - Gestionare input de la tastatură
└── obiect.h/cpp  - Implementare obiecte 3D
```

### 3. **Obiecte 3D Complexe**

#### Mobilier:
- **Masa de lucru** cu:
  - Blat din lemn masiv
  - 4 picioare robuste
  - 3 sertare cu mânere metalice aurii

#### Ustensile de Alchimie:
- **Vase de sticlă transparentă** (8 tipuri):
  - Balon rotund (round flask) cu lichide colorate
  - Alambic (alembic) cu gât curbat complex
  - Sticlă cu gât lung
  - Lichide fluorescente (verde neon, albastru, portocaliu, mov)

#### Surse de Lumină:
- **4 lumânări** funcționale cu:
  - Suporturi metalice din fier
  - Corp din ceară
  - Fitil negru
  - Flăcări animate cu efect tremurător

#### Cărți și Documente:
- **5 cărți vechi**:
  - 1 grimoar deschis pe masă
  - 4 cărți stivuite sau închise
  - Coperte colorate (roșu, albastru, maro)
  - Pagini gălbuite
  
- **4 pergamente**:
  - Rulat sau desfășurat
  - Aspect de hârtie veche

#### Ierburi și Plante:
- **8 buchete de ierburi** atârnate de grinzi
- Tulpini verzi uscate
- Frunze detaliate
- Legate cu sfoară

#### Structura Camerei:
- **Podea din lemn masiv**
- **3 pereți din piatră** (spate, stânga, dreapta)
- **Grinzi de lemn pe tavan**
- Dimensiuni: 20×20×8 unități

### 4. **Sistem de Iluminare Avansat**

#### 5 Surse de Lumină Simultanee:
1. **LIGHT0** - Lumina lunii (directionala, albăstruie)
2. **LIGHT1** - Lumânarea 1 (punctiformă, portocalie)
3. **LIGHT2** - Lumânarea 2 (punctiformă, portocalie)
4. **LIGHT3** - Lumânarea 3 (punctiformă, portocalie)
5. **LIGHT4** - Glow de la lichide (verde neon)

#### Caracteristici:
- **Atenuare patratica** pentru lumini punctiforme
- **Materiale speciale**:
  - Sticlă transparentă (alpha blending)
  - Lemn cu textură mată
  - Metal cu reflectare speculară
  - Lichide cu emisie luminoasă
- **Shadow simulation** prin iluminare corectă

### 5. **Efecte Atmosferice**

#### Ceață Volumetrică:
- Sistem de ceață exponențială (GL_EXP2)
- Densitate ajustabilă
- Conuri de lumină de la lumânări
- Toggle-able cu tasta 'F'

#### Sistem de Particule:
- **200 particule de praf** animate
- Mișcare browniana aleatorie
- Recirculare automată
- Transparență variabilă (alpha blending)

### 6. **Animații Procedurale**

#### Flăcări:
- Flicker sinusoidal + zgomot aleator
- 4 faze independente pentru fiecare lumânare
- Variație de intensitate 0.7-1.1
- Afectează direct luminile LIGHT1-4

#### Bule în Lichide:
- Faze de animație pentru 8 vase
- Simulare bullire/efervescență

#### Particule de Praf:
- Mișcare continuă cu viteze aleatorii
- Resetare la ieșire din cameră
- Lifetime management

### 7. **Sistem de Cameră Interactivă**

#### Controale Complete:
- **Săgeți ← →** : Rotație orizontală (beta)
- **Săgeți ↑ ↓** : Rotație verticală (alpha)
- **+ / -** : Zoom in/out (distanță 3-20 unități)
- **W / S** : Mișcare verticală (punct referință)
- **A / D** : Mișcare orizontală (punct referință)
- **SPACE** : Toggle animații
- **F** : Toggle ceață
- **L** : Toggle iluminare
- **ESC** : Ieșire

#### Limitări Camera:
- Distanță min: 3 unități
- Distanță max: 20 unități
- Nu coboară sub podea (Y > 0.5)

### 8. **Optimizări Tehnice**

#### Depth Testing și Blending:
- Layered rendering pentru transparență
- Depth mask management
- Multi-pass rendering (solid → transparent → particles)

#### Stencil Buffer:
- Pregătit pentru shadow volumes (viitor)

#### Matrici de Transformare:
- Stack management corect (glPush/PopMatrix)
- Transformări ierarhice pentru obiecte compuse

---

## 🌟 Justificare Originalitate

### 1. **Complexitate Scenă**
Spre deosebire de modelări simple (un singur obiect), acest proiect creează un **ecosistem 3D complet** cu:
- **30+ obiecte distincte** organizate spatial
- **Coerență tematică** (medieval, alchimie)
- **Storytelling vizual** (laboratorul are "personalitate")

### 2. **Sistem Multi-Iluminare Sofisticat**
- **5 surse de lumină simultane** (depășește cerințele standard)
- **Iluminare dinamică** sincronizată cu animații
- **Atenuare fizic realistă** (liniar + pătratic)
- **Combinație lumină rece + caldă** pentru contrast atmosferic

### 3. **Efecte Atmosferice Unice**
- **Sistem particule personalizat** (nu built-in)
- **Ceață volumetrică** cu conuri de lumină
- **Alpha blending stratificat** pentru realisme
- **Animații procedurale** (nu keyframe-uri)

### 4. **Materiale Diverse și Realiste**
- **Funcții specializate** pentru materiale:
  - `setGlassMaterial()` - transparență + speculară înaltă
  - `setWoodMaterial()` - difuz + low specular
  - `setMetalMaterial()` - high specular
- **Emisie luminoasă** pentru lichide fluorescente
- **Textură vizuală** prin variație de culori

### 5. **Arhitectură Software Profesională**
- **Separare clară** a responsabilităților (MVC-like)
- **Makefile** pentru build automation
- **Constante configurabile** în `config.h`
- **Cod documentat** cu comentarii descriptive
- **Scalabilitate** (ușor de adăugat obiecte noi)

### 6. **Interactivitate Extinsă**
- **10 comenzi de control** (nu doar rotație simplă)
- **Toggle-uri pentru efecte** (ceață, animații, lumini)
- **Feedback vizual** prin console la pornire
- **Limiti de siguranță** (camera nu "iese" din scenă)

### 7. **Detalii Estetice**
- **Obiecte compuse** (ex: lumânarea = suport + corp + fitil + flacără)
- **Variație procedurală** (fiecare vas are culoare diferită)
- **Acuratețe tematică** (grimoar deschis, pergamente desfășurate)
- **Simetrie intentionată** (4 picioare masă, grinzi paralele)

### 8. **Challenge-uri Tehnice Rezolvate**

#### Transparență Corectă:
```cpp
// Strategie multi-pass
1. Randare obiecte solide (depth write ON)
2. Randare obiecte transparente (depth write OFF, sorted)
3. Randare particule (additive blending)
```

#### Gestionare Lumini Dinamice:
```cpp
// Sincronizare flicker cu LIGHT sources
float intensity = candleFlicker[i];
GLfloat diffuse[] = { r*intensity, g*intensity, b*intensity };
glLightfv(GL_LIGHT1, GL_DIFFUSE, diffuse);
```

#### Generare Procedurală:
```cpp
// Particule cu comportament emergent
dustParticle.vx = randomFloat(-0.05f, 0.05f);
// + recirculare automată când iese din bounds
```

### 9. **Comparație cu Proiecte Standard**

| Criteriu | Proiect Standard | Acest Proiect |
|----------|------------------|---------------|
| **Primitive** | 3 tipuri | 5 tipuri (sphere, cylinder, torus, cube, disk) |
| **Obiecte** | 1-5 obiecte | 30+ obiecte |
| **Lumini** | 1-2 lumini | 5 lumini |
| **Animații** | Rotație simplă | 3 sisteme procedurale |
| **Efecte** | Fără | Ceață + particule |
| **Interactivitate** | Rotație | 10 controale |
| **Linii cod** | ~200-300 | ~1500+ linii |

### 10. **Potențial Extensii Viitoare**
Arhitectura permite adăugare facilă de:
- Shadow mapping real
- Skybox pentru fereastră
- Physic simulation (cărți cad)
- Particle effects (fum de la lumânări)
- Sound effects (ambiance)
- Day/night cycle
- Interactive objects (click pe obiecte)

---

## 📊 Statistici Proiect

- **Total linii cod**: ~1,500+
- **Fișiere sursă**: 11 (5 .cpp + 5 .h + 1 Makefile)
- **Funcții implementate**: 40+
- **Obiecte 3D**: 30+
- **Primitive utilizate efectiv**: 5 tipuri (sphere, cylinder, torus, cube, disk)
- **Surse lumină**: 5 simultane
- **Particule animate**: 200
- **Controale interactive**: 10 comenzi

---

## 🎯 Concluzii

**"Medieval Alchemist's Laboratory"** demonstrează:
1. **Stăpânirea conceptelor OpenGL fundamentale** (transformări, iluminare, materiale)
2. **Capacitate de design complex** (scenă coerentă, nu obiecte izolate)
3. **Implementare efecte avansate** (transparență, particule, animații)
4. **Arhitectură software calitativă** (modular, extensibil, documentat)
5. **Atenție la detalii artistice** (temă coerentă, atmosferă imersivă)

Proiectul depășește cerințele standard prin **integrarea multiplelor sisteme** (iluminare, animație, particule, input) într-o **experiență vizuală unitară** care povestește o istorisire vizuală.

---

## 📝 Notă Finală

Acest proiect nu este doar o colecție de primitive geometrice, ci o **scenă vie și atmosferică** care demonstrează înțelegerea profundă a:
- Pipeline-ului grafic OpenGL
- Matematicii transformărilor 3D
- Fizicii luminii și materialelor
- Design-ului software modular
- Esteticii vizuale în grafică pe calculator

**Originalitatea** constă în **integrarea holistică** a tuturor acestor elemente într-un tot coerent care evocă o lume credibilă și imersivă.
