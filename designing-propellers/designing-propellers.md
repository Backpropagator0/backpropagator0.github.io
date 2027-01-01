---
title: DIY 3D-Printed Propellers
---
Designing my own propellers and testing them against store-bought models.

<img src="photos/fixed-props.jpeg" width="51.0%"><img src="photos/folding-with-motor.jpeg" width="28.7%">

<img src="photos/folding-props.jpeg" width="40%"><img src="photos/folding-prop-hinge.jpeg" width="40%">

### Purpose of this project
In the past, I've had a lot of fun designing and building RC airplanes, from ones that crashed within seconds, to, more recently, some that have flown incredibly well. However, all of these aircraft flew with store-bought injection-molded nylon propellers. While these propellers are very cheap and aerodynamically optimized, I felt that it would be valuable to be able to 3D-print my own propeller designs. Even if they only performed to ~80% of store-bought ones, being able to print dozens of propellers of custom sizes at home would help to widen the scope of what I can do with my RC airplane projects. 

### Design Overview
I designed propellers of varying blade counts, diameters, and pitch measurements, which work well with a range of electric motors and aircraft sizes. I 3D-printed these propellers from PAHT-CF filament, composed mainly of PA12 Nylon and carbon fibers, giving the propellers enough margin in strength to withstand the centrifugal loads when spinning. I then tested these DIY propellers against store-bought propellers using a self-built test stand with the load cell of a kitchen scale, measuring their thrust output. 

### Key design considerations

The primary challenge I encountered was ensuring that the propellers were strong enough to withstand the centrifugal forces during operation. The largest propeller I made was 8 inches in diameter and experiences roughly 23 kg of force pulling on each of its 2 blades at full throttle. The tip of the blade experiences about 13,000g of acceleration and travels at ~110 m/s. Needless to say, it would be very bad if the blades were to break off while the propeller is spinning. To mitigate this, it was important to ensure that the cross-sectional area across each blade was large enough to withstand the outwards pull. On the 8x4 propeller, the narrowest section of the blade had a 36mm<sup>2</sup> cross-section, and this point experiences ~13 MPa of stress from centrifugal and thrust-bending forces. Using PAHT-CF filament's 92 MPa tensile strength, the propellers have a ~7x safety margin at full throttle. Note that this 92MPa figure from the filament data sheet is a best case scenario, so the true limit is likely weaker. 

In addition to cross-section and filament choice, I also had to consider 3D-printing orientation and slicing parameters for the propellers. Because 3D-printed objects are anisotropic, and are much weaker in the Z-direction at the bonds between layers, I had to print the propellers laying flat on the build plate, ensuring that continuous plastic extrusions ran in the direction of the forces that the propellers would experience. However, this meant that most of the airfoil profile would need to be printed on supports. Typically, the removal of 3D printed supports leaves behind a rough and imperfect surface, which would hurt the performance of the propellers. I addressed this by printing the support material out of ABS filament, which doesn't chemically bond well with the nylon that the propellers were made of, letting the supports come cleanly off the propellers once printed. 

Another thing I tried was designing folding versions of the different sizes of propellers. I modeled a hinge at the root of each blade, allowing it to fold smoothly backwards, which is really useful for avoiding damage to propellers when flying (and crashing) RC airplanes. The hinges printed very cleanly, but they made the challenge of maintaining a large cross-sectional area along the blade more challenging. My design ultimately had a 21mm<sup>2</sup> cross-section at its thinnest point, allowing for a ~4x safety margin in strength. 

Lastly, I annealed the propellers at ~100°C for 8 hours to help improve strength. While annealing provides only marginal benefits for the majority of filaments, in the case of PAHT-CF, it can apparently result in a noticeable increase in both strength and stiffness. The geometry of the propellers being relatively narrow also makes them less prone to warping, which is the primary downside of annealing. While I haven't tested or measured these improvements first-hand, I figured that annealing was unlikely to do any harm even if it didn't increase performance all that much. 

### Results

**My propellers**

| Version | Diameter (in) | Pitch (in) | Blades | Thrust (g) |
|---|---|---|---|---|
| 3.5x4.3x3 | 3.5 | 4.3 | 3 | 80 |
| 4x2.8x4 | 4 | 2.8 | 4 | 94 |
| 6x4x2 | 6 | 4 | 2 | 334 |
| 6x4.5x2 | 6 | 4.5 | 2 | 363 |
| 7x4x2 | 7 | 4 | 2 | 493 |
| 7x4x2-FOLD | 7 | 4 | 2 | 490 |
| 8x4x2 | 8 | 4 | 2 | 703 |
| 8x4x2-FOLD | 8 | 4 | 2 | 685 |

