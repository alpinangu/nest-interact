/*
 *  This file is part of NEST Interact.
 *  Copyright (C) 2009 INCF
 *  Copyright (C) 2026 The NEST Initiative
 *
 *  This file is derived from MUSIC (https://github.com/INCF/MUSIC).
 *  Modified by The NEST Initiative in 2026
 * 
 *  NEST Interact is free software: you can redistribute it and/or modify it under
 *  the terms of the GNU General Public License as published by the Free
 *  Software Foundation, either version 3 of the License, or (at your option)
 *  any later version.
 *
 *  NEST Interact is distributed in the hope that it will be useful, but WITHOUT ANY
 *  WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 *  FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License along
 *  with NEST Interact. If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef SAMPLER_H
#define SAMPLER_H

// Includes from nest_interact:
#include <nest_interact/data_map.h>

namespace nest_interact {

  class Sampler {
    DataMap* dataMap_;
    DataMap* interpolationDataMap_;
    bool hasSampled;
    ContDataT* prevSample_;
    ContDataT* sample_;
    ContDataT* interpolationData_;
    int elementSize;
    int size;
  public:
    Sampler ();
    ~Sampler ();
    void configure (DataMap* dataMap);
    void initialize ();
    DataMap* dataMap () { return dataMap_; }
    // this class manages one single copy of the interpolation DataMap
    DataMap* interpolationDataMap ();
    void newSample ();
    void sampleOnce ();
    void sample ();
    ContDataT* insert ();
    void interpolate (double interpolationCoefficient);
    void interpolateToApplication (double interpolationCoefficient);
  private:
    void swapBuffers (ContDataT*& b1, ContDataT*& b2);
    void interpolateTo (DataMap* dataMap, double interpolationCoefficient);
    void interpolate (int from,
		      int n,
		      double interpolationCoefficient,
		      double* dest);
    void interpolate (int from,
		      int n,
		      float interpolationCoefficient,
		      float* dest);
  };

} // namespace nest_interact


#endif /* SAMPLER_H */
