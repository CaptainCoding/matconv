#!/usr/bin/env python3
"""
MDL → MaterialX → MDL Roundtrip Rendering Pipeline

Processes MDL materials through conversion and rendering:
1. Find MDL materials
2. Convert MDL → MaterialX
3. Convert MaterialX → MDL
4. Render with df_native
5. Compare images
"""

import os
import sys
import subprocess
import json
from pathlib import Path
from dataclasses import dataclass, asdict
from typing import Optional, List
import shutil

# Configuration
MDL_BASE = Path("/Users/michael/Documents/mdl")
MATCONV_BIN = Path("/Users/michael/Documents/matconv/build/mdl-with-image-plugin/matconv")
DF_NATIVE_BIN = Path("/Users/michael/Documents/matconv/build/mdl-with-image-plugin/_deps/matconv_mdl_sdk-build/examples/mdl_core/df_native/Debug/df_native")
HDR_ENV = Path("/Users/michael/Documents/matconv/demo/approaching_storm.hdr")
MDL_PATH = Path("/Users/michael/Documents/matconv/build/mdl-with-image-plugin/_deps/matconv_mdl_sdk-src/examples/mdl_core/shared")
OUTPUT_DIR = Path("/Users/michael/Documents/matconv/render_output")

@dataclass
class RenderJob:
    """Single material rendering job"""
    mdl_path: Path
    name: str
    mtlx_path: Optional[Path] = None
    mdl_roundtrip_path: Optional[Path] = None
    original_png: Optional[Path] = None
    roundtrip_png: Optional[Path] = None
    status: str = "pending"  # pending, converting, rendering, done, failed
    error: Optional[str] = None