**Store-bought propellers**

| Version | Diameter (in) | Pitch (in) | Blades | Thrust (g) |
|---|---|---|---|---|
| 5x5x2 | 5 | 5 | 2 | 202 |
| 6x4x2 | 6 | 4 | 2 | 371 |
| 7x5x2 | 7 | 5 | 2 | 708 |

**Printed vs store-bought**

*Note that these comparisons used propellers of slightly different sizes and pitches.*

| Comparison | Printed (g) | Store-bought (g) | Difference |
|---|---|---|---|
| 6x4 vs 6x4 | 334 | 371 | −37 g (−10.0%) |
| 6x4.5 vs 6x4 | 363 | 371 | −8 g (−2.2%) |
| 8x4 vs 7x5 | 703 | 708 | −5 g (−0.7%) |

*My propellers seem about 10-15% worse than store-bought ones, considering the differences in size.*

**Folding vs fixed**

| Size | Fixed (g) | Folding (g) | Difference |
|---|---|---|---|
| 7x4 | 493 | 490 | −3 g (−0.6%) |
| 8x4 | 703 | 685 | −18 g (−2.6%) |

*Folding versions perform almost identically, indicating that the hinge has minimal impact on performance.*

### Testing details

My thrust test stand was essentially a disassembled kitchen scale for which I designed a custom bracket to mount electric motors. I oriented the propellers such that they would blow air upwards, resulting in a downwards force exerted on the load cell. For the tests listed above, I ran all propellers on the same, 1400KV A2212 on a 3 cell 11.1 V lipo battery. While the smaller propellers could have benefited from a higher KV rating, and the larger ones could have benefited from a lower KV rating, 1400KV seemed like a good balance that would work across all propellers. I was also diligent about topping off the battery voltage throughout the test, keeping it within 0.5 V for all propellers. 

It would be very interesting to re-run these tests with some way of measuring the current or power draw of the motors, giving me a precise measure of their efficiency. 

Overall, I'm very happy with the outcome of this project. I really enjoyed the process of designing these propellers under the constraints of 3D printing and material strength, and I'm satisfied with ~90% the thrust performance of store-bought propellers. I've already used the folding versions of my propellers on one of my RC airplanes, and I encountered no issues. 

*Interestingly, as I was doing some initial research on 3D printed propellers, I realized that there aren't many 3D models of propellers online that work well for 3D printing. Most are either profiles designed for injection-molding, which are generally too thin for 3D-printing, or are relatively simple profiles using constant-pitch or even flat airfoil profiles. Therefore, I decided to publish most of my propeller models on Bambu Lab's Makerworld platform, and I've heard good feedback from people who have printed them.*

### Files

- Makerworld Models:
  - [Folding Propellers](https://makerworld.com/en/models/3684095-print-in-place-folding-propellers-for-rc-airplanes#profileId-4230969)
  - [Fixed Propellers](https://makerworld.com/en/models/3612261-rc-propellers-7x4-6x4-6x4-5-nylon-paht-cf#profileId-4140050)
- [View all STL files on GitHub](https://github.com/backpropagator0/backpropagator0.github.io/tree/main/designing-propellers/cad)
  - Fixed props
    - [6x4](cad/Prop%206x4%20Fixed.stl)
    - [6x4.5](cad/Prop%206x4.5%20Fixed.stl)
    - [7x4](cad/Prop%207x4%20Fixed.stl)
    - [8x4](cad/Prop%208x4%20Fixed.stl)
  - Folding props
    - [6x4](cad/Prop%206x4%20Folding.stl)
    - [6x4.5](cad/Prop%206x4.5%20Folding.stl)
    - [7x4](cad/Prop%207x4%20Folding.stl)
    - [8x4](cad/Prop%208x4%20Folding.stl)
  - Small props
    - [3.5x4.3 3-blade](cad/Prop%203.5x4.3%203-Blade.stl)
    - [4x2.8 4-blade quiet](cad/Prop%204x2.8%204-Blade%20Quiet.stl)
    - [4x2.8 4-blade reversible](cad/Prop%204x2.8%204-Blade%20Reversible.stl)

