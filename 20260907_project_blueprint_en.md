# Color Pipette
## Project Blueprint & Research Development Plan

**Project Type**  
Human–Computer Interaction / Accessibility / Sonification / Interactive Device Research

**Project Period**  
31 August – 22 November 2026

**Primary Development Target**  
A functional handheld prototype capable of measuring a reference color, comparing subsequent samples against it, and translating the difference into real-time auditory feedback.

**Primary Research Target**  
To evaluate whether color differences can be meaningfully discriminated through an auditory representation, and to determine what level of color-difference resolution can be supported by such an interface.

---

# 1. Executive Summary

Color Pipette is a handheld color-comparison interface designed around a simple but underexplored interaction:

> **Select a reference color → sample another color → hear how different it is.**

Most color-assistance systems are organized around **color identification**. A sensor measures a surface and returns a verbal label such as “blue,” “dark red,” or “light green.” This is useful when the task is to name a color, but it is less effective when the actual task is relational:

- Which of these two colors is closer to my reference?
- How much does this sample differ from the previous one?
- Can I scan several materials and find the closest match?
- At what point does a gradual color change become perceptibly different?

Color Pipette therefore reframes the problem from **naming color** to **comparing color**.

The system will measure a reference sample, transform subsequent measurements into a perceptual color-difference representation, and map those differences to sound. Rather than treating sonification as a decorative output layer, the project will investigate whether auditory feedback can function as a meaningful **color-discrimination channel**.

The project will be conducted through four parallel workstreams:

1. **Device & Physical Interaction**
2. **Sensing & Color Computation**
3. **Sonification & Auditory Mapping**
4. **Research Design & Validation**

The first major milestone is an end-to-end functional prototype by **late October / early November**. November will then be reserved primarily for refinement, controlled validation, and user testing rather than additional feature development.

---

# 2. Problem Definition

## 2.1 Problem Context

Color is commonly treated as visual information, yet many practical tasks involving color do not require exact naming. They require **comparison, ordering, matching, or discrimination**.

Examples include:

- selecting the closest matching fabric,
- identifying whether two objects are similar in color,
- locating a subtle change on a surface,
- distinguishing shades within the same color family,
- comparing a candidate color to a previously selected reference.

For users who cannot reliably access color through vision, these tasks often become dependent on external verbal descriptions or categorical color labels.

## 2.2 Existing Interaction Paradigm

A conventional color-recognition system typically follows:

`Surface → Sensor → Color Classification → Verbal Label`

Example:

`Measured value → “Dark Blue”`

This interaction compresses a continuous color space into a discrete linguistic category.

The system may successfully identify both samples as “blue” while failing to communicate whether the two are nearly identical or substantially different.

## 2.3 Core Pain Point

> **Current non-visual color interfaces can identify colors, but they provide limited support for directly exploring the degree and direction of difference between a user-defined reference color and multiple samples.**

The user is therefore forced to infer relationships indirectly from labels rather than perceive those relationships through an interactive sensory channel.

## 2.4 Project Reframing

Color Pipette shifts the design question from:

> **“What color is this?”**

To:

> **“How does this color differ from the color I selected?”**

This distinction defines the entire system architecture and evaluation strategy.

---

# 3. Project Objective

## 3.1 Product Objective

Develop a handheld prototype that allows a user to:

1. measure and store a **reference color**,
2. measure a **sample color**,
3. compute the difference between the two,
4. hear that difference through real-time sonification,
5. repeat the process across multiple samples without relying on visual display.

## 3.2 Research Objective

Investigate the feasibility of auditory color discrimination by asking:

> **To what extent can color differences be represented and discriminated through sound?**

The project is not intended to establish a standardized clinical color test. Instead, it aims to determine whether a technically reproducible and perceptually meaningful auditory color-comparison task can be constructed.

---

# 4. Research Questions

## RQ1. Color Discrimination
**Can users distinguish different magnitudes of color difference through sonified feedback?**

## RQ2. Auditory Resolution
**What level of color-difference resolution can be meaningfully represented within an auditory mapping?**

## RQ3. Mapping Design
**Which auditory parameters provide the most discriminable and learnable representation of color difference?**

Candidate parameters include:

- pitch,
- timbre,
- harmonic density,
- roughness,
- modulation rate,
- auditory brightness,
- noise content.

## RQ4. Interaction Feasibility
**Can reference selection, sample measurement, comparison, and feedback be integrated into a handheld interaction that is fast and repeatable enough for exploratory use?**

---

# 5. Design Principles

## 5.1 Comparison Before Naming

