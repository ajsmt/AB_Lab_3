import matplotlib.pyplot as plt
import pandas as pd
import os

file_gs = './examples/1/error_data_GS_A.txt'
file_mpi = './examples/1/error_data_MPI_A.txt'

data_gs = pd.read_csv(file_gs, sep=' ', header=None, names=['k', 'err', 'res'])
data_mpi = pd.read_csv(file_mpi, sep=' ', header=None, names=['k', 'err', 'res'])

plt.figure(figsize=(12, 7))

plt.plot(data_gs['k'], data_gs['err'], 
         label='GS: Ошибка ||x^k - x*||', color='blue', linestyle='-', linewidth=2)
plt.plot(data_gs['k'], data_gs['res'], 
         label='GS: Невязка ||Ax^k - b||', color='blue', linestyle='--', linewidth=1.5, alpha=0.7)

limit = 50 
if len(data_mpi) > limit:
    mpi_plot = data_mpi.iloc[:limit]
else:
    mpi_plot = data_mpi

plt.plot(mpi_plot['k'], mpi_plot['err'], 
         label='MPI: Ошибка ||x^k - x*||', color='red', linestyle='-', linewidth=2)
plt.plot(mpi_plot['k'], mpi_plot['res'], 
         label='MPI: Невязка ||Ax^k - b||', color='red', linestyle='--', linewidth=1.5, alpha=0.7)

plt.yscale('log')
plt.xlabel('k', fontsize=12)
plt.ylabel('log(значение нормы)', fontsize=12)

plt.grid(True, which="both", ls="-", alpha=0.4)
plt.legend(fontsize=11)
plt.tight_layout()
plt.show()