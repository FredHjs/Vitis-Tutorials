/*
Copyright (C) 2025, Advanced Micro Devices, Inc. All rights reserved.
SPDX-License-Identifier: X11
*/

#ifndef __GRAPH_H__
#define __GRAPH_H__

#include <adf.h>
#include "include.h"
#include "kernels.h"

using namespace adf;

class clipped : public adf::graph {  

  private:
    kernel interpolator;
    kernel classify;
    kernel clip;

    shared_buffer<cint16> sb;
   
  public:
      
    //Declaring PLIO objects
    adf::input_plio in;
    adf::output_plio out;

    clipped() {
      //kernel instantiation
      interpolator = adf::kernel::create(fir_27t_sym_hb_2i);
      clip         = adf::kernel::create(polar_clip);
      classify     = adf::kernel::create(classifier);
      
      adf::source(interpolator) = "kernels/interpolators/hb27_2i.cc";
      adf::source(clip)         = "kernels/polar_clip.cpp";
      adf::source(classify)    = "kernels/classifiers/classify.cc";
      
      //Input PLIO object that specifies the file containing input data
      in = adf::input_plio::create("DataIn0", adf::plio_32_bits,"data/input.txt");
      
      //Output PLIO object that specifies the file containing output data
      out = adf::output_plio::create("DataOut0",adf::plio_32_bits, "data/output.txt");

      sb = adf::shared_buffer<cint16>::create({1024 * 128}, 1, 1);

      tiling_parameters write_tiling {
          .buffer_dimension = {128},   // 128 cint16 elements, treated as 1D
          .tiling_dimension = {128},   // transfer the entire buffer in one tile
          .offset           = {0}      // start from the beginning
      };

      // Read access: linear sequential read out of the buffer
      tiling_parameters read_tiling {
          .buffer_dimension = {128},
          .tiling_dimension = {128},
          .offset           = {0}
      };

      adf::write_access(sb.in[0]) = write_tiling;
      adf::read_access(sb.out[0]) = read_tiling;

      adf::location<adf::kernel>(interpolator) = adf::tile(14, 1);
      adf::location<adf::buffer>(interpolator.out[0]) = adf::location<adf::kernel>(interpolator);
      adf::location<adf::stack>(interpolator) = adf::bank(14, 1, 0);

      adf::location<adf::kernel>(clip) = adf::tile(15, 1);
      adf::location<adf::stack>(clip) = adf::bank(15, 1, 0);

      adf::location<adf::kernel>(classify) = adf::tile(16, 1);
      adf::location<adf::buffer>(classify.out[0]) = adf::location<adf::kernel>(classify);
      adf::location<adf::stack>(classify) = adf::address(16, 1, 0x0);

      adf::location<adf::PLIO>(in) = adf::shim(14);
      adf::location<adf::PLIO>(out) = adf::shim(16);

      adf::location<buffer>(sb) = adf::address(14, 0, 0);

      connect<stream>(in.out[0], sb.in[0]);

      //connect< window<INTERPOLATOR27_INPUT_BLOCK_SIZE, INTERPOLATOR27_INPUT_MARGIN> >(in.out[0], interpolator.in[0]);
      //connection between buffer port 'in' and 'input port of the kernel
      connect(sb.out[0], interpolator.in[0]);

      //connect< window<POLAR_CLIP_INPUT_BLOCK_SIZE>, stream >(interpolator.out[0], clip.in[0]);
      connect(interpolator.out[0], clip.in[0]);
      
      //stream connection between kernels
      //connect< stream>(clip.out[0], classify.in[0]);
      connect(clip.out[0], classify.in[0]);
      
      //connect< window<CLASSIFIER_OUTPUT_BLOCK_SIZE> >(classify.out[0], out.in[0]);
      //connection between output buffer port of the kernel and port 'out'
      connect(classify.out[0], out.in[0]);

      //Dimensions - Specifying the size of the buffers
      dimensions(interpolator.in[0]) = {INTERPOLATOR27_INPUT_SAMPLES};
      dimensions(interpolator.out[0]) = {POLAR_CLIP_INPUT_SAMPLES};
      dimensions(classify.out[0]) = {CLASSIFIER_OUTPUT_SAMPLES};


      std::vector<std::string> myheaders;
      myheaders.push_back("include.h");

      adf::headers(interpolator) = myheaders;
      adf::headers(classify) = myheaders;
      
      //Specifying core usage fraction for a kernel
      runtime<ratio>(interpolator) = 0.8;
      runtime<ratio>(clip) = 0.8;
      runtime<ratio>(classify) = 0.8;
    };
};