The interface prioritizes similarity, difference, and ordering over categorical color labels.

## 5.2 Reference-Based Interaction

The user defines what matters by selecting the reference color.

The system does not assume that one universal color taxonomy is always the desired representation.

## 5.3 Point-Based Sampling

The device adopts a pipette-like interaction metaphor:

> **touch a point → sample it → compare it**

This allows the user to intentionally select the location being measured rather than relying on broad camera-based scene interpretation.

## 5.4 Controlled Measurement

Color measurement is highly dependent on illumination and sensor geometry.

The sensing head must therefore control, as far as practical:

- illumination,
- sensor-to-surface distance,
- sampling timing,
- measurement averaging,
- environmental light leakage.

## 5.5 Learnable Sonification

The sound mapping must not require the user to memorize an overly complex symbolic code.

The target is a mapping that is:

- discriminable,
- learnable,
- internally consistent,
- minimally fatiguing,
- sufficiently continuous for comparison tasks.

---

# 6. System Architecture

## 6.1 End-to-End Interaction

`Reference Selection`  
↓  
`Reference Measurement`  
↓  
`Reference Storage`  
↓  
`Sample Measurement`  
↓  
`Calibration / Normalization`  
↓  
`Color-Space Conversion`  
↓  
`Color-Difference Calculation`  
↓  
`Auditory Mapping`  
↓  
`Sound Feedback`  
↓  
`Repeat / Explore`

## 6.2 System Modules

| Module | Function |
|---|---|
| **Sampling Head** | Defines point of contact and sensing geometry |
| **Controlled Illumination** | Reduces environmental lighting variation |
| **Color Sensor** | Acquires raw color measurements |
| **Microcontroller** | Handles acquisition, interaction state, and control |
| **Calibration Pipeline** | Normalizes sensor measurements |
| **Color Comparison Engine** | Computes reference–sample difference |
| **Sonification Engine** | Maps difference values to auditory parameters |
| **Physical Controls** | Reference, sampling, mode, reset |
| **Audio Output** | Speaker or earphone feedback |
| **Housing** | Integrates components into a handheld device |

---

# 7. Development Strategy

The project will **not** be developed as a single linear pipeline.

Hardware procurement, sensing, sonification, and research design contain substantial independent work and will therefore proceed in parallel.

The project is divided into four workstreams.

---

# 8. Workstream A — Device & Physical Interaction

## Objective
Create a handheld interaction that supports repeated reference–sample comparison without requiring a computer interface.

## Scope

- pipette-tip geometry,
- controlled contact distance,
- reference button,
- sampling trigger,
- rotary control if retained,
- audio output,
- power supply,
- component placement,
- housing.

## Key Questions

- How does the user know when a sample has been captured?
- Should sampling be triggered by contact, button press, or both?
- How should reference capture differ physically from normal sampling?
- Can the user repeat sampling quickly?
- Does the sensing head maintain a reproducible measurement geometry?

## Primary Deliverable
**Handheld interaction prototype**

---

# 9. Workstream B — Sensing & Color Computation

## Objective
Produce a stable reference–sample comparison value from real surfaces.

## Scope

- sensor selection,
- controlled illumination,
- raw acquisition,
- calibration,
- noise filtering,
- color-space transformation,
- perceptual difference calculation,
- confidence / failure detection.

## Initial Computational Pipeline

`Raw Sensor Data`  
→ `Normalization`  
→ `RGB / XYZ`  
→ `CIELAB`  
→ `Reference–Sample Difference`

Initial comparison methods will include:

- simple RGB distance for baseline comparison,
- CIELAB-based difference,
- ΔE-based metrics where feasible.

## Primary Deliverable
**Reproducible color-comparison module**

---

# 10. Workstream C — Sonification & Auditory Mapping

## Objective
Design a sound representation that allows users to distinguish different color differences.

## Development Principle

This workstream begins **before final sensor integration**.

Synthetic and dummy color data will be used to prototype auditory mappings so that hardware delays do not block sonification development.

## Tasks

- investigate human auditory discrimination,
- review pitch and timbre discrimination literature,
- investigate just-noticeable differences where relevant,
- define candidate mapping functions,
- create controlled sound sets,
- compare continuous vs discrete mappings,
- test perceptual separability,
- refine unpleasant or fatiguing sounds.

## Example Candidate Mappings

| Input | Candidate Auditory Representation |
|---|---|
| Overall ΔE | roughness / modulation depth / tension |
| Lightness difference | register / auditory brightness |
| Hue-related difference | pitch or timbral movement |
| Chroma difference | harmonic density / spectral sharpness |

