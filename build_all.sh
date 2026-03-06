#!/bin/bash

# Build and test all experiments

echo "=========================================="
echo "Building and Testing All Experiments"
echo "=========================================="

experiments=("experiment1_basic_shared_ptr" "experiment2_visibility_hidden" "experiment3_inline_symbols" "experiment4_template_vs_inline")

for exp in "${experiments[@]}"; do
    echo ""
    echo "******************************************"
    echo "Building $exp"
    echo "******************************************"
    
    cd "$exp"
    
    if [ -d "build" ]; then
        rm -rf build
    fi
    
    mkdir build
    cd build
    
    echo "Running cmake..."
    cmake ..
    
    if [ $? -ne 0 ]; then
        echo "CMAKE FAILED for $exp"
        cd ../..
        continue
    fi
    
    echo "Running make..."
    make
    
    if [ $? -ne 0 ]; then
        echo "BUILD FAILED for $exp"
        cd ../..
        continue
    fi
    
    echo "Build successful for $exp"
    
    # Optional: Run the experiment
    echo "Would you like to run $exp? (y/n)"
    # Uncomment the next lines if you want interactive execution
    # read -r response
    # if [ "$response" = "y" ] || [ "$response" = "Y" ]; then
    #     echo "Running $exp:"
    #     ./main
    # fi
    
    cd ../..
done

echo ""
echo "=========================================="
echo "All builds completed!"
echo "=========================================="
echo ""
echo "To run individual experiments:"
for exp in "${experiments[@]}"; do
    echo "cd $exp/build && ./main"
done
echo ""
echo "To analyze symbols:"
echo "objdump -t ./main | grep <symbol_name>"
echo "nm -D ./main | grep <symbol_name>"