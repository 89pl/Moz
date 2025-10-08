#!/bin/bash

# Package the crypto mining worm for distribution

# Create a directory for the package
PACKAGE_DIR="crypto-mining-worm-package"
mkdir -p $PACKAGE_DIR

# Copy source files
cp -r src $PACKAGE_DIR/

# Copy test files
cp -r tests $PACKAGE_DIR/

# Copy documentation
cp -r docs $PACKAGE_DIR/

# Create a tarball
tar -czf $PACKAGE_DIR.tar.gz $PACKAGE_DIR

# Clean up
rm -rf $PACKAGE_DIR

echo "Packaging complete. The distributable package is $PACKAGE_DIR.tar.gz"