## Primary Deliverable
**Auditory mapping protocol**

---

# 11. Workstream D — Research Design & Validation

## Objective
Ensure that the project produces interpretable research evidence rather than only a functioning prototype.

## Scope

- research rationale,
- research questions,
- related work,
- experimental design,
- IRB preparation,
- pilot protocol,
- quantitative metrics,
- qualitative feedback,
- paper-ready documentation.

## Key Principle

User evaluation will **not** be limited to preference questions such as:

> “Did you like the device?”

Instead, the study will evaluate whether the auditory representation supports measurable discrimination.

---

# 12. Experimental Framework

## 12.1 Task A — Pair Discrimination

**Question**  
Can the participant identify which of two samples is closer to a reference?

**Procedure**
1. reference color presented,
2. sample A measured,
3. sample B measured,
4. participant selects the closer sample.

**Metric**
- accuracy (%),
- response time,
- accuracy by color-difference magnitude.

## 12.2 Task B — Difference Ordering

**Question**  
Can the participant order several samples by similarity to a reference?

**Procedure**
1. reference selected,
2. 3–5 samples presented,
3. participant orders samples from closest to farthest.

**Metric**
- ordering accuracy,
- rank correlation,
- response time.

## 12.3 Task C — Discrimination Threshold

**Question**  
At what difference level does reliable discrimination begin to break down?

**Procedure**
- progressively reduce reference–sample differences,
- record the point at which discrimination approaches chance.

**Metric**
- estimated discrimination threshold,
- accuracy curve by difference level.

## 12.4 Task D — Exploration

**Question**  
Can the interface support an actual search task?

**Example**  
Find the sample among several candidates that most closely matches a reference.

**Metric**
- task success,
- number of samples,
- completion time,
- interaction errors.

---

# 13. Validation Layers

## Technical Validation

Measures whether the device itself is stable.

- repeatability,
- environmental-light sensitivity,
- distance sensitivity,
- latency,
- calibration stability,
- ordering consistency.

## Perceptual Validation

Measures whether auditory differences are discriminable.

- pairwise accuracy,
- ordering accuracy,
- discrimination threshold,
- learning effect.

## Interaction Validation

Measures whether the device can be operated as intended.

- task completion time,
- reference-setting errors,
- sample-trigger errors,
- reset / mode confusion,
- perceived workload,
- qualitative usability feedback.

---

# 14. Project Milestones

## M0 — Project Definition
**Target: W01**

Complete:
- scope,
- architecture,
- research framing,
- development tracks,
- IRB draft structure.

## M1 — Independent Module Prototypes
**Target: W03–W04**

At least one working prototype exists for each of:

- sensing,
- dummy-data color comparison,
- sonification,
- physical input.

## M2 — Stable Comparison Pipeline
**Target: W05–W06**

Complete:

`Reference → Sample → Calibrated Difference`

with reproducible test data.

## M3 — Sonification Protocol Freeze
**Target: W07–W08**

Select the mapping used for the first integrated system.

## M4 — Functional Prototype Freeze
**Target: W09**

Complete:

`Reference → Sample → Difference → Sound`

in one integrated prototype.

No major feature expansion after this point.

## M5 — Internal Demo
**Target: W10**

Demonstrate the full interaction repeatedly under controlled conditions.

Identify:
- technical failures,
- interaction failures,
- experimental-design issues.

## M6 — Validation
**Target: W11–W12**

Conduct pilot / user evaluation.

Collect:
- technical data,
- discrimination data,
- interaction data,
- qualitative feedback.

---

# 15. 12-Week Roadmap

| Week | Device / Hardware | Sensing & Computation | Sonification | Research / Validation |
|---|---|---|---|---|
| **W01** 08.31–09.06 | Existing design review | Architecture definition | Mapping concept review | RQ / method / IRB draft |
| **W02** 09.07–09.13 | Component selection | Sensor candidates | Dummy-data sound prototype | Auditory-discrimination literature |
| **W03** 09.14–09.20 | Breadboard / tip test | Raw sensor acquisition | Mapping A/B/C | Experiment task draft |
| **W04** 09.21–09.27 | Geometry refinement | Repeatability / light tests | Sound parameter refinement | IRB materials |
| **W05** 09.28–10.04 | Prototype layout | Calibration pipeline | Mapping with synthetic ΔE | Pilot stimulus design |
| **W06** 10.05–10.11 | Input controls | Reference–sample comparison | Mapping integration | Metric definition |
| **W07** 10.12–10.18 | Handheld layout | Comparison validation | Candidate comparison | Pilot protocol |
| **W08** 10.19–10.25 | Physical assembly | Real-time pipeline | Mapping freeze | Pilot preparation |
| **W09** 10.26–11.01 | Integrated prototype | Full pipeline | Integrated output | Functional test |
| **W10** 11.02–11.08 | Demo-ready revision | Debug / latency | Audio refinement | Internal demo |
| **W11** 11.09–11.15 | Stability fixes | Technical validation | Final mapping | User / pilot testing |
| **W12** 11.16–11.22 | Final prototype | Final logging | Final tuning | Analysis / documentation |