class clipped_rep : public adf::graph {  

  private:
    kernel interpolator;
    kernel classify;
    kernel clip;
   
  public:
      
    //Declaring PLIO objects
    adf::input_plio in;
    adf::output_plio out;

    clipped_rep() {
      //kernel instantiation
      interpolator = adf::kernel::create(fir_27t_sym_hb_2i);
      clip         = adf::kernel::create(polar_clip);
      classify     = adf::kernel::create(classifier);
      
      adf::source(interpolator) = "kernels/interpolators/hb27_2i.cc";
      adf::source(clip)         = "kernels/polar_clip.cpp";
      adf::source(classify)    = "kernels/classifiers/classify.cc";
      
      //Input PLIO object that specifies the file containing input data
      in = adf::input_plio::create("DataIn1", adf::plio_32_bits,"data/input.txt");
      
      //Output PLIO object that specifies the file containing output data
      out = adf::output_plio::create("DataOut1",adf::plio_32_bits, "data/output.txt");

      adf::location<adf::kernel>(interpolator) = adf::tile(10, 0);
      adf::location<adf::buffer>(interpolator.in[0]) = adf::location<adf::kernel>(interpolator);
      adf::location<adf::buffer>(interpolator.out[0]) = adf::location<adf::kernel>(interpolator);
      adf::location<adf::stack>(interpolator) = adf::bank(10, 0, 0);

      adf::location<adf::kernel>(clip) = adf::tile(11, 0);
      adf::location<adf::stack>(clip) = adf::bank(11, 0, 0);

      adf::location<adf::kernel>(classify) = adf::tile(12, 0);
      adf::location<adf::buffer>(classify.out[0]) = adf::location<adf::kernel>(classify);
      adf::location<adf::stack>(classify) = adf::address(12, 0, 0x0);

      adf::location<adf::PLIO>(in) = adf::shim(10);
      adf::location<adf::PLIO>(out) = adf::shim(12);

      //connect< window<INTERPOLATOR27_INPUT_BLOCK_SIZE, INTERPOLATOR27_INPUT_MARGIN> >(in.out[0], interpolator.in[0]);
      //connection between buffer port 'in' and 'input port of the kernel
      connect(in.out[0], interpolator.in[0]);

      //connect< window<POLAR_CLIP_INPUT_BLOCK_SIZE>, stream >(interpolator.out[0], clip.in[0]);
      connect(interpolator.out[0], clip.in[0]);
      
      //stream connection between kernels
      //connect< stream>(clip.out[0], classify.in[0]);
      connect(clip.out[0], classify.in[0]);
      
      //connect< window<CLASSIFIER_OUTPUT_BLOCK_SIZE> >(classify.out[0], out.in[0]);
      //connection between output buffer port of the kernel and port 'out'
      connect(classify.out[0], out.in[0]);

      //Dimensions - Specifying the size of the buffers
      dimensions(interpolator.in[0]) = {INTERPOLATOR27_INPUT_SAMPLES};
      dimensions(interpolator.out[0]) = {POLAR_CLIP_INPUT_SAMPLES};
      dimensions(classify.out[0]) = {CLASSIFIER_OUTPUT_SAMPLES};


      std::vector<std::string> myheaders;
      myheaders.push_back("include.h");

      adf::headers(interpolator) = myheaders;
      adf::headers(classify) = myheaders;
      
      //Specifying core usage fraction for a kernel
      runtime<ratio>(interpolator) = 0.8;
      runtime<ratio>(clip) = 0.8;
      runtime<ratio>(classify) = 0.8;
    };
};

#endif /**********__GRAPH_H__**********/
