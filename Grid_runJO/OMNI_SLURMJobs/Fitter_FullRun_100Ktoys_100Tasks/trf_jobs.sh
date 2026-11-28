#!/bin/bash
#SBATCH --time=1-00:00:00
#SBATCH --partition=medium
#SBATCH --cpus-per-task=1
#SBATCH --array=1-100

#echo $SLURM_JOB_NAME $SLURM_ARRAY_TASK_ID

original_config_file="model6_BDT_ttyy_Test_0.config"
#toys_seed=2000

toys_seed=$((4000 + ${SLURM_ARRAY_TASK_ID} * 10))
module load singularity

singularity run -B /work --pwd=$PWD ~/statanalysis_0-5-1.sif trex-fitter nw "$original_config_file" "Job=BDT_ttyy_model6_Test_${SLURM_ARRAY_TASK_ID}"
singularity run -B /work --pwd=$PWD ~/statanalysis_0-5-1.sif trex-fitter  f "$original_config_file" "Job=BDT_ttyy_model6_Test_${SLURM_ARRAY_TASK_ID}"
echo "Toy seed being used for job ${SLURM_ARRAY_TASK_ID} is ${toys_seed}"
singularity run -B /work --pwd=$PWD ~/statanalysis_0-5-1.sif trex-fitter  s "$original_config_file" "SignificanceToysSeed=$toys_seed:Job=BDT_ttyy_model6_Test_${SLURM_ARRAY_TASK_ID}"

echo "All jobs completed!"