---

# 16. Definition of Done

The project is considered technically complete when:

### Device
- reference capture can be triggered physically,
- sample capture can be repeated physically,
- the device can be handled as one prototype.

### Sensing
- identical surfaces produce sufficiently stable measurements,
- reference and sample measurements can be stored separately,
- known difference ordering is broadly preserved.

### Computation
- color-space conversion operates automatically,
- reference–sample difference is calculated in real time.

### Sonification
- difference values are automatically converted to sound,
- different difference magnitudes produce discriminable outputs.

### Integration
- the entire pipeline operates without manual code intervention during the demo.

### Research
- at least one controlled discrimination task is executable,
- quantitative performance data can be collected,
- technical and perceptual limitations are documented.

---

# 17. Explicit Non-Goals

The following are **not required** for the first research prototype:

- clinical diagnosis of color-vision deficiency,
- complete replacement of visual color perception,
- universal color-to-sound mapping,
- perfect color constancy under arbitrary illumination,
- commercial miniaturization,
- polished mobile application,
- standardized auditory color test,
- large-scale user trial.

These may become future research directions but should not delay the core feasibility study.

---

# 18. Risk Register

| Risk | Impact | Response |
|---|---|---|
| Sensor shipment delay | Hardware development blocked | Use dummy data and simulation; continue sonification in parallel |
| Poor repeatability | Comparison becomes unreliable | Control illumination, geometry, averaging, calibration |
| Mapping sounds unpleasant | Low usability | Compare multiple parameterizations before freeze |
| Mapping too complex | Learning burden increases | Reduce dimensions; prioritize discrimination over information density |
| Integration delayed | Validation schedule collapses | Freeze features at W09; prioritize complete pipeline over polish |
| IRB delay | User test postponed | Prepare draft immediately; keep technical/pilot work separable |
| Weak research result | Difficult to interpret | Use controlled discrimination tasks rather than preference-only survey |

---

# 19. Research Documentation Strategy

The project repository should contain a dedicated research layer in addition to technical documentation.

```text
color-pipette/
├── README.md
├── docs/
│   ├── system-architecture.md
│   ├── hardware.md
│   ├── calibration.md
│   └── sonification.md
├── research/
│   ├── research-question.md
│   ├── related-work.md
│   ├── experiment-design.md
│   ├── irb/
│   └── analysis-plan.md
├── hardware/
├── firmware/
├── software/
├── data/
└── results/
```

---

# 20. Working Cadence

Development will be managed by **milestone-level updates**, not by commit-level reporting.

For each meaningful milestone:

1. summarize what changed,
2. attach relevant code / document / result,
3. record unresolved issues,
4. identify the next decision,
5. request review where needed.

GitHub Issues may be used as the primary review unit.

Recommended issue types:

- `[DECISION]`
- `[EXPERIMENT]`
- `[HARDWARE]`
- `[SONIFICATION]`
- `[BUG]`
- `[RESEARCH]`
- `[MILESTONE]`

---

# 21. Final Deliverables

## Prototype
- functional handheld Color Pipette,
- sensing head,
- controlled illumination,
- reference/sample interaction,
- real-time auditory feedback.

## Technical
- hardware architecture,
- calibration procedure,
- color-comparison pipeline,
- sonification mapping protocol,
- latency and stability report.

## Research
- research question and rationale,
- related-work review,
- experimental protocol,
- IRB materials,
- pilot / user-test dataset,
- preliminary analysis.

## Communication
- final demo video,
- presentation deck,
- research-style project report or paper draft.

---

# 22. Project Thesis

Color Pipette is not primarily a device for telling a user **what a color is**.

Its central proposition is that color can also be approached as a **relation to be explored**.

The project therefore asks whether a user can meaningfully perceive:

> **closer / farther, similar / different, and gradually changing color relationships**

through an auditory channel.

The success of the project will not be determined only by whether the sensor works or whether the sounds are aesthetically pleasing.

It will be determined by whether a measurable color difference can become a **reliable, learnable, and usable perceptual distinction**.
