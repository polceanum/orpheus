#!/usr/bin/env python

from collections import deque
import time
import random
import sys
import os

from nupic.data.inference_shifter import InferenceShifter
from nupic.frameworks.opf.modelfactory import ModelFactory
from nupic.frameworks.opf.clamodel import CLAModel

#import model_params
import imp
modelPath = "/home/mihai/Work/ORPHEUS/ORPHEUS/src/Models/CLATemporal/model_params.py"
model_params = imp.load_module("model_params",open(modelPath),modelPath,('py','U',imp.PY_SOURCE))

from pprint import pprint
import copy
#from threading import Thread
from multiprocessing import Process, Value, Manager

###################################################################################################################

WINDOW = 60

##########################

# Create the model for predicting Game usage.
#model = ModelFactory.create(model_params.MODEL_PARAMS)
#model.enableInference({'predictedField': 'turn'})

# The shifter will align prediction and actual values.
#shifter = InferenceShifter()

manager = Manager()
transporter = manager.dict()

# Keep the last WINDOW predicted and actual values for plotting.
realHistory = deque([0.0] * WINDOW, maxlen=60)
actHistory = deque([0.0] * WINDOW, maxlen=60)
predHistory = deque([0.0] * WINDOW, maxlen=60)

loopNr = 0
#initialized = False
#saved = False

initialized = Value('d', 0.0)
saved = Value('d', 0.0)

##########################

# Get the Game Event usage.
def run():
    
    if not initialized:
        return
    
    model = transporter['model']
    shifter = transporter['shifter']
    
    modelInput = {}
    
    turn = 0
    
    # Redraw the chart with the new data.
    dist = random.uniform(1,60)
    
    ####################################
    
    # Run the input through the model and shift the resulting prediction.
    modelInput['dist'] = dist
    
    if modelInput['dist'] < 15:
        turn = 1.0
    elif modelInput['dist'] < 25:
        turn = -1.0
    else:
        turn = 0.0
    
    realHistory.append(turn)
    
    modelInput['turn'] = turn
    
    result = model.run(modelInput)
    
    # Update the trailing predicted and actual value deques.
    inference = shifter.shift(result).inferences['multiStepBestPredictions'][0]
    #print 'dist: ', dist, ' inference: ', inference
    
    if inference is not None:
        actHistory.append(result.rawInput['turn'])
        predHistory.append(inference)
    
    

###################################################################################################################

def testFunction(myId):
    global loopNr
    
    #print "Hello test function ",myId, '.',loopNr," ! ================ "," ",time.time()
    
    run()
    
    loopNr += 1
    
    return ""

##################################################################

def parallelSaveMe(tempDir, s, t):
    mod = t['model']
    mod.save(tempDir)
    
    s.value = 1.0

def parallelLoadMe(tempDir, i, t):
    global shifter
    mod = CLAModel.load(tempDir)
    shi = InferenceShifter()
    t['model'] = mod
    t['shifter'] = shi
    i.value = 1.0

def parallelInitMe(i, t):
    mod = ModelFactory.create(model_params.MODEL_PARAMS)
    mod.enableInference({'predictedField': 'turn'})
    print "model init !"
    shi = InferenceShifter()
    print "shifter init !"
    
    t['model'] = mod
    t['shifter'] = shi
    i.value = 1.0

##################################################################

def saveMe(tempDir):
    #thread = Thread(target = parallelSaveMe, args = (tempDir, ))
    #thread.start()
    global saved
    global transporter
    p = Process(target = parallelSaveMe, args=(tempDir, saved, transporter))
    p.start()
    print "saveMe"

def loadMe(tempDir):
    #thread = Thread(target = parallelLoadMe, args = (tempDir, ))
    #thread.start()
    global initialized
    global transporter
    p = Process(target = parallelLoadMe, args=(tempDir, initialized, transporter))
    p.start()
    print "loadMe"

def initMe():
    #thread = Thread(target = parallelInitMe)
    #thread.start()
    global initialized
    global transporter
    p = Process(target = parallelInitMe, args = (initialized, transporter))
    p.start()
    print "initMe"

def isInitialized():
    global initialized
    if initialized.value > 0.0:
        return True
    return False

def isSaved():
    global saved
    if saved.value > 0.0:
        return True
    return False

if __name__ == "__main__":
    print "Hello Py++ world !"
    