class RoundtripPipeline:
    """Orchestrates MDL → MaterialX → MDL → Render pipeline"""
    
    def __init__(self, num_materials: int = 25):
        self.num_materials = num_materials
        self.jobs: List[RenderJob] = []
        self.output_dir = OUTPUT_DIR
        self.output_dir.mkdir(parents=True, exist_ok=True)
        
    def discover_materials(self):
        """Find first N MDL materials"""
        mdl_files = sorted(MDL_BASE.rglob("*.mdl"))
        self.jobs = [
            RenderJob(
                mdl_path=mdl_file,
                name=mdl_file.stem,
                mtlx_path=self.output_dir / f"{mdl_file.stem}.mtlx",
                mdl_roundtrip_path=self.output_dir / f"{mdl_file.stem}_roundtrip.mdl",
                original_png=self.output_dir / f"{mdl_file.stem}_original.png",
                roundtrip_png=self.output_dir / f"{mdl_file.stem}_roundtrip.png",
            )
            for mdl_file in mdl_files[:self.num_materials]
        ]
        print(f"Discovered {len(self.jobs)} MDL materials")
        return self.jobs
    
    def convert_mdl_to_mtlx(self, job: RenderJob) -> bool:
        """Convert MDL → MaterialX"""
        try:
            job.status = "converting"
            cmd = [
                str(MATCONV_BIN),
                "mdl-to-mtlx",
                "--input", str(job.mdl_path),
                "--output", str(job.mtlx_path)
            ]
            result = subprocess.run(cmd, capture_output=True, text=True, timeout=30)
            if result.returncode != 0:
                job.error = f"MDL→MaterialX failed: {result.stderr}"
                job.status = "failed"
                return False
            return True
        except Exception as e:
            job.error = str(e)
            job.status = "failed"
            return False
    
    def convert_mtlx_to_mdl(self, job: RenderJob) -> bool:
        """Convert MaterialX → MDL"""
        try:
            cmd = [
                str(MATCONV_BIN),
                "mtlx-to-mdl",
                "--input", str(job.mtlx_path),
                "--output", str(job.mdl_roundtrip_path)
            ]
            result = subprocess.run(cmd, capture_output=True, text=True, timeout=30)
            if result.returncode != 0:
                job.error = f"MaterialX→MDL failed: {result.stderr}"
                job.status = "failed"
                return False
            return True
        except Exception as e:
            job.error = str(e)
            job.status = "failed"
            return False
    
    def render_with_df_native(self, job: RenderJob, is_roundtrip: bool = False) -> bool:
        """Render MDL with df_native"""
        try:
            mdl_file = job.mdl_roundtrip_path if is_roundtrip else job.mdl_path
            output_png = job.roundtrip_png if is_roundtrip else job.original_png
            
            if not DF_NATIVE_BIN.exists():
                job.error = f"df_native not found at {DF_NATIVE_BIN}"
                return False
            
            if not HDR_ENV.exists():
                job.error = f"HDR environment not found at {HDR_ENV}"
                return False
            
            # df_native command:
            # df_native <mdl-module> <material-name> <width> <height> <output-png> [--hdr-environment <hdr-file>]
            cmd = [
                str(DF_NATIVE_BIN),
                str(mdl_file),
                job.name,  # Material name
                "800",  # Width
                "600",  # Height
                str(output_png),
                "--hdr-environment", str(HDR_ENV)
            ]
            
            result = subprocess.run(cmd, capture_output=True, text=True, timeout=60, 
                                  env={**os.environ, "MDL_PATH": str(MDL_PATH)})
            if result.returncode != 0:
                job.error = f"df_native failed: {result.stderr[:200]}"
                return False
            
            return True
            
        except Exception as e:
            job.error = str(e)
            return False
    
    def process_job(self, job: RenderJob):
        """Process single material through full pipeline"""
        print(f"\n{'='*60}")
        print(f"Processing: {job.name}")
        print(f"Input: {job.mdl_path}")
        
        # Step 1: Convert MDL → MaterialX
        print("  [1/4] Converting MDL → MaterialX...")
        if not self.convert_mdl_to_mtlx(job):
            print(f"  ✗ Failed: {job.error}")
            return
        print(f"  ✓ Output: {job.mtlx_path}")
        
        # Step 2: Convert MaterialX → MDL
        print("  [2/4] Converting MaterialX → MDL...")
        if not self.convert_mtlx_to_mdl(job):
            print(f"  ✗ Failed: {job.error}")
            return
        print(f"  ✓ Output: {job.mdl_roundtrip_path}")
        
        # Step 3: Render original
        print("  [3/4] Rendering original MDL...")
        if not self.render_with_df_native(job, is_roundtrip=False):
            print(f"  ✗ Failed: {job.error}")
            return
        print(f"  ✓ Output: {job.original_png}")
        
        # Step 4: Render roundtrip
        print("  [4/4] Rendering roundtrip MDL...")
        if not self.render_with_df_native(job, is_roundtrip=True):
            print(f"  ✗ Failed: {job.error}")
            return
        print(f"  ✓ Output: {job.roundtrip_png}")
        
        job.status = "done"
        print(f"  ✓ Complete!")
    
    def run(self):
        """Execute full pipeline"""
        print(f"MDL → MaterialX → MDL → Render Pipeline")
        print(f"Output directory: {self.output_dir}")
        print()
        
        self.discover_materials()
        
        for i, job in enumerate(self.jobs, 1):
            print(f"\n[{i}/{len(self.jobs)}] {job.name}")
            self.process_job(job)
        
        # Summary
        self._print_summary()
    
    def _print_summary(self):
        """Print execution summary"""
        done = sum(1 for j in self.jobs if j.status == "done")
        failed = sum(1 for j in self.jobs if j.status == "failed")
        
        print(f"\n{'='*60}")
        print(f"Summary: {done} done, {failed} failed")
        print(f"Output directory: {self.output_dir}")
        
        if failed > 0:
            print(f"\nFailed jobs:")
            for job in self.jobs:
                if job.status == "failed":
                    print(f"  - {job.name}: {job.error}")

if __name__ == "__main__":
    num_materials = int(sys.argv[1]) if len(sys.argv) > 1 else 25
    pipeline = RoundtripPipeline(num_materials=num_materials)
    pipeline.run()
