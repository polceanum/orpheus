//-------------------------------------------------------------------------//
// This file is a part of  ORPHEUS:                                        //
//                         Reasoning and                                   //
//                         Prediction with                                 //
//                         Heterogeneous                                   //
//                        rEpresentations                                  //
//                         Using                                           //
//                         Simulation                                      //
//                                                                         //
// Copyright (C) 2013-2015 Mihai Polceanu <polceanu@enib.fr>               //
// Copyright (C) 2013-2015 CERV: European Center for Virtual Reality, FR   //
//                                                                         //
// ORPHEUS is free software; you can redistribute it and/or                //
// modify it under the terms of the GNU Lesser General Public              //
// License as published by the Free Software Foundation; either            //
// version 2.1 of the License, or (at your option) any later version.      //
//                                                                         //
// ORPHEUS is distributed in the hope that it will be useful,              //
// but WITHOUT ANY WARRANTY; without even the implied warranty of          //
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU        //
// Lesser General Public License for more details.                         //
//                                                                         //
// You should have received a copy of the GNU Lesser General Public        //
// License along with ORPHEUS; if not, see <http://www.gnu.org/licenses/>. //
//-------------------------------------------------------------------------//

#ifndef ORPHEUS_EXPORT_H
#define ORPHEUS_EXPORT_H

/*
 CMake will define ORPHEUS_EXPORTS on Windows when
configuring to build a shared library.  If you use
another build system on Windows you need to define
ORPHEUS_EXPORTS when building a DLL.
*/

#if defined (WIN32) && defined (BUILD_SHARED_LIBS)
    #if defined (_MSC_VER)
        #pragma warning(disable: 4251)
    #endif
    #if defined(ORPHEUS_EXPORTS)
        /* We are building this library */
        #define  ORPHEUS_EXPORT __declspec(dllexport)
    #else
        /* We are using this library */
        #define  ORPHEUS_EXPORT __declspec(dllimport)
    #endif
#else
    #define ORPHEUS_EXPORT
#endif

#endif
