![Active-Imagination.jpg](https://bitbucket.org/repo/rA6Mgz/images/2512543162-Active-Imagination.jpg)

     O.R.P.H.E.U.S.:
     Reasoning and
     Prediction with
     Heterogeneous
    rEpresentations
     Using
     Simulation

# README #

Basic info on how to get it to work.

### What is this repository for? ###

* Having my code nice and tidy !
* Being useful to projects implementing agents with prediction capabilities.

# Setting it up #

### 1. Getting the code ###

* Create a folder where you wish to place the files, then clone the repository.

```
#!bash
mkdir ORPHEUS
cd ORPHEUS
git clone https://bitbucket.org/polceanum/orpheus.git .
```



### 2. Building the library ###

* Create a build directory and call cmake. Example:
```
#!bash
cd ORPHEUS
mkdir build
cmake ..
```

* This will build a dynamic library: libORPHEUS.so

* You can link this library into your own project to use its functionality.

### 3. Trying it out ###

* Demos are set up separately from the main library.

* A link will appear here as soon as they are nicely put into a repository of their own.

# Open Source License #

* ORPHEUS is released under the GNU LGPL Open Source license. Please read the LICENSE file distributed with the library.

# Commercial License #

* Commercial use has not been thoroughly discussed yet but if interested, please directly contact the authors.