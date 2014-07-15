import sys
import signal
import time
from multiprocessing import Process, Queue, Value

#signal.signal(signal.SIGINT, signal.SIG_DFL)
#signal.signal(signal.SIGTERM, signal.SIG_DFL)

#import atexit
#import logging
#@atexit.register
#def log_exit():
#    print("AT EXIT")

########################################################################################################

import imp
modelPath = "/home/mihai/Work/ORPHEUS/ORPHEUS/src/Models/CLATemporal/claTemporal.py"
claTemporal = imp.load_module("claTemporal",open(modelPath),modelPath,('py','U',imp.PY_SOURCE))

proc_ready = Value('i', 0)

def proc_run(qIn, qOut):
    global proc_initialized, proc_stepFinished
    
    while True:
        with proc_ready.get_lock():
            proc_ready.value = 1
            
        cmd = qIn.get()
        
        with proc_ready.get_lock():
            proc_ready.value = 0
        
        #print "Python process: ", cmd
        
        if cmd == 'quit' or cmd == 'fquit': ## normal exit ## forced exit
            return
            
        elif cmd == 'init': ## initialize
            claTemporal.initialize() ## initalize CLA model
            
        elif cmd == 'step': ## process step
            args = qIn.get() ## wait for command arguments (a dictionary)
            if args == 'quit' or args == 'fquit': ## in case arguments are never received due to program crash
                return
            proc_step(args, qOut)
        
        elif cmd == 'enableLearning':
            claTemporal.enableLearning()
        elif cmd == 'disableLearning':
            claTemporal.disableLearning()
        
        elif cmd == 'save':
            args = qIn.get() ## wait for command arguments (location)
            proc_save(args)
        elif cmd == 'load':
            args = qIn.get() ## wait for command arguments (location)
            proc_load(args)
        

def proc_step(args, qOut):
    result = claTemporal.run(args)
    qOut.put(result)

def proc_save(args):
    claTemporal.saveToFile(args['location'])

def proc_load(args):
    claTemporal.loadFromFile(args['location'])

########################################################################################################

commandQueue = Queue()
resultQueue = Queue()
proc = Process(target=proc_run, args=(commandQueue,resultQueue))

#####################################################

def init(): ## requests initialization
    proc.daemon = True
    proc.start()
    commandQueue.put('init')

def stop(): ## request process end
    commandQueue.put('quit')
    proc.join()

def step(args): ## requests the process to execute step on the model
    commandQueue.put('step') # send command
    commandQueue.put(args) # send command arguments

def getStepResult(): ## returns step result
    result = resultQueue.get()
    return result

#---------------------------------------#

def enableLearning():
    commandQueue.put('enableLearning')
    
def disableLearning():
    commandQueue.put('disableLearning')

#---------------------------------------#

def saveToFile(location):
    commandQueue.put('save')
    commandQueue.put(location)

def loadFromFile(location):
    #proc.daemon = True
    proc.start()
    commandQueue.put('load')
    commandQueue.put(location)

#---------------------------------------#

def isReady():
    result = 0
    with proc_ready.get_lock():
        result = proc_ready.value
    return result


#####################################################

########################################################################################################

#def signal_handler(signal, frame):
#    print('You pressed Ctrl+C!')
#    commandQueue.put('fquit')
#    proc.join()
#    sys.exit("Python module terminated")
#signal.signal(signal.SIGINT, signal_handler)
#signal.signal(signal.SIGTERM, signal_handler)


if __name__ == '__main__':
    print "Hello PyProcess world !"
