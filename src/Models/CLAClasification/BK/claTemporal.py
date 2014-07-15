#!/usr/bin/env python

from collections import deque
import time
import random
import sys
import os

from nupic.data.inference_shifter import InferenceShifter
from nupic.frameworks.opf.modelfactory import ModelFactory

#sys.path.append("/home/mihai/Work/ORPHEUS/ORPHEUS/src/Models/CLATemporal")
import model_params
#import imp
#moduleName='model_params'
#modulePath='/home/mihai/Work/ORPHEUS/ORPHEUS/src/Models/CLATemporal/'+moduleName+'.py'
#model_params = imp.load_module(moduleName,open(modulePath),modulePath,('py','U',imp.PY_SOURCE))

###################################################################################################################

WINDOW = 60

##########################

# Create the model for predicting Game usage.
model = ModelFactory.create(model_params.MODEL_PARAMS)
model.enableInference({'predictedField': 'turn'})

# The shifter will align prediction and actual values.
shifter = InferenceShifter()

# Keep the last WINDOW predicted and actual values for plotting.
realHistory = deque([0.0] * WINDOW, maxlen=60)
actHistory = deque([0.0] * WINDOW, maxlen=60)
predHistory = deque([0.0] * WINDOW, maxlen=60)

loopNr = 0

##########################

# Get the Game Event usage.
def run():
    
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
    print 'dist: ', dist, ' inference: ', inference
    
    if inference is not None:
        actHistory.append(result.rawInput['turn'])
        predHistory.append(inference)
    
    

###################################################################################################################

def testFunction(myId):
    
    global loopNr
    
    print "Hello test function ",myId, '.',loopNr," ! ================ "," ",time.time()
    
    run()
    
    loopNr += 1
    
    return ""